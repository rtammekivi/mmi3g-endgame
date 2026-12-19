/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void set08121f70(int o, int on, int v) __asm__("FUN_08d22e5c");
void f08121f70(char *p, const int *q) __asm__("FUN_08121f70");
void f08121f70(char *p, const int *q)
{
    if (*q == 1)
        set08121f70(*(int *)(p + 24), 1, -1);
    else
        set08121f70(*(int *)(p + 24), 0, -1);
    *(int *)(p + 12) = *q;
}

void set08122564(int o, int on, int v) __asm__("FUN_08d25cc8");
void f08122564(char *p, const int *q) __asm__("FUN_08122564");
void f08122564(char *p, const int *q)
{
    if (*q == 1)
        set08122564(*(int *)(p + 24), 1, -1);
    else
        set08122564(*(int *)(p + 24), 0, -1);
    *(int *)(p + 12) = *q;
}

void set0812552c(int o, int on, int v) __asm__("FUN_08d24704");
void f0812552c(char *p, const int *q) __asm__("FUN_0812552c");
void f0812552c(char *p, const int *q)
{
    if (*q == 1)
        set0812552c(*(int *)(p + 24), 1, -1);
    else
        set0812552c(*(int *)(p + 24), 0, -1);
    *(int *)(p + 12) = *q;
}
