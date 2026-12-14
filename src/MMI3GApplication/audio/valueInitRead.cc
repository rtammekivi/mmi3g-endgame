/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void init0907c4b8(char *p) __asm__("FUN_0907c4b8");
void read091ba0d8(char *s, char *self) __asm__("FUN_091ba0d8");
void f091ba128(char *self, char *s) __asm__("FUN_091ba128");

void f091ba128(char *self, char *s)
{
    init0907c4b8(self + 8);
    read091ba0d8(s, self);
}
