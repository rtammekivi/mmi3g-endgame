/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char s_09a1b224[];
int FUN_09375f34();
int FUN_09375f48();
void FUN_08ede47c_v() __asm__("FUN_08ede47c");

int f_09378e20(void *a0) __asm__("FUN_09378e20");
int f_09378e20(void *a0)
{
    int t2, t3, t4, t5, t6;
    if ((F(a0, 4356, int) == 0)) {
        t6 = 0;
        goto L5;
    }
    t2 = FUN_09375f48((a0 + 1160));
    if ((t2 == 0))
        goto L4;
    t3 = (unsigned short)F(a0, 4096, short);
    t4 = FUN_09375f34((a0 + 1160));
    if (!((unsigned)(unsigned short)(t3 - t4) > (unsigned)3000))
        goto L4;
    FUN_08ede47c_v(a0, 3, (int)s_09a1b224, 3000);
    F(a0, 4356, int) = 0;
L4:
    t5 = F(a0, 4356, int);
    t6 = t5;
L5:
    return t6;
}
