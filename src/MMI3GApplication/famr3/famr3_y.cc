/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt0086b635c[] __asm__("d_095c5a74");
void *reg086b635c() __asm__("FUN_086bd0d8");
void regDel086b635c(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086b635c(void *s) __asm__("FUN_08077774");
void baseD086b635c(void *self) __asm__("FUN_08722a1c");
void opdel086b635c(void *p) __asm__("FUN_0807e414");
void dtor086b635c(char *self) __asm__("FUN_086b635c");
void dtor086b635c(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086b635c;
    *(char **)(self + 16) = vt0086b635c + 88;
    *(char **)(self + 28) = vt0086b635c + 88 + 24;
    regDel086b635c(reg086b635c(), self + 32, i);
    sdtor086b635c(self + 32);
    baseD086b635c(self);
    opdel086b635c(self);
}

extern char vt0086ba4cc[] __asm__("d_095c5f5c");
void *reg086ba4cc() __asm__("FUN_086bd0d8");
void regDel086ba4cc(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086ba4cc(void *s) __asm__("FUN_08077774");
void baseD086ba4cc(void *self) __asm__("FUN_087255e0");
void opdel086ba4cc(void *p) __asm__("FUN_0807e414");
void dtor086ba4cc(char *self) __asm__("FUN_086ba4cc");
void dtor086ba4cc(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086ba4cc;
    *(char **)(self + 16) = vt0086ba4cc + 92;
    *(char **)(self + 28) = vt0086ba4cc + 92 + 24;
    regDel086ba4cc(reg086ba4cc(), self + 32, i);
    sdtor086ba4cc(self + 32);
    baseD086ba4cc(self);
    opdel086ba4cc(self);
}
