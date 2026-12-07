/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN2SLC1Ev=0x080642b0 _ZN2SLD1Ev=0x0804d4b0 */

struct SL {
    SL();
    ~SL();
    char m_[16];
};

void a086305d8(char *s) __asm__("FUN_086305d8");
char *g08681224() __asm__("FUN_08681224");
char *h08676e40(char *p) __asm__("FUN_08676e40");
void i0868a600(char *p, SL *a, SL *b) __asm__("FUN_0868a600");
void j086312c0(char *s, SL *a, SL *b) __asm__("FUN_086312c0");
void f0860c7d0(char *self) __asm__("FUN_0860c7d0");

void f0860c7d0(char *self)
{
    char *s = self + 40;
    a086305d8(s);
    SL a;
    SL b;
    i0868a600(h08676e40(g08681224()), &a, &b);
    j086312c0(s, &a, &b);
}
