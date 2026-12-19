/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_0954e648[];
int FUN_08084d7e();

int f_085236bc(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) __asm__("FUN_085236bc");
int f_085236bc(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    F(a0, 0, int) = (int)d_0954e648;
    F(a0, 4, int) = a3;
    F(a0, 8, int) = a4;
    F(a0, 12, int) = a5;
    F(a0, 16, short) = a1;
    return FUN_08084d7e((a0 + 18), a2, a2);
}
