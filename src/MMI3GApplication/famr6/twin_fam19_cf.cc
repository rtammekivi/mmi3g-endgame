/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void f08e6671c(char **self, char **o) __asm__("FUN_08e6671c");
void f08e6671c(char **self, char **o)
{
    char *p = *o;
    *self = p;
    if (p)
        ++*(int *)(p + 4);
}

