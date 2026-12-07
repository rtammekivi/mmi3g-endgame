/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

void base0897c5ac(int *p) __asm__("FUN_09221a08");
void f0897c5ac(int *p) __asm__("FUN_0897c5ac");
void f0897c5ac(int *p)
{
    *p = 0x097083b4;
    base0897c5ac(p);
}

void a08732260(char *p) __asm__("FUN_08732260");
void a08f7c3f8(char *p) __asm__("FUN_08f7c3f8");
void a0921a720(char *p) __asm__("FUN_0921a720");
void f0897e47c(char *p) __asm__("FUN_0897e47c");
void f0897e47c(char *p)
{
    *(int *)p = 0x0970600c;
    a08732260(p + 0xac);
    a08f7c3f8(p + 12);
    a0921a720(p);
}

struct X0897df50;
int t0897be90(X0897df50 *o, const int &a, const int &b) __asm__("FUN_0897be90");
void f0897df50(char *p) __asm__("FUN_0897df50");
void f0897df50(char *p)
{
    t0897be90(*(X0897df50 **)(p + 0x4e4), 2, 0);
}

void g09219a64(char *p, int a, int b, int c, const int &s0, int s1, const int &s2) __asm__("FUN_09219a64");
void f08983954(char *p, int a, int b, int c, int s0, int s1, int s2) __asm__("FUN_08983954");
void f08983954(char *p, int a, int b, int c, int s0, int s1, int s2)
{
    g09219a64(p + 16, a, b, c, s0, s1, s2);
}

extern char vtA08985238[] __asm__("d_096f8be4");
extern char vtB08985238[] __asm__("d_096f8d10");
extern char vtC08985238[] __asm__("d_096f8d28");
extern char vtD08985238[] __asm__("d_096f8d6c");
void c09199870(int *p) __asm__("FUN_09199870");
void c0873084c(int *p) __asm__("FUN_0873084c");
void f08985238(int *p) __asm__("FUN_08985238");
void f08985238(int *p)
{
    p[0] = (int)vtA08985238;
    p[4] = (int)vtB08985238;
    p[7] = (int)vtC08985238;
    p[11] = (int)vtD08985238;
    c09199870(p + 7);
    c0873084c(p);
}
