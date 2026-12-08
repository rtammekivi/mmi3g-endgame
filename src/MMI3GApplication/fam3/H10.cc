/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4R640C1EPKv=0x08078b38 _ZN4R623C1EPKv=0x08078b38 */
struct R640 {
    R640(const void *);
    ~R640();
    int m_[3];
};
struct R623 {
    R623(const void *);
    ~R623();
    int m_[3];
};

int f0865bc3c() __asm__("FUN_0865bc3c");
int f0865bc3c()
{
    return 4032;
}

void f08669b20(char *self, int v) __asm__("FUN_08669b20");
void f08669b20(char *self, int v)
{
    *(int *)(self + 468) = v;
}

void f08669b40(char *self) __asm__("FUN_08669b40");
void f08669b40(char *self)
{
    *(int *)(self + 432) = 1;
}

int s0866c540(int) __asm__("FUN_08678118");
int f0866c540(char *self) __asm__("FUN_0866c540");
int f0866c540(char *self)
{
    return s0866c540(*(int *)(self + 140));
}

R640 f08640e44(char *self) __asm__("FUN_08640e44");
R640 f08640e44(char *self)
{
    return R640(self + 464);
}

R623 f086237c8(char *self) __asm__("FUN_086237c8");
R623 f086237c8(char *self)
{
    return R623(self);
}

void s08641e40(char *) __asm__("FUN_08641dd0");
void f08641e40(char *self) __asm__("FUN_08641e40");
void f08641e40(char *self)
{
    if (*(short *)(self + 92) != 32767)
        s08641e40(self);
}

void s0863d270(int *, int, int, int) __asm__("FUN_0863cfd0");
void f0863d270(int *self, int a) __asm__("FUN_0863d270");
void f0863d270(int *self, int a)
{
    int n = *self;
    if (n > 1)
        s0863d270(self, 0, n - 1, a);
}

void s08670568(char *, int *, int *) __asm__("FUN_08670504");
void f08670568(char *self, int a, int b) __asm__("FUN_08670568");
void f08670568(char *self, int a, int b)
{
    s08670568(self + 68, &a, &b);
}

void a0862517c(char *) __asm__("FUN_0862daa4");
void b0862517c(char *) __asm__("FUN_08624ca8");
void f0862517c(char *self) __asm__("FUN_0862517c");
void f0862517c(char *self)
{
    a0862517c(self + 496);
    b0862517c(self);
}

void a0864e270(char *) __asm__("FUN_0864df7c");
void b0864e270(char *) __asm__("FUN_0864dc98");
void f0864e270(char *self) __asm__("FUN_0864e270");
void f0864e270(char *self)
{
    if (*(int *)(self + 288))
        a0864e270(self);
    else
        b0864e270(self);
}

void *opnew0862c7e0(unsigned) __asm__("FUN_0807e738");
void ctor0862c7e0(void *) __asm__("FUN_0862c7bc");
void *f0862c7e0() __asm__("FUN_0862c7e0");
void *f0862c7e0()
{
    void *p = opnew0862c7e0(40);
    if (p)
        ctor0862c7e0(p);
    return p;
}
