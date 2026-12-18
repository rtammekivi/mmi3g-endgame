/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int get08b9237c(char **, int, int *) __asm__("FUN_08b91f04");
int f08b9237c(char **self) __asm__("FUN_08b9237c");
int f08b9237c(char **self)
{
    int v;
    if (!get08b9237c(self, 30, &v))
        v = **(int **)(*self + 160);
    return v;
}
