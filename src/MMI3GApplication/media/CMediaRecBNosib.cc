/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

void *sub0804b7cc(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
void sub09077a40(void *p) __asm__("FUN_09077a40");
void f08774138(int *self) __asm__("FUN_08774138");
void f08774414(int *self) __asm__("FUN_08774414");

void f08774138(int *self) __asm__("FUN_08774138");
void f08774414(int *self) __asm__("FUN_08774414");
void f0877499c(char *self, int a, const int *p) __asm__("FUN_0877499c");
void f08775bf8(char *self) __asm__("FUN_08775bf8");
void f08776e10(int *self) __asm__("FUN_08776e10");
void f0877baa8(int *self, int a, int b, int c, int d, int e) __asm__("FUN_0877baa8");
int f0877dfd0(char *self, unsigned n) __asm__("FUN_0877dfd0");
int f08780810() __asm__("FUN_08780810");

void f08774138(int *self)
{
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    sub0804b7cc(self + 3, 0, 16);
}

void f08774414(int *self)
{
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    sub09077a40(self + 3);
}

struct Rec0877499c {
    int m_0[3];
    int m_value;
    int m_zero;
};

void f0877499c(char *self, int a, const int *p)
{
    Rec0877499c *x = (Rec0877499c *)(self + 0x19fc);
    register int v __asm__("r1") = *p;
    register int z __asm__("r2") = 0;
    x->m_zero = z;
    x->m_value = v;
}

int f0877dfd0(char *self, unsigned n)
{
    int r = 0;
    if (n <= 0x2458)
        r = 1;
    return r;
}
