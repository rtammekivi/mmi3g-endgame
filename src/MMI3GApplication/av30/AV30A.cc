/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1WC1EPKc=0x08609af8 _ZN1WD1Ev=0x08609ae0 sscanf=0x0804b4d8 */
int sscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804b4d8");
void hbAssert(int line, const char *s) __asm__("FUN_08084cfc");

struct W {
    W(const char *s);
    ~W();
    int ok() __asm__("FUN_08609c70");
    const char *c_str() __asm__("FUN_08609c86");
    char m_[12];
};

char *g08681224() __asm__("FUN_08681224");
char *h08677a48(char *p) __asm__("FUN_08677a48");
W i086e149c(char *p, const W &a, const W &b) __asm__("FUN_086e149c");
void j0867809c(char *p, unsigned char v) __asm__("FUN_0867809c");

extern const char sa0860baf0[] __asm__("s_095a5bd0");
extern const char sb0860baf0[] __asm__("s_095a5bdc");
extern const char sf0860baf0[] __asm__("s_095a5a8c");
extern const char se0860baf0[] __asm__("s_095a59a4");

void f0860baf0(char *self) __asm__("FUN_0860baf0");
void f0860baf0(char *self)
{
    char *o = g08681224();
    char *p = h08677a48(o);
    W r = i086e149c(p, W(sa0860baf0), W(sb0860baf0));
    int n = 1;
    if (!r.ok() && (unsigned char)self[0x608] != 3)
        sscanf(r.c_str(), sf0860baf0, &n);
    if ((unsigned)(n - 1) > 0xff)
        hbAssert(0x1136, se0860baf0);
    j0867809c(o, n);
}
