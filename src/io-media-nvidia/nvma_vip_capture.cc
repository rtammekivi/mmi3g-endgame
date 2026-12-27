/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
extern int nvma_error __asm__("d_0838215c");

struct nvma_surf;

struct nvma_vip_ent {
    unsigned int x0;
    unsigned int x4;
    unsigned int x8;
    unsigned short xc;
    unsigned short state;
};

struct nvma_vip {
    char pad0[56];
    unsigned char active;
    unsigned char rd;
    unsigned char wr;
    char pad3b[64 - 59];
    int x40;
    void *fifo;
    unsigned short pitch;
    unsigned char nbuf;
    void *bufs;
    nvma_vip_ent *status;
    nvma_vip_ent *ents;
    int fd;
    unsigned int waited;
    unsigned int misses;
};

struct nvma_vip_ops {
    void *pad0[8];
    int (*enable)(nvma_vip *v, int on);
};
extern nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");

int nvma_poll(int fd, unsigned long long ns) __asm__("FUN_08151e60");
int nvma_vip_next(nvma_vip *v, unsigned long long *ts) __asm__("FUN_081567c0");
void nvma_vip_blit(nvma_vip *v, nvma_surf *s, void *dst, unsigned int len) __asm__("FUN_08156ac0");
int nvma_vip_capture(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst,
                     unsigned int len) __asm__("FUN_08156860");

static inline void nvma_vip_step(nvma_vip *v)
{
    v->wr = (v->wr + 1) % v->nbuf;
}

static inline void nvma_vip_clear(nvma_vip *v)
{
    v->waited = 0;
    v->misses = 0;
}

int nvma_vip_capture(nvma_vip *v, nvma_surf *s, unsigned long long timeout, unsigned long long *ts, void *dst,
                     unsigned int len)
{
    for (;;) {
        if (nvma_vip_next(v, ts))
            break;
        if (v->status->state || (v->waited > 60000000 && v->misses <= v->nbuf) || v->waited > 600000000) {
            nvma_vip_ops_obj.enable(v, 0);
            if (!v->status->state)
                v->misses++;
            v->status->state = 0;
            v->waited = 0;
            v->ents[v->wr * 2].state = 0x8000;
            v->ents[v->wr * 2 + 1].state = 0x8000;
            nvma_vip_step(v);
            v->rd = v->wr;
            nvma_vip_ops_obj.enable(v, 1);
        }
        int r = nvma_poll(v->fd, timeout);
        if (r == -1) {
            nvma_error = 7;
            return 0;
        }
        if (r == 0) {
            v->waited += timeout;
            nvma_error = 1002;
            return 0;
        }
    }
    nvma_vip_clear(v);
    nvma_vip_blit(v, s, dst, len);
    nvma_vip_step(v);
    return 1;
}
