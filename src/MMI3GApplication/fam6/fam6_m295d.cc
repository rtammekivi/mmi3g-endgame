/* cflags: -gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
int gget() __asm__("FUN_089f75ae");
int g878c(int) __asm__("FUN_089f878c");
int gf018(int) __asm__("FUN_089f75ae");
void f089ff018(int *self) __asm__("FUN_089ff018");
void f089ff018(int *self)
{
    int o = gf018(self[2]);
    *(int *)(o + 0xc6fc) = self[3];
    *(int *)(o + 0x126e4) = self[4];
}
void *gms(void *, int, int) __asm__("FUN_08a68268");
void f089fb890(int *self, int *p, int c) __asm__("FUN_089fb890");
void f089fb890(int *self, int *p, int c)
{
    gms(self, 0, 12);
    self[0] = c;
    self[2] = p[5];
    self[1] = p[0];
}
int f089fb9d4(char *self, int *p) __asm__("FUN_089fb9d4");
int f089fb9d4(char *self, int *p)
{
    int loc[2];
    gms(loc, 0, 8);
    loc[1] = p[10];
    loc[0] = p[0];
    return ((int (*)(char *, int *))(*(int *)(self + 0x324)))(self, loc);
}
typedef int (*F334)(char *, int *);
int f089fb128(char *self, int *p) __asm__("FUN_089fb128");
int f089fb128(char *self, int *p)
{
    *(int **)(self + 0x340) = p;
    gms(self + 0x344, (int)(p + 12), 40);
    gms(self + 0x36c, (int)(p + 22), 40);
    return (*(F334 **)(self + 0x334))[15](self, p);
}
int h8808(int *, int, int) __asm__("FUN_08b29dfc");
int f089faa34(int, int a) __asm__("FUN_089faa34");
int f089faa34(int, int a)
{
    return h8808((int *)gget(), a) == 0;
}
typedef int (*F8808)(int, int *, int, int);
int f089f8808(int *self, int a, int b) __asm__("FUN_089f8808");
int f089f8808(int *self, int a, int b)
{
    int o = g878c(self[1]);
    return (*(F8808 **)(o + 0x334))[19](o, self, a, b);
}
void h884c(int, int *) __asm__("FUN_089f8774");
void f089f884c(int *self) __asm__("FUN_089f884c");
void f089f884c(int *self)
{
    int o = g878c(*(int *)((char *)self + 124 + 28));
    h884c(o, self);
    void (*fn)(int *) = *(void (**)(int *))(o + 0x3a4);
    if (fn)
        fn(self);
}
void f089f8934(int *self) __asm__("FUN_089f8934");
void f089f8934(int *self)
{
    int o = g878c(*(int *)((char *)self + 124 + 28));
    h884c(o, self);
    void (*fn)(int *) = *(void (**)(int *))(o + 0x39c);
    if (fn)
        fn(self);
}
