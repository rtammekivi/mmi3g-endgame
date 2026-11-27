/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_mbinfo {
    short addr;
    char pad[0x1c4 - 2];
};

struct gd_mbpos {
    char pad[10];
};

struct gd_mbdata {
    char pad[0xcf4];
    int addr;
    char pad2[0xf64 - 0xcf8];
};

struct gd_ops {
    virtual void f0();
    virtual void PutMb(int field, gd_mbpos *pos, gd_mbinfo *info, gd_mbdata *mb, void *slice, int *l0,
                       int *l1);
};

struct gd_member {
};

struct gd_dec {
    void *vt;
    int x4;
    void *sink;
    gd_member m;
    char pad0d[0x544 - 13];
    gd_ops *ops;
    char pad548[0x18f0 - 0x548];
    void *pc;
    char pad18f4[0x190c - 0x18f4];
    int field;
    char pad1910[0x1920 - 0x1910];
    int mb;
    char pad1924[0x1c5c - 0x1924];
    gd_mbpos *pos;
    gd_mbinfo *info;
    int x1c64;
    gd_mbdata *mbs;
};

void gd_decode_mbs(gd_dec *d, unsigned start, unsigned end) __asm__("FUN_081e6700");
int gd_decode_mb(gd_dec *d) __asm__("FUN_081e6c40");
int *gd_reflist(gd_member *m, int list) __asm__("FUN_081e5c20");

void gd_decode_mbs(gd_dec *d, unsigned start, unsigned end)
{
    for (unsigned i = start; i < end; i++) {
        d->mb = d->info[i].addr;
        gd_decode_mb(d);
        d->mbs[d->mb].addr = d->mb;
        d->ops->PutMb(d->field != 0, &d->pos[d->mb], &d->info[d->mb], &d->mbs[d->mb], d->pc,
                      gd_reflist(&d->m, 0), gd_reflist(&d->m, 1));
    }
}
