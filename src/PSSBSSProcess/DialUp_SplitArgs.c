/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int DialUp_SplitArgs(char ***argv, const char *cmd) __asm__("FUN_081616e8");

int DialUp_SplitArgs(char ***argv, const char *cmd)
{
    int pass;
    int quoted;
    unsigned int len;
    unsigned int count;
    unsigned int i;
    unsigned int start;
    int n;

    pass = 1;
    quoted = 0;
    len = StarRec_PAL_strlen(cmd);
    do {
        count = 0;
        start = 0;
        for (i = 0; i < len; i++) {
            if (cmd[i] == '"')
                quoted ^= 1;
            else if ((cmd[i] == ' ' || i == len - 1) && quoted == 0) {
                if (pass == 2) {
                    if (i == len - 1)
                        i = len;
                    start += cmd[start] == '"';
                    n = i - start;
                    if ((int)i > 0)
                        n -= cmd[i - 1] == '"';
                    StarRec_PAL_memcpy((*argv)[count], cmd + start, n);
                    (*argv)[count][n] = quoted;
                    (*argv)[count + 1] = (*argv)[count] + n + 1;
                    start = i + 1;
                }
                count++;
            }
        }
        if (pass == 1) {
            count++;
            *argv = internStarRec_PAL_malloc(count * sizeof(char *) + len + 1);
            if (*argv == 0)
                return 0;
            **argv = (char *)(*argv + count);
        } else
            (*argv)[count] = 0;
        pass++;
    } while (pass <= 2);
    return 1;
}
