/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const unsigned int Collation_JapanTab[] __asm__("d_082c7b30");

int Map16_Find(unsigned int c, const unsigned int *tab, int n) __asm__("FUN_080ab768");

int Collation_KoreaMap(unsigned int c, unsigned int *out) __asm__("FUN_080ab9f8");

int Collation_KoreaMap(unsigned int c, unsigned int *out)
{
    int ret = 0;
    int found;
    int r;

    if (out == 0)
        ret = 3;
    else {
        found = 0;
        { register int k __asm__ ("r11"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (out) : "r" (k)); }
        r = Map16_Find(c, Collation_JapanTab + 6931 + 688, 0xac1);
        if (r != -1) {
            *out = r;
            found = 1;
        }
        if (found != 1) {
            r = Map16_Find(c, Collation_JapanTab + 6931, 688);
            if (r != -1) {
                *out = r;
                found = 1;
                ret = 1;
            }
            if (found != 1) {
                r = Map16_Find(c, Collation_JapanTab, 116);
                if (r != -1) {
                    *out = r;
                    found = 1;
                    ret = 2;
                }
                if (found != 1) {
                    ret = 3;
                    *out = c;
                }
            }
        }
    }
    return ret;
}
