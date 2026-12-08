/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
void c0865e418(char *) __asm__("FUN_0865e3f8");
void d0865e418(char *) __asm__("FUN_0865dc96");
void f0865e418(char *self, int a) __asm__("FUN_0865e418");
void f0865e418(char *self, int a)
{
    c0865e418(self);
    char *p = self + 64;
    __asm__("" : "+r"(p));
    *(int *)(p + 8) = a;
    d0865e418(self + 76);
}

