/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int StarRec_BStrOpen(void **bs, void *io, int a, int b, int c);
int StarRec_BStrGetVersion(void *bs, int *version);
int StarRec_BStrClose(void **bs);

int GdmDb_OpenBStr(void **out, void *io, int a, int version) __asm__("FUN_08052c58");

int GdmDb_OpenBStr(void **out, void *io, int a, int version)
{
    void *bs = 0;
    int ver = 0;
    int ret = 0;
    int r;

    if (io == 0 || out == 0 || *out != 0) {
        ret = 2;
    } else {
        r = StarRec_BStrOpen(&bs, io, 0, a, version);
        if (r == 0) {
            if (StarRec_BStrGetVersion(bs, &ver) != 0)
                ret = 18;
            else if (ver == version)
                *out = bs;
            else
                ret = 5;
        } else if (r == 1 || r == 2) {
            ret = 2;
        } else if (r == 3 || r == 4 || r == 6) {
            ret = 4;
        } else if (r == 11 || r == 5) {
            ret = 5;
        } else {
            ret = 18;
        }
    }
    if (ret != 0 && bs != 0)
        StarRec_BStrClose(&bs);
    return ret;
}
