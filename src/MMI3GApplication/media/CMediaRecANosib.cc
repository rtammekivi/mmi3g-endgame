/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

extern char vt08772c50[] __asm__("d_095e5ad0");
void sub087728e4(void *p) __asm__("FUN_087728e4");
void sub087719e4(void *p) __asm__("FUN_087719e4");
void base08772c50(void *p) __asm__("FUN_08f5b1f4");
void f08772c50(char *self) __asm__("FUN_08772c50");

void f08772c50(char *self)
{
    *(char **)self = vt08772c50;
    sub087728e4(self);
    sub087719e4(self + 8);
    base08772c50(self);
}

void memberDtor08784d08(void *p) __asm__("FUN_08077774");
void sub08776d68(void *p) __asm__("FUN_08776d68");
void f08784d08(char *self) __asm__("FUN_08784d08");

void f08784d08(char *self)
{
    memberDtor08784d08(self + 60);
    memberDtor08784d08(self + 56);
    sub08776d68(self + 16);
}
