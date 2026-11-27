/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75;

int GPhoneParse_Int(char **p, int *status, int *out, char c) __asm__("FUN_08163af8");
void AC75_SetParam22(struct AC75 *d, int v) __asm__("FUN_08168228");

void AC75_UrcSCTM_B(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d924");

void AC75_UrcSCTM_B(struct AC75 *d, char **line, int *status, int idx)
{
    int v = 0;

    GPhoneParse_Int(line, status, &v, 0);
    if (*status == 1)
        AC75_SetParam22(d, v);
}
