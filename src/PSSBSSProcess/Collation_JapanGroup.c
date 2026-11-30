/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const unsigned int Collation_JapanGroup0[] __asm__("d_082c7964");
extern const unsigned int Collation_JapanGroup1[] __asm__("d_082c7894");
extern const unsigned int Collation_JapanGroup2[] __asm__("d_082c786c");
extern const unsigned int Collation_JapanGroup3[] __asm__("d_082c77d0");

int Collation_JapanGroup(unsigned int c, unsigned int *out) __asm__("FUN_080ab120");

int Collation_JapanGroup(unsigned int c, unsigned int *out)
{
    int ret = 0;
    int found;
    unsigned int i;

    if (out == 0)
        ret = 6;
    else {
        i = 0;
        found = 0;
        for (i = 0; i < 58 & !found; i++)
            if (c == Collation_JapanGroup0[i]) {
                *out = i;
                found = 1;
                ret = 0;
            }
        for (i = 0; i < 52 & !found; i++)
            if (c == Collation_JapanGroup1[i]) {
                *out = i;
                found = 1;
                ret = 1;
            }
        if (found != 1) {
            for (i = 0; !found & i < 10; i++)
                if (c == Collation_JapanGroup2[i]) {
                    *out = i;
                    found = 1;
                    ret = 2;
                }
            if (found != 1) {
                for (i = 0; !found & i < 39; i++)
                    if (c == Collation_JapanGroup3[i]) {
                        *out = i;
                        found = 1;
                        ret = 3;
                    }
                if (found != 1) {
                    ret = 6;
                    *out = c;
                }
            }
        }
    }
    return ret;
}
