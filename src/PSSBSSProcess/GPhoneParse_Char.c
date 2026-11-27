/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

int GPhoneParse_Char(char **p, int *status, char c)
{
    if (**p == c && **p != 0 && *status == 1) {
        (*p)++;
        return 1;
    }
    return 0;
}
