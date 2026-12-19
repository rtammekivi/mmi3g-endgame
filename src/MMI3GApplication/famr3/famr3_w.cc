/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void base086b6280(void *self, const char *s) __asm__("FUN_087229b0");
extern char vt0086b6280[] __asm__("d_095c5a74");
void scopy086b6280(void *dst, const void *src) __asm__("FUN_08078b38");
void *reg086b6280() __asm__("FUN_086bd0d8");
void regAdd086b6280(void *r, void *name, void *iface) __asm__("FUN_086bd7b4");
void ctor086b6280(char *self, char **y) __asm__("FUN_086b6280");
void ctor086b6280(char *self, char **y)
{
    base086b6280(self, *y + 17);
    *(char **)self = vt0086b6280;
    *(char **)(self + 16) = vt0086b6280 + 88;
    *(char **)(self + 28) = vt0086b6280 + 88 + 24;
    char *i = self + 28;
    scopy086b6280(self + 32, y);
    regAdd086b6280(reg086b6280(), self + 32, i);
}

void base086ba3f0(void *self, const char *s) __asm__("FUN_08725574");
extern char vt0086ba3f0[] __asm__("d_095c5f5c");
void scopy086ba3f0(void *dst, const void *src) __asm__("FUN_08078b38");
void *reg086ba3f0() __asm__("FUN_086bd0d8");
void regAdd086ba3f0(void *r, void *name, void *iface) __asm__("FUN_086bd7b4");
void ctor086ba3f0(char *self, char **y) __asm__("FUN_086ba3f0");
void ctor086ba3f0(char *self, char **y)
{
    base086ba3f0(self, *y + 17);
    *(char **)self = vt0086ba3f0;
    *(char **)(self + 16) = vt0086ba3f0 + 92;
    *(char **)(self + 28) = vt0086ba3f0 + 92 + 24;
    char *i = self + 28;
    scopy086ba3f0(self + 32, y);
    regAdd086ba3f0(reg086ba3f0(), self + 32, i);
}
