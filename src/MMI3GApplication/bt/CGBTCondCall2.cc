/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int testB(void *p, int k) __asm__("FUN_0809b520");
void callC(void *p, int k) __asm__("FUN_0809b566");
int callA809d42c(void *p) __asm__("FUN_0809d42c");
int callA809d088(void *p) __asm__("FUN_0809d088");
int callA809b988(void *p) __asm__("FUN_0809b988");
int callA8c57c08(void *p) __asm__("FUN_08c57c08");
int callA809e690(void *p) __asm__("FUN_0809e690");

int f08f84ce8(char *self) __asm__("FUN_08f84ce8");
int f08f84ce8(char *self)
{
    int r = callA809d42c(self + 0x1b0);
    if (!testB(self + 0x14c, 0) && r)
        callC(self + 0x14c, 0);
    return r;
}

int f08f84d40(char *self) __asm__("FUN_08f84d40");
int f08f84d40(char *self)
{
    int r = callA809d088(self + 0x1c8);
    if (!testB(self + 0x14c, 1) && r)
        callC(self + 0x14c, 1);
    return r;
}

int f08f84d98(char *self) __asm__("FUN_08f84d98");
int f08f84d98(char *self)
{
    int r = callA809b988(self + 0x1b0);
    if (!testB(self + 0x14c, 0) && r)
        callC(self + 0x14c, 0);
    return r;
}

int f08f84df0(char *self) __asm__("FUN_08f84df0");
int f08f84df0(char *self)
{
    int r = callA809b988(self + 0x1e0);
    if (!testB(self + 0x14c, 0) && r)
        callC(self + 0x14c, 0);
    return r;
}

int f08f84e48(char *self) __asm__("FUN_08f84e48");
int f08f84e48(char *self)
{
    int r = callA8c57c08(self + 0x1e0);
    if (!testB(self + 0x14c, 0) && r)
        callC(self + 0x14c, 0);
    return r;
}

int f08f84ea0(char *self) __asm__("FUN_08f84ea0");
int f08f84ea0(char *self)
{
    int r = callA809b988(self + 0x210);
    if (!testB(self + 0x14c, 1) && r)
        callC(self + 0x14c, 1);
    return r;
}

int f08f84ef8(char *self) __asm__("FUN_08f84ef8");
int f08f84ef8(char *self)
{
    int r = callA809e690(self + 0x254);
    if (!testB(self + 0x14c, 2) && r)
        callC(self + 0x14c, 2);
    return r;
}

int f08f84f50(char *self) __asm__("FUN_08f84f50");
int f08f84f50(char *self)
{
    int r = callA809e690(self + 0x268);
    if (!testB(self + 0x14c, 3) && r)
        callC(self + 0x14c, 3);
    return r;
}
