/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#define FOURCC(a, b, c, d) ((unsigned)(a) | (unsigned)(b) << 8 | (unsigned)(c) << 16 | (unsigned)(d) << 24)

unsigned nv_surf_fourcc(void *self, int fmt) __asm__("FUN_0809e240");
unsigned nv_surf_fourcc(void *self, int fmt)
{
    switch (fmt) {
    case 1:
        return FOURCC('N', 'V', '1', '2');
    case 2:
        return FOURCC('Y', 'V', '1', '2');
    case 4:
        return FOURCC('U', 'Y', 'V', 'Y');
    case 5:
        return FOURCC('Y', 'U', 'Y', '2');
    case 3:
    case 6:
        return FOURCC('I', 'Y', 'U', 'V');
    case 7:
        return FOURCC('A', 'Y', 'U', 'V');
    case 8:
        return FOURCC('B', 'G', 'R', 'A');
    case 9:
        return FOURCC('A', 'I', '4', '4');
    }
    return 0;
}

int nv_surf_bpp(void *self, int fmt) __asm__("FUN_0809e3a0");
int nv_surf_bpp(void *self, int fmt)
{
    switch (fmt) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return 1;
    case 7:
    case 8:
        return 4;
    case 9:
        return 1;
    }
    return 0;
}
