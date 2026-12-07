/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void sub08f61758(void *p) __asm__("FUN_08f61758");
void f08f63000(void *p) __asm__("FUN_08f63000");

void f08f63000(void *p)
{
    sub08f61758(p);
}

extern char hbEmpty08f651d8[] __asm__("d_09a31390");
void f08f651d8(char **self) __asm__("FUN_08f651d8");

void f08f651d8(char **self)
{
    self[4] = hbEmpty08f651d8;
    self[5] = hbEmpty08f651d8;
    self[6] = hbEmpty08f651d8;
}
