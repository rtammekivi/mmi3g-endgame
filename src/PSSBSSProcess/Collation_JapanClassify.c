/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Collation_JapanClassify(unsigned int c, unsigned int *out) __asm__("FUN_080ab3cc");

int Collation_JapanClassify(unsigned int c, unsigned int *out)
{
    int ret = 4;
    int found;

    if (out == 0)
        ret = 6;
    else {
        found = 0;
        if (c - 0x4e00 <= 0x51ff) {
            found = 1;
            *out = c;
        } else if (c - 0x3040 <= 95) {
            found = 1;
            ret = 5;
            *out = c - 0x3040;
        } else if (c - 0x30a0 <= 95) {
            found = 1;
            ret = 0;
            *out = c - 0x30a0;
        }
        if (found != 1) {
            ret = 6;
            *out = c;
        }
    }
    return ret;
}
