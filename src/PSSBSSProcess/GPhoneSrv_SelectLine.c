/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvLine {
    int used;
    char pad4[0x16c - 0x4];
};

struct GPhoneSrv {
    char pad0[0x3684];
    struct GPhoneSrvLine lines[7];
    unsigned int selected;
};

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel)
{
    int ret = 0;
    int i;

    if (d == 0)
        return -9999;
    if (sel > 7)
        ret = -201;
    else {
        for (i = 0; i < 7; i++) {
            if (d->lines[i].used != 0) {
                d->selected = sel;
                break;
            }
        }
    }
    return ret;
}
