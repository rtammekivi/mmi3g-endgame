/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt0086b62f0[] __asm__("d_095c5a74");
void *reg086b62f0() __asm__("FUN_086bd0d8");
void regDel086b62f0(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086b62f0(void *s) __asm__("FUN_08077774");
void baseD086b62f0(void *self) __asm__("FUN_08722a1c");
void dtor086b62f0(char *self) __asm__("FUN_086b62f0");
void dtor086b62f0(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086b62f0;
    *(char **)(self + 16) = vt0086b62f0 + 88;
    *(char **)(self + 28) = vt0086b62f0 + 88 + 24;
    regDel086b62f0(reg086b62f0(), self + 32, i);
    sdtor086b62f0(self + 32);
    baseD086b62f0(self);
}

extern char vt0086ba460[] __asm__("d_095c5f5c");
void *reg086ba460() __asm__("FUN_086bd0d8");
void regDel086ba460(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086ba460(void *s) __asm__("FUN_08077774");
void baseD086ba460(void *self) __asm__("FUN_087255e0");
void dtor086ba460(char *self) __asm__("FUN_086ba460");
void dtor086ba460(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086ba460;
    *(char **)(self + 16) = vt0086ba460 + 92;
    *(char **)(self + 28) = vt0086ba460 + 92 + 24;
    regDel086ba460(reg086ba460(), self + 32, i);
    sdtor086ba460(self + 32);
    baseD086ba460(self);
}
