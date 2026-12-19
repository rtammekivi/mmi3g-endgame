/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
typedef float (*FGet)(void *p);
typedef float (*FMap)(void *p, float v);
float f092d4798(char *self) __asm__("FUN_092d4798");
float f092d4798(char *self)
{
    void *p = *(void **)(self + 0x21c);
    if (!p)
        return 0.0f;
    return (*(FGet *)(*(char **)p + 0x124))(p);
}
float f092d47c4(char *self, float v) __asm__("FUN_092d47c4");
float f092d47c4(char *self, float v)
{
    void *p = *(void **)(self + 0x214);
    if (!p)
        return v;
    return (*(FMap *)(*(char **)p + 0x128))(p, v);
}
struct Z3 {
    int a;
    int b;
    float c;
};
void f0931b208(Z3 *z) __asm__("FUN_0931b208");
void f0931b208(Z3 *z)
{
    z->a = 0;
    z->b = 0;
    z->c = 0.0f;
}
short f09355538(const double *t, int i) __asm__("FUN_09355538");
short f09355538(const double *t, int i)
{
    return (short)t[i];
}
short f0935565c(const unsigned char *p, int i, const double *tab) __asm__("FUN_0935565c");
short f0935565c(const unsigned char *p, int i, const double *tab)
{
    return (short)tab[p[i]];
}
void base0935f3f0(void *self) __asm__("FUN_0935f714");
extern char vt0935f3f0[] __asm__("d_09a17098");
void update0935f634(void *self) __asm__("FUN_0935f46c");
short f0935579c(const unsigned short *p, int i, const double *tab) __asm__("FUN_0935579c");
short f0935579c(const unsigned short *p, int i, const double *tab)
{
    return (short)tab[p[i]];
}
unsigned short f093559e0(const double *t, int i) __asm__("FUN_093559e0");
unsigned short f093559e0(const double *t, int i)
{
    return (unsigned short)t[i];
}
unsigned short f09355b14(const unsigned char *p, int i, const double *tab) __asm__("FUN_09355b14");
unsigned short f09355b14(const unsigned char *p, int i, const double *tab)
{
    return (unsigned short)tab[p[i]];
}
unsigned short f09355c64(const unsigned short *p, int i, const double *tab) __asm__("FUN_09355c64");
unsigned short f09355c64(const unsigned short *p, int i, const double *tab)
{
    return (unsigned short)tab[p[i]];
}
void f0935f634(char *self, float v) __asm__("FUN_0935f634");
void f0935f634(char *self, float v)
{
    *(float *)(self + 8) = v;
    update0935f634(self);
}
void f09362724(int *z) __asm__("FUN_09362724");
void f09362724(int *z)
{
    z[0] = -1;
    z[1] = 0;
    *(float *)(z + 2) = 0.0f;
}
void f0935f3f0(char *self) __asm__("FUN_0935f3f0");
void f0935f3f0(char *self)
{
    base0935f3f0(self);
    *(char **)self = vt0935f3f0;
    *(float *)(self + 20) = 0.0f;
}
