/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char vt0892ae34[] __asm__("d_096d5430");
extern char *gl0892ae34 __asm__("d_09a50358");
void b0892ae34(char *) __asm__("FUN_0892ad18");
void r0892ae34(char *) __asm__("FUN_0871b7f0");
void s0892ae34(char *) __asm__("FUN_091a35c4");
void t0892ae34(char *) __asm__("FUN_091a3c44");
void u0892ae34(char *) __asm__("FUN_0871c5bc");
void v0892ae34(char *) __asm__("FUN_08953a78");

void d0892ae34(char *self) __asm__("FUN_0892ae34");
void d0892ae34(char *self)
{
    char *s = self;
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0892ae34;
    *(char **)a = vt0892ae34 + 64;
    *(char **)b = vt0892ae34 + 84;
    b0892ae34(self);
    s += 124;
    if (*(char **)(s + 8))
        r0892ae34(gl0892ae34);
    if (*(char **)(s + 12))
        s0892ae34(gl0892ae34);
    t0892ae34(b);
    u0892ae34(a);
    v0892ae34(self);

}

extern char vt0892bee8[] __asm__("d_096d589c");
extern char *gl0892bee8 __asm__("d_09a50364");
void b0892bee8(char *) __asm__("FUN_0892bdcc");
void r0892bee8(char *) __asm__("FUN_0916a484");
void s0892bee8(char *) __asm__("FUN_0916ebf8");
void t0892bee8(char *) __asm__("FUN_0916f894");
void u0892bee8(char *) __asm__("FUN_0916b294");
void v0892bee8(char *) __asm__("FUN_08953a78");

void d0892bee8(char *self) __asm__("FUN_0892bee8");
void d0892bee8(char *self)
{
    char *s = self;
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0892bee8;
    *(char **)a = vt0892bee8 + 64;
    *(char **)b = vt0892bee8 + 84;
    b0892bee8(self);
    s += 124;
    if (*(char **)(s + 8))
        r0892bee8(gl0892bee8);
    if (*(char **)(s + 12))
        s0892bee8(gl0892bee8);
    t0892bee8(b);
    u0892bee8(a);
    v0892bee8(self);

}
