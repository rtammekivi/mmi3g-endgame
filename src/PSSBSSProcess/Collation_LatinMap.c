/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const unsigned int Collation_DigitTab[10] __asm__("d_0839f384");
extern const unsigned int Collation_LatinTab[59] __asm__("d_0839f3ac");

int Collation_LatinMap(unsigned int c, unsigned int *out) __asm__("FUN_080aad6c");

int Collation_LatinMap(unsigned int c, unsigned int *out)
{
    int ret = 0;
    unsigned int i;
    int found;

    if (out == 0)
        ret = 3;
    else {
        found = 0;
        i = 0;
        for (i = 0; (i < 59) & !found; i++) {
            if (c == Collation_LatinTab[i]) {
                *out = i;
                found = 1;
                ret = 0;
            }
        }
        if (found != 1) {
            for (i = 0; (i < 10) & !found; i++) {
                if (c == Collation_DigitTab[i]) {
                    *out = i;
                    found = 1;
                    ret = 2;
                }
            }
            if (found != 1) {
                *out = c;
                ret = 1;
            }
        }
    }
    return ret;
}
