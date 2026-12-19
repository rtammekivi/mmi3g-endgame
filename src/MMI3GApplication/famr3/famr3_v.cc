/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt0086b3fc4[] __asm__("d_095c57f4");
extern char vt1086b3fc4[] __asm__("d_095c58d4");
void *reg086b3fc4() __asm__("FUN_086bd0d8");
extern char vt2086b3fc4[] __asm__("d_095c58ec");
void regDel086b3fc4(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086b3fc4(void *s) __asm__("FUN_08077774");
void baseD086b3fc4(void *self) __asm__("FUN_086c0778");
void opdel086b3fc4(void *p) __asm__("FUN_0807e414");
void dtor086b3fc4(char *self) __asm__("FUN_086b3fc4");
void dtor086b3fc4(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086b3fc4;
    *(char **)(self + 16) = vt1086b3fc4;
    *(char **)(self + 28) = vt2086b3fc4;
    regDel086b3fc4(reg086b3fc4(), self + 32, i);
    sdtor086b3fc4(self + 32);
    baseD086b3fc4(self);
    opdel086b3fc4(self);
}

extern char vt0086b7580[] __asm__("d_095c5c74");
extern char vt1086b7580[] __asm__("d_095c5da0");
void *reg086b7580() __asm__("FUN_086bd0d8");
extern char vt2086b7580[] __asm__("d_095c5db8");
void regDel086b7580(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086b7580(void *s) __asm__("FUN_08077774");
void baseD086b7580(void *self) __asm__("FUN_0872830c");
void opdel086b7580(void *p) __asm__("FUN_0807e414");
void dtor086b7580(char *self) __asm__("FUN_086b7580");
void dtor086b7580(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086b7580;
    *(char **)(self + 16) = vt1086b7580;
    *(char **)(self + 28) = vt2086b7580;
    regDel086b7580(reg086b7580(), self + 32, i);
    sdtor086b7580(self + 32);
    baseD086b7580(self);
    opdel086b7580(self);
}

extern char vt0086bb5f4[] __asm__("d_095c6168");
extern char vt1086bb5f4[] __asm__("d_095c6248");
void *reg086bb5f4() __asm__("FUN_086bd0d8");
extern char vt2086bb5f4[] __asm__("d_095c6260");
void regDel086bb5f4(void *r, void *name, void *iface) __asm__("FUN_086bd888");
void sdtor086bb5f4(void *s) __asm__("FUN_08077774");
void baseD086bb5f4(void *self) __asm__("FUN_0871efb4");
void opdel086bb5f4(void *p) __asm__("FUN_0807e414");
void dtor086bb5f4(char *self) __asm__("FUN_086bb5f4");
void dtor086bb5f4(char *self)
{
    char *i = self + 28;
    *(char **)self = vt0086bb5f4;
    *(char **)(self + 16) = vt1086bb5f4;
    *(char **)(self + 28) = vt2086bb5f4;
    regDel086bb5f4(reg086bb5f4(), self + 32, i);
    sdtor086bb5f4(self + 32);
    baseD086bb5f4(self);
    opdel086bb5f4(self);
}
