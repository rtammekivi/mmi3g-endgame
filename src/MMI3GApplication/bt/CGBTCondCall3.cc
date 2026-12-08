/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int testB(void *p, int k) __asm__("FUN_0809b520");
void callC(void *p, int k) __asm__("FUN_0809b566");
int callA8c57c08(void *p) __asm__("FUN_08c57c08");

int f08f8260c(char *self) __asm__("FUN_08f8260c");
int f08f8260c(char *self)
{
    int r = callA8c57c08(self + 0x1a8);
    if (!testB(self + 0x178, 0) && r)
        callC(self + 0x178, 0);
    return r;
}
