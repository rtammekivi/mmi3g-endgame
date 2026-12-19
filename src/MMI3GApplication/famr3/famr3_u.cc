/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt0086b3f50[] __asm__("d_095c57f4");
extern char vt1086b3f50[] __asm__("d_095c58d4");
void *reg086b3f50() __asm__("FUN_086bd0d8");
extern char vt2086b3f50[] __asm__("d_095c58ec");
void regDel086b3f50(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086b3f50(void *s) __asm__("FUN_08077774");
void baseD086b3f50(void *self) __asm__("FUN_086c0778");
void dtor086b3f50(char *self) __asm__("FUN_086b3f50");
void dtor086b3f50(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086b3f50;
    *(char **)(self + 16) = vt1086b3f50;
    *(char **)(self + 28) = vt2086b3f50;
    regDel086b3f50(reg086b3f50(), self + 32, i);
    sdtor086b3f50(self + 32);
    baseD086b3f50(self);
}

extern char vt0086b750c[] __asm__("d_095c5c74");
extern char vt1086b750c[] __asm__("d_095c5da0");
void *reg086b750c() __asm__("FUN_086bd0d8");
extern char vt2086b750c[] __asm__("d_095c5db8");
void regDel086b750c(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086b750c(void *s) __asm__("FUN_08077774");
void baseD086b750c(void *self) __asm__("FUN_0872830c");
void dtor086b750c(char *self) __asm__("FUN_086b750c");
void dtor086b750c(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086b750c;
    *(char **)(self + 16) = vt1086b750c;
    *(char **)(self + 28) = vt2086b750c;
    regDel086b750c(reg086b750c(), self + 32, i);
    sdtor086b750c(self + 32);
    baseD086b750c(self);
}

extern char vt0086bb580[] __asm__("d_095c6168");
extern char vt1086bb580[] __asm__("d_095c6248");
void *reg086bb580() __asm__("FUN_086bd0d8");
extern char vt2086bb580[] __asm__("d_095c6260");
void regDel086bb580(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086bb580(void *s) __asm__("FUN_08077774");
void baseD086bb580(void *self) __asm__("FUN_0871efb4");
void dtor086bb580(char *self) __asm__("FUN_086bb580");
void dtor086bb580(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086bb580;
    *(char **)(self + 16) = vt1086bb580;
    *(char **)(self + 28) = vt2086bb580;
    regDel086bb580(reg086bb580(), self + 32, i);
    sdtor086bb580(self + 32);
    baseD086bb580(self);
}
