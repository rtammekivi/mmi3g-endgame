/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *cp08f79770(void *, const void *, int) __asm__("FUN_08049910");
int f08f79770(char *self, char *src) __asm__("FUN_08f79770");
int f08f79770(char *self, char *src)
{
    char *d = self + 20;
    *(int *)(d + 4) = *(int *)(src + 4);
    *(int *)(d + 8) = *(int *)(src + 8);
    *(int *)(d + 12) = *(int *)(src + 12);
    cp08f79770(self + 36, src + 16, 20);
    return 0;
}

void *cp08f79ec8(void *, const void *, int) __asm__("FUN_08049910");
int f08f79ec8(char *self, char *src) __asm__("FUN_08f79ec8");
int f08f79ec8(char *self, char *src)
{
    char *d = self + 44;
    *(int *)(d + 4) = *(int *)(src + 4);
    *(int *)(d + 8) = *(int *)(src + 8);
    *(int *)(d + 12) = *(int *)(src + 12);
    cp08f79ec8(self + 60, src + 16, 20);
    return 0;
}

void *cp08f7a4bc(void *, const void *, int) __asm__("FUN_08049910");
int f08f7a4bc(char *self, char *src) __asm__("FUN_08f7a4bc");
int f08f7a4bc(char *self, char *src)
{
    char *d = self + 40;
    *(int *)(d + 4) = *(int *)(src + 4);
    *(int *)(d + 8) = *(int *)(src + 8);
    *(int *)(d + 12) = *(int *)(src + 12);
    cp08f7a4bc(self + 56, src + 16, 20);
    return 0;
}
