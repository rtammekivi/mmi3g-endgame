/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *cp08f797a0(void *, const void *, int) __asm__("FUN_08049910");
int f08f797a0(char *self, char *dst) __asm__("FUN_08f797a0");
int f08f797a0(char *self, char *dst)
{
    char *s = self + 20;
    *(int *)(dst + 4) = *(int *)(s + 4);
    *(int *)(dst + 8) = *(int *)(s + 8);
    *(int *)(dst + 12) = *(int *)(s + 12);
    cp08f797a0(dst + 16, self + 36, 20);
    return 0;
}

void *cp08f79ef8(void *, const void *, int) __asm__("FUN_08049910");
int f08f79ef8(char *self, char *dst) __asm__("FUN_08f79ef8");
int f08f79ef8(char *self, char *dst)
{
    char *s = self + 44;
    *(int *)(dst + 4) = *(int *)(s + 4);
    *(int *)(dst + 8) = *(int *)(s + 8);
    *(int *)(dst + 12) = *(int *)(s + 12);
    cp08f79ef8(dst + 16, self + 60, 20);
    return 0;
}

void *cp08f7a4ec(void *, const void *, int) __asm__("FUN_08049910");
int f08f7a4ec(char *self, char *dst) __asm__("FUN_08f7a4ec");
int f08f7a4ec(char *self, char *dst)
{
    char *s = self + 40;
    *(int *)(dst + 4) = *(int *)(s + 4);
    *(int *)(dst + 8) = *(int *)(s + 8);
    *(int *)(dst + 12) = *(int *)(s + 12);
    cp08f7a4ec(dst + 16, self + 56, 20);
    return 0;
}
