/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");

unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c)
{
    unsigned int n = 0;

    if (*status == 1) {
        if (max == 0) {
            while (**p != 0) {
                n += **p == c;
                (*p)++;
                if (n != 0)
                    break;
            }
        } else {
            while (n < max) {
                if (**p == 0) {
                    *status = 2;
                    break;
                }
                if (**p == c)
                    n++;
                (*p)++;
            }
        }
    }
    return n;
}
