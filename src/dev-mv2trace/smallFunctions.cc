/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void pair08044336(int *p, const int *a, const int *b) __asm__("FUN_08044336");

void pair08044336(int *p, const int *a, const int *b)
{
    p[0] = *a;
    p[1] = *b;
}

void init0804440c(int *p) __asm__("FUN_08044280");
void zero0804440c(int *p) __asm__("FUN_0804440c");

void zero0804440c(int *p)
{
    p[0] = 0;
    init0804440c(p + 1);
}

int *get08046b44() __asm__("FUN_080424f8");
int deref08046b44() __asm__("FUN_08046b44");

int deref08046b44()
{
    return *get08046b44();
}

int *get08046cf0() __asm__("FUN_080424f8");
int deref08046cf0() __asm__("FUN_08046cf0");

int deref08046cf0()
{
    return *get08046cf0();
}

void target08048628(int *p, int a, int b, int c) __asm__("FUN_08048558");
void call08048628(int *p, int x) __asm__("FUN_08048628");

void call08048628(int *p, int x)
{
    target08048628(p, *p, 1, x);
}

void target080489a0(int *p, int a, int b, int c) __asm__("FUN_0804885c");
void call080489a0(int *p, int x) __asm__("FUN_080489a0");

void call080489a0(int *p, int x)
{
    target080489a0(p, *p, 1, x);
}

void pair0804b464(int *p, const int *a, const int *b) __asm__("FUN_0804b464");

void pair0804b464(int *p, const int *a, const int *b)
{
    p[0] = *a;
    p[1] = *b;
}

void target0804c5d0(int *p, int a, int b, int c) __asm__("FUN_0804c4ec");
void call0804c5d0(int *p, int x) __asm__("FUN_0804c5d0");

void call0804c5d0(int *p, int x)
{
    target0804c5d0(p, *p, 1, x);
}

void init0804cf7c(int *p) __asm__("FUN_0804cf48");
void zero0804cf7c(int *p) __asm__("FUN_0804cf7c");

void zero0804cf7c(int *p)
{
    p[0] = 0;
    init0804cf7c(p + 1);
}
