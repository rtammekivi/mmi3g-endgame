/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void base086b3ed8(void *self, const char *s) __asm__("FUN_086c070c");
extern char vt0086b3ed8[] __asm__("d_095c57f4");
extern char vt1086b3ed8[] __asm__("d_095c58d4");
extern char vt2086b3ed8[] __asm__("d_095c58ec");
void scopy086b3ed8(void *dst, const void *src) __asm__("FUN_08078b38");
void *reg086b3ed8() __asm__("FUN_086bd0d8");
void regAdd086b3ed8(void *r, void *name, void *iface) __asm__("FUN_086bd7b4");
void ctor086b3ed8(char *self, char **y) __asm__("FUN_086b3ed8");
void ctor086b3ed8(char *self, char **y)
{
    base086b3ed8(self, *y + 17);
    *(char **)self = vt0086b3ed8;
    *(char **)(self + 16) = vt1086b3ed8;
    *(char **)(self + 28) = vt2086b3ed8;
    char *i = self + 28;
    scopy086b3ed8(self + 32, y);
    regAdd086b3ed8(reg086b3ed8(), self + 32, i);
}

void base086b7494(void *self, const char *s) __asm__("FUN_087282a0");
extern char vt0086b7494[] __asm__("d_095c5c74");
extern char vt1086b7494[] __asm__("d_095c5da0");
extern char vt2086b7494[] __asm__("d_095c5db8");
void scopy086b7494(void *dst, const void *src) __asm__("FUN_08078b38");
void *reg086b7494() __asm__("FUN_086bd0d8");
void regAdd086b7494(void *r, void *name, void *iface) __asm__("FUN_086bd7b4");
void ctor086b7494(char *self, char **y) __asm__("FUN_086b7494");
void ctor086b7494(char *self, char **y)
{
    base086b7494(self, *y + 17);
    *(char **)self = vt0086b7494;
    *(char **)(self + 16) = vt1086b7494;
    *(char **)(self + 28) = vt2086b7494;
    char *i = self + 28;
    scopy086b7494(self + 32, y);
    regAdd086b7494(reg086b7494(), self + 32, i);
}

void base086bb508(void *self, const char *s) __asm__("FUN_0871ef48");
extern char vt0086bb508[] __asm__("d_095c6168");
extern char vt1086bb508[] __asm__("d_095c6248");
extern char vt2086bb508[] __asm__("d_095c6260");
void scopy086bb508(void *dst, const void *src) __asm__("FUN_08078b38");
void *reg086bb508() __asm__("FUN_086bd0d8");
void regAdd086bb508(void *r, void *name, void *iface) __asm__("FUN_086bd7b4");
void ctor086bb508(char *self, char **y) __asm__("FUN_086bb508");
void ctor086bb508(char *self, char **y)
{
    base086bb508(self, *y + 17);
    *(char **)self = vt0086bb508;
    *(char **)(self + 16) = vt1086bb508;
    *(char **)(self + 28) = vt2086bb508;
    char *i = self + 28;
    scopy086bb508(self + 32, y);
    regAdd086bb508(reg086bb508(), self + 32, i);
}
