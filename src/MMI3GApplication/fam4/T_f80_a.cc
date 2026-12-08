/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int lbf086fa6e8(char *, int *) __asm__("FUN_086fa650");
char *at086fa6e8(char *, int) __asm__("FUN_080643b4");
int cmp086fa6e8(char *, char *, int *) __asm__("FUN_08305d20");
void ins086fa6e8(char *, int, int, int *) __asm__("FUN_08064c00");
int f086fa6e8(char *self, int *key) __asm__("FUN_086fa6e8");
int f086fa6e8(char *self, int *key)
{
    int r = 0;
    int i = lbf086fa6e8(self, key);
    if (*(int *)(self + 16) || i >= *(int *)self || cmp086fa6e8(self + 20, at086fa6e8(self, i), key)) {
        ins086fa6e8(self, i, 1, key);
        r = 1;
    }
    return r;
}
