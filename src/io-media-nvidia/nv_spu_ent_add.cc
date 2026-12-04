/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct hg_hdr {
    int mode;
    int slot;
    unsigned start;
    unsigned end;
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    int rest[3];
};

struct hg_blk {
    int w[12];
};

struct hg_ent {
    unsigned char used;
    unsigned char shown;
    unsigned char seq;
    unsigned char alpha;
    hg_hdr hdr;
    long id;
    long t;
    int flags;
    hg_blk blk;
    int pad100;
    int size;
    unsigned char data[0x6860 - 108];
};

struct hg_cb {
    char pad0[8];
    void (*shown)(void *ctx, int a, int b);
};

struct hg_r {
    void *ctx;
    hg_cb *cb;
    char pad8[16 - 8];
    int t;
    char pad20[32 - 20];
    int frames;
    int abort;
    char pad40[92 - 40];
    hg_blk blk;
    char pad8c[144 - 140];
    int f90;
    int f94;
    int lock;
    char pad9c[164 - 156];
    int fa4;
    char pada8[0xb0 - 0xa8];
    unsigned char seq;
    char padb1[0xbc - 0xb1];
    unsigned char *data;
    int dirty;
    char padc4[0xe4 - 0xc4];
    hg_hdr hdr;
    hg_ent ent[8];
    char pad34408[0x3440c - 0x34408];
    unsigned short w;
    unsigned short h;
    char pad34410[0x34470 - 0x34410];
    int slot;
    char pad34474[0x34478 - 0x34474];
    int id;
    char pad3447c[0x344d0 - 0x3447c];
    int off;
    int size;
};

int hg_spu_prepare(hg_r *r) __asm__("FUN_081f0260");
void hg_render_ent(hg_r *r, hg_ent *e) __asm__("FUN_081f1aa0");
void hg_msleep(int ms) __asm__("FUN_0824ba40");
void hg_mutex_lock(int m) __asm__("FUN_0824bb60");
void hg_mutex_unlock(int m) __asm__("FUN_0824bba0");

void hg_spu_show(hg_r *r) __asm__("FUN_0825a4c0");
void hg_spu_show(hg_r *r)
{
    hg_ent *e = &r->ent[0];
    r->frames++;
    if (!r->fa4 && r->hdr.mode == 2)
        return;
    if (r->dirty) {
        r->w = r->hdr.x1 - r->hdr.x0 + 1;
        r->h = r->hdr.y1 - r->hdr.y0 + 1;
        if (r->w > 720 || r->h > 576)
            return;
        r->hdr.slot = r->slot++;
        if (r->slot > 7)
            r->slot = 0;
        hg_spu_prepare(r);
        r->dirty = 0;
    }
    while (r->ent[7].used) {
        hg_msleep(1);
        if (r->abort)
            return;
    }
    hg_mutex_lock(r->lock);
    if (++r->seq)
        ++r->seq;
    if (r->ent[0].used) {
        for (int i = 0; i < 7; i++) {
            if (r->ent[i].used && !r->ent[i + 1].used) {
                e = &r->ent[i + 1];
                if (r->ent[i].hdr.end > r->hdr.start)
                    r->ent[i].hdr.end = r->hdr.start;
                break;
            }
        }
    } else
        e = &r->ent[0];
    e->hdr = r->hdr;
    e->blk = r->blk;
    e->flags = r->f90 | r->f94;
    r->f90 = 0;
    r->f94 = 0;
    e->size = r->size;
    if (r->size)
        memcpy(e->data, r->data + r->off, r->size);
    hg_render_ent(r, e);
    e->seq = r->seq;
    e->shown = 1;
    e->id = r->id;
    e->t = r->t;
    e->used = 1;
    int a = e->hdr.start;
    int b = e->hdr.end;
    hg_mutex_unlock(r->lock);
    if (r->cb->shown)
        r->cb->shown(r->ctx, a, b);
}
