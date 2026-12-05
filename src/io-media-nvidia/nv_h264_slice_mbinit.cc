/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct fz_imb {
    int avail;
    char pad[112 - 4];
};

struct fz_idim {
    char pad0[40];
    int width;
    char pad5[52 - 44];
    int mbaff;
};

struct fz_ictx {
    char pad0[100];
    int x64;
    char pad1[0x4b20 - 104];
    int x4b20;
    int x4b24;
    char pad2[0x4f10 - 0x4b28];
    fz_imb *mbs;
    char pad3[0x4f20 - 0x4f14];
    int x4f20;
    char pad4[0x6c3c - 0x4f24];
    fz_idim dim;
};

struct fz_iparser {
    char pad0[68];
    fz_ictx ctx;

    void StartSlice(int a, int type, int c, int d) __asm__("FUN_081d7780");
};

void fz_slice_setup(fz_iparser *p, int is_b, int c, int d) __asm__("FUN_081d9560");

void fz_iparser::StartSlice(int a, int type, int c, int d)
{
    fz_ictx *x = &ctx;
    x->x64 = a;
    x->x4b20 = type;
    x->x4b24 = -2;
    x->x4f20 = -1;
    fz_slice_setup(this, type == 2, c, d);
    int m = x->dim.mbaff;
    fz_idim *dm = &x->dim;
    if (m) {
        for (int i = -2; i < dm->width * 2 + 4; i++)
            x->mbs[i].avail = 0;
    } else {
        for (int i = -2; i < x->dim.width + 2; i++)
            x->mbs[i].avail = 0;
    }
}
