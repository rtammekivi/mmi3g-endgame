/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const char info[] __asm__("d_09ce3c30");

void f0867cc24(char *self, char a, int k) __asm__("FUN_0867cc24");
void f0867cc24(char *self, char a, int k)
{
    G g(info);
    if (k == 1)
        *(char *)(self + 729) = a;
    else if (k == 2)
        *(char *)(self + 730) = a;
    else if (k == 4)
        *(char *)(self + 731) = a;
}

void f0867cf24(char *self, int a, int k) __asm__("FUN_0867cf24");
void f0867cf24(char *self, int a, int k)
{
    G g(info);
    if (k == 1)
        *(int *)(self + 780) = a;
    else if (k == 2)
        *(int *)(self + 784) = a;
    else if (k == 4)
        *(int *)(self + 788) = a;
}

unsigned char f0867cd0c(char *self, int k) __asm__("FUN_0867cd0c");
unsigned char f0867cd0c(char *self, int k)
{
    G g(info);
    if (k == 1)
        return *(unsigned char *)(self + 729);
    if (k == 2)
        return *(unsigned char *)(self + 730);
    if (k == 4)
        return *(unsigned char *)(self + 731);
    return 0;
}

int s0867cc88(char *, int) __asm__("FUN_08609dd0");
void f0867cc88(char *self, int a, int k) __asm__("FUN_0867cc88");
void f0867cc88(char *self, int a, int k)
{
    G g(info);
    if (k == 1)
        s0867cc88(self + 732, a);
    else if (k == 2)
        s0867cc88(self + 744, a);
    else if (k == 4)
        s0867cc88(self + 756, a);
}

void f0867ce30(char *self, int a, int k) __asm__("FUN_0867ce30");
void f0867ce30(char *self, int a, int k)
{
    G g(info);
    if (k == 1)
        *(int *)(self + 768) = a;
    else if (k == 2)
        *(int *)(self + 772) = a;
    else if (k == 4)
        *(int *)(self + 776) = a;
}
