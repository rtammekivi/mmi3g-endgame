struct nvma_dev {
    char pad0[76];
    unsigned flags;
};

struct nvma_surf {
    char pad0[28];
    struct nvma_dev *dev;
};

struct nvma_vip_buf {
    unsigned char used;
    char pad1[3];
    unsigned offset;
    char pad8[4];
    unsigned long long fence;
};

struct nvma_vip_ent {
    unsigned x0;
    unsigned x4;
    char pad8[6];
    unsigned short state;
};

struct nvma_vip {
    char pad0[32];
    struct nvma_dev *dev;
    char pad24[56 - 36];
    unsigned char active;
    unsigned char rd;
    unsigned char wr;
    char pad3b[72 - 59];
    unsigned short pitch;
    unsigned char nbuf;
    struct nvma_vip_buf *bufs;
    struct nvma_vip_ent *status;
    struct nvma_vip_ent *ents;
    int fd;
    unsigned waited;
    unsigned misses;
};

struct nvma_vip_ops {
    void *pad0[8];
    int (*enable)(struct nvma_vip *v, int on);
};

extern struct nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");
extern int nvma_error __asm__("d_0838215c");
extern unsigned aa_vearly_n;
extern int aa_vfield;

struct nvma_vip_buf *aa_vprev_src = 0;
unsigned aa_vprev_off = 0;

static struct nvma_vip *cur;
static unsigned prev_for;
static unsigned prev_ms;

int clock_gettime(int id, void *ts);
unsigned delay(unsigned ms);
void aa_early_mark(void *surf, int on);
int aa_pci_read(struct nvma_vip *v, struct nvma_surf *s, unsigned long long *ts, void *dst, unsigned len);
int aa_pci_holds(void);
int nvma_poll(int fd, unsigned long long ns) __asm__("FUN_08151e60");
unsigned long long nv_parity64(unsigned long long x) __asm__("FUN_0814bde0");
int nvma_vip_next(struct nvma_vip *v, unsigned long long *ts) __asm__("FUN_081567c0");
void nvma_vip_blit(struct nvma_vip *v, struct nvma_surf *s, void *dst, unsigned len) __asm__("FUN_08156ac0");
int aa_vip_read(struct nvma_vip *v, struct nvma_surf *s, unsigned long long timeout, unsigned long long *ts,
                void *dst, unsigned len);

static unsigned mono_ms(void)
{
    long ts[2];
    clock_gettime(2, ts);
    return (unsigned)ts[0] * 1000 + ts[1] / 1000000;
}

static unsigned next_buf(struct nvma_vip *v)
{
    unsigned n = v->wr + 1u;
    return n < v->nbuf ? n : 0;
}

static int first_field(struct nvma_vip *v)
{
    if (!v->active || v->nbuf < 2 || cur != v || prev_for != (unsigned)v->wr + 1)
        return 0;
    if (v->ents[v->wr * 2].state || v->ents[v->wr * 2 + 1].state != 0x8000)
        return 0;
    return mono_ms() - prev_ms < 100;
}

int aa_vip_read(struct nvma_vip *v, struct nvma_surf *s, unsigned long long timeout, unsigned long long *ts,
                void *dst, unsigned len)
{
    unsigned long long left = timeout;
    int hot = 0;
    for (;;) {
        unsigned long long slice;
        int r;
        if (aa_pci_read(v, s, ts, dst, len)) {
            aa_early_mark(s, 0);
            prev_for = 0;
            return 1;
        }
        if (nvma_vip_next(v, ts)) {
            v->waited = 0;
            if (aa_pci_holds()) {
                v->misses = 0;
                v->wr = next_buf(v);
                prev_for = 0;
                continue;
            }
            aa_early_mark(s, 0);
            nvma_vip_blit(v, s, dst, len);
            v->misses = 0;
            v->wr = next_buf(v);
            cur = v;
            prev_for = v->wr + 1;
            prev_ms = mono_ms();
            return 1;
        }
        if (aa_vfield && first_field(v)) {
            struct nvma_vip_ent *e = &v->ents[v->wr * 2];
            if (ts) {
                *ts = (unsigned long long)e->x4 << 32 | e->x0;
                if (v->dev->flags & 2)
                    *ts = nv_parity64(*ts);
            }
            prev_for = 0;
            aa_vprev_off = v->bufs[(v->wr ? v->wr : v->nbuf) - 1].offset;
            aa_vprev_src = &v->bufs[v->wr];
            nvma_vip_blit(v, s, dst, len);
            aa_vprev_src = 0;
            aa_early_mark(s, 1);
            aa_vearly_n++;
            return 1;
        }
        if (v->status->state || (v->waited > 60000000 && v->misses <= v->nbuf) || v->waited > 600000000) {
            int n;
            nvma_vip_ops_obj.enable(v, 0);
            if (!v->status->state)
                v->misses++;
            v->status->state = 0;
            v->waited = 0;
            v->ents[v->wr * 2].state = 0x8000;
            v->ents[v->wr * 2 + 1].state = 0x8000;
            n = next_buf(v);
            v->rd = n;
            v->wr = n;
            prev_for = 0;
            nvma_vip_ops_obj.enable(v, 1);
        }
        slice = left < 2000000 ? left : 2000000;
        r = nvma_poll(v->fd, slice);
        if (r == -1) {
            nvma_error = 7;
            return 0;
        }
        if (r == 0) {
            v->waited += slice;
            left -= slice;
            hot = 0;
        } else if (hot++) {
            delay(1);
            v->waited += 1000000;
            left = left > 1000000 ? left - 1000000 : 0;
        } else {
            continue;
        }
        if (!left) {
            nvma_error = 1002;
            return 0;
        }
    }
}
