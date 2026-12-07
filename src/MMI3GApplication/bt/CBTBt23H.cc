/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vt08980f64[] __asm__("d_0970db40");
void a08980f64(char *) __asm__("FUN_08980f4c");
void b08980f64(char *) __asm__("FUN_0897c5fc");
void c08980f64(char *) __asm__("FUN_08077774");
void d08980f64(char *) __asm__("FUN_0897e348");
void e08980f64(char *) __asm__("FUN_0897e38c");
void f08980f64(char *) __asm__("FUN_084bea9c");
void g08980f64(char *) __asm__("FUN_0897e4e0");
void h08980f64(char *) __asm__("FUN_0897c5d8");
void i08980f64(char *) __asm__("FUN_0921d8b0");
void j08980f64(char *) __asm__("FUN_0899e41c");
void k08980f64(char *) __asm__("FUN_091cac1c");

void dtor08980f64(char *self) __asm__("FUN_08980f64");
void dtor08980f64(char *self)
{
    *(char **)self = vt08980f64;
    a08980f64(self + 0x2d8);
    b08980f64(self + 0x2c0);
    char *p = self + 0x2b4;
    c08980f64(p + 8);
    c08980f64(p + 4);
    c08980f64(p);
    e08980f64(self + 0x2a0);
    f08980f64(self + 0x290);
    g08980f64(self + 0x22c);
    h08980f64(self + 0x1fc);
    i08980f64(self + 0x104);
    j08980f64(self + 0xf4);
    d08980f64(self + 0xb8);
    d08980f64(self + 0x80);
    k08980f64(self);
}
