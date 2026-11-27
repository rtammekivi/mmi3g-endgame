/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");

int GPhoneParse_Literal(char **p, int *status, const char *s)
{
    int ret = 0;
    char *start;
    int n;
    int i;

    if (*status == 1 && *s != 0) {
        start = *p;
        ret = 1;
        do {
            if (*s != **p) {
                n = *p - start;
                for (i = 0; i < n; i++)
                    ;
                *p = start;
                ret = 0;
                break;
            }
            (*p)++;
            s++;
        } while (*s != 0);
    }
    return ret;
}
