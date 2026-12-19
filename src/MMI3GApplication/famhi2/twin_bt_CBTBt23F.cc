/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void copyA08fcc158(char *dst, const char *src) __asm__("FUN_08078b38");
void copyB08fcc158(char *dst, const char *src) __asm__("FUN_080bbb08");
void copyC08fcc158(char *dst, const char *src) __asm__("FUN_0806c508");

void copy08fcc158(char *self, const char *o) __asm__("FUN_08fcc158");
void copy08fcc158(char *self, const char *o)
{
    *(int *)self = *(const int *)o;
    copyA08fcc158(self + 4, o + 4);
    copyA08fcc158(self + 8, o + 8);
    copyA08fcc158(self + 12, o + 12);
    copyA08fcc158(self + 16, o + 16);
    copyA08fcc158(self + 20, o + 20);
    copyA08fcc158(self + 24, o + 24);
    copyA08fcc158(self + 28, o + 28);
    copyA08fcc158(self + 32, o + 32);
    copyB08fcc158(self + 36, o + 36);
    copyC08fcc158(self + 52, o + 52);
    copyB08fcc158(self + 68, o + 68);
}

