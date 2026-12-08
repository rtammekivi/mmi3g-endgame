/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

void baseDtor(void *p) __asm__("FUN_08f5b1f4");

extern char vt087c0bc8[] __asm__("d_096139cc");
void sub087c03d8(void *p) __asm__("FUN_087c03d8");
void sub087bd284(void *p) __asm__("FUN_087bd284");
void f087c0bc8(char *self) __asm__("FUN_087c0bc8");

void f087c0bc8(char *self)
{
    *(char **)self = vt087c0bc8;
    sub087c03d8(self);
    sub087bd284(self + 8);
    baseDtor(self);
}

extern char vt087c2e4c[] __asm__("d_09614424");
void sub087c2d00(void *p) __asm__("FUN_087c2d00");
void f087c2e4c(char *self) __asm__("FUN_087c2e4c");

void f087c2e4c(char *self)
{
    *(char **)self = vt087c2e4c;
    sub087c2d00(self);
    baseDtor(self);
}
