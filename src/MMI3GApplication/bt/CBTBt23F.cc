/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void copyA08831848(char *dst, const char *src) __asm__("FUN_08078b38");
void copyB08831848(char *dst, const char *src) __asm__("FUN_080bbb08");
void copyC08831848(char *dst, const char *src) __asm__("FUN_0806c508");

void copy08831848(char *self, const char *o) __asm__("FUN_08831848");
void copy08831848(char *self, const char *o)
{
    *(int *)self = *(const int *)o;
    copyA08831848(self + 4, o + 4);
    copyA08831848(self + 8, o + 8);
    copyA08831848(self + 12, o + 12);
    copyA08831848(self + 16, o + 16);
    copyA08831848(self + 20, o + 20);
    copyA08831848(self + 24, o + 24);
    copyA08831848(self + 28, o + 28);
    copyA08831848(self + 32, o + 32);
    copyB08831848(self + 36, o + 36);
    copyC08831848(self + 52, o + 52);
    copyB08831848(self + 68, o + 68);
}
