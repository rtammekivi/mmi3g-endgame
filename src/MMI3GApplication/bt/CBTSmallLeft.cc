/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int isState45(int s) __asm__("FUN_0897a664");
int isState45(int s)
{
    int r;
    switch (s) {
    case 4:
        r = 1;
        break;
    case 5:
        r = 1;
        break;
    default:
        r = 0;
    }
    return r;
}

int ret255() __asm__("FUN_0897a924");
int ret255()
{
    return 255;
}

void g091b4378(char *p) __asm__("FUN_091b4378");
char *g089a26f0(char *p) __asm__("FUN_089a26f0");
void g0921dcb8(char *p) __asm__("FUN_0921dcb8");
void f0897e308(char *p) __asm__("FUN_0897e308");
void f0897e308(char *p)
{
    g091b4378(p);
    char *q = g089a26f0(p + 0x6f8);
    g0921dcb8(q);
}

void h089727a4(int *p, int n) __asm__("FUN_089727a4");
void f08972894(int *p, int a, int b) __asm__("FUN_08972894");
void f08972894(int *p, int a, int b)
{
    h089727a4(p, 4);
    *p = 0x096f1898;
    p[2] = a;
    p[3] = b;
}

void f08972808(int *p, int a, int b, int c) __asm__("FUN_08972808");
void f08972808(int *p, int a, int b, int c)
{
    h089727a4(p, 2);
    p[2] = a;
    *p = 0x096f1878;
    p[3] = b;
    p[4] = c;
}

void d0804d4b0(int *p) __asm__("FUN_0804d4b0");
void b091228f4(int *p) __asm__("FUN_091228f4");
void del0807e414(void *p) __asm__("FUN_0807e414");
void f08987e08(int *p) __asm__("FUN_08987e08");
void f08987e08(int *p)
{
    p[0] = 0x096fc50c;
    p[4] = 0x096fc610;
    d0804d4b0(p + 13);
    d0804d4b0(p + 9);
    b091228f4(p);
    del0807e414(p);
}

extern char vt08983d98[] __asm__("d_096f8a64");
void a08983d98() __asm__("FUN_091c9214");
void b08983d98(char *p, int *q) __asm__("FUN_091c955c");

void f08983d98(char *p, int v) __asm__("FUN_08983d98");
void f08983d98(char *p, int v)
{
    int tmp;
    a08983d98();
    *(char **)p = vt08983d98;
    *(int *)(p + 64 + 52) = v;
    *(int *)(p + 64 + 56) = 0;
    tmp = 0;
    b08983d98(p, &tmp);
}

struct Act0898e050 {
    int m_0;
    int m_4;
    char m_8;
    int m_c;
};
void a0898e050(Act0898e050 *a, char *p) __asm__("FUN_087366f8");
void b0898e050(Act0898e050 *a) __asm__("FUN_08736718");

void f0898e050(char *p) __asm__("FUN_0898e050");
void f0898e050(char *p)
{
    Act0898e050 a;
    a0898e050(&a, p + 108);
    a.m_8 = 0;
    (*(void (**)(char *, Act0898e050 *))(*(char **)p + 16))(p, &a);
    b0898e050(&a);
}
