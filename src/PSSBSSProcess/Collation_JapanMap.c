/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const unsigned int Collation_JapanTab[] __asm__("d_082c7b30");

int Map16_Find(unsigned int c, const unsigned int *tab, int n) __asm__("FUN_080ab768");

int Collation_JapanMap(unsigned int c, unsigned int *out) __asm__("FUN_080ab7d8");

int Collation_JapanMap(unsigned int c, unsigned int *out)
{
    int ret = 0;
    int found;
    int r;

    if (out == 0)
        ret = 2;
    else {
        found = 0;
        r = Map16_Find(c, Collation_JapanTab + 116, 0x1a9f);
        if (r != -1) {
            *out = r;
            found = 1;
        }
        if (found != 1) {
            r = Map16_Find(c, Collation_JapanTab, 116);
            if (r != -1) {
                *out = r;
                found = 1;
                ret = 1;
            }
            if (found != 1) {
                ret = 2;
                *out = c;
            }
        }
    }
    return ret;
}
