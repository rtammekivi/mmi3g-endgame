/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c */

void *sub0804b7cc(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
void sub09077a40(void *p) __asm__("FUN_09077a40");
void sub087a3108(void *p) __asm__("FUN_087a3108");
void f08774138(int *self) __asm__("FUN_08774138");
void f08774414(int *self) __asm__("FUN_08774414");
void f08775bf8(char *self) __asm__("FUN_08775bf8");
void f08776e10(int *self) __asm__("FUN_08776e10");
void f0877baa8(int *self, int a, int b, int c, int d, int e) __asm__("FUN_0877baa8");
int f08780810() __asm__("FUN_08780810");

void f08775bf8(char *self)
{
    sub087a3108(self + 0xa6c);
}

void f08776e10(int *self)
{
    delete[] (char *)self[2];
    self[2] = 0;
}

void f0877baa8(int *self, int a, int b, int c, int d, int e)
{
    self[0] = a;
    self[3] = d;
    self[1] = b;
    self[4] = e;
    self[2] = c;
    self[5] = 0;
}

struct G09a39cbc;
extern G09a39cbc *g09a39cbc __asm__("d_09a39cbc");
void sub087806a8(G09a39cbc *p) __asm__("FUN_087806a8");

int f08780810()
{
    if (g09a39cbc)
        sub087806a8(g09a39cbc);
    return 0;
}
