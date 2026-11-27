/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_SkipSpaces(char **p, int *status) __asm__("FUN_08163984");

int GPhoneParse_SkipSpaces(char **p, int *status)
{
    int n = 0;

    if (*status == 1) {
        while (**p == ' ') {
            (*p)++;
            n++;
        }
    }
    return n;
}
