/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int callA(void *p, int a, int k) __asm__("FUN_08c58710");
void callB(void *p, int k) __asm__("FUN_0809b566");

int f08f8276c(char *self, int a) __asm__("FUN_08f8276c");
int f08f8276c(char *self, int a)
{
    int r = callA(self + 0x1a8, a, 0);
    if (r)
        callB(self + 0x178, 0);
    return r;
}

int f08f827b0(char *self, int a) __asm__("FUN_08f827b0");
int f08f827b0(char *self, int a)
{
    int r = callA(self + 0x1a8, a, 1);
    if (r)
        callB(self + 0x178, 0);
    return r;
}

int f08f827f4(char *self, int a) __asm__("FUN_08f827f4");
int f08f827f4(char *self, int a)
{
    int r = callA(self + 0x1a8, a, 2);
    if (r)
        callB(self + 0x178, 0);
    return r;
}

int f08f82838(char *self, int a) __asm__("FUN_08f82838");
int f08f82838(char *self, int a)
{
    int r = callA(self + 0x1a8, a, 3);
    if (r)
        callB(self + 0x178, 0);
    return r;
}

int f08f8287c(char *self, int a) __asm__("FUN_08f8287c");
int f08f8287c(char *self, int a)
{
    int r = callA(self + 0x1e0, a, 0);
    if (r)
        callB(self + 0x178, 1);
    return r;
}

int f08f828c0(char *self, int a) __asm__("FUN_08f828c0");
int f08f828c0(char *self, int a)
{
    int r = callA(self + 0x1e0, a, 1);
    if (r)
        callB(self + 0x178, 1);
    return r;
}

int f08f82904(char *self, int a) __asm__("FUN_08f82904");
int f08f82904(char *self, int a)
{
    int r = callA(self + 0x1e0, a, 2);
    if (r)
        callB(self + 0x178, 1);
    return r;
}

int f08f82948(char *self, int a) __asm__("FUN_08f82948");
int f08f82948(char *self, int a)
{
    int r = callA(self + 0x1e0, a, 3);
    if (r)
        callB(self + 0x178, 1);
    return r;
}
