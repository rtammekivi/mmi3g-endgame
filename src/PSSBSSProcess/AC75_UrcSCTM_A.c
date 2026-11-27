/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75;

int GPhoneParse_Int(char **p, int *status, int *out, char c) __asm__("FUN_08163af8");

void AC75_UrcSCTM_A(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d8fc");

void AC75_UrcSCTM_A(struct AC75 *d, char **line, int *status, int idx)
{
    int v = 0;

    GPhoneParse_Int(line, status, &v, 0);
}
