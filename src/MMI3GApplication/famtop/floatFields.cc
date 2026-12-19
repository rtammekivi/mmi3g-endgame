/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
char *owner09374d78(void *self) __asm__("FUN_09374d28");
float level09375f58(void *self) __asm__("FUN_09374d78");
void setLevel0937b5e0(void *self, float v) __asm__("FUN_0937b4d4");
void set093c6644(void *self, float v) __asm__("FUN_093c6494");
void set093c7450(void *self, float v) __asm__("FUN_093c73d4");
extern float gain093c7450 __asm__("d_09a60640");
double f0933575c(char *s) __asm__("FUN_0933575c");
double f0933575c(char *s)
{
    return *(double *)(s + 0x90);
}
float f09376e24(char *s) __asm__("FUN_09376e24");
float f09376e24(char *s)
{
    char *m = s + 0x5a8;
    return *(float *)(m + 0x438);
}
float f09374d78(void *self) __asm__("FUN_09374d78");
float f09374d78(void *self)
{
    char *m = owner09374d78(self) + 0x5a8;
    return *(float *)(m + 0x3a4);
}
float f09375f58(void *self) __asm__("FUN_09375f58");
float f09375f58(void *self)
{
    return level09375f58(self) * 16384.0f;
}
short f09376148(const float *p) __asm__("FUN_09376148");
short f09376148(const float *p)
{
    return (short)(*p + 0.5f);
}
void f0937b5e0(void *self, int v) __asm__("FUN_0937b5e0");
void f0937b5e0(void *self, int v)
{
    setLevel0937b5e0(self, (float)v * (1.0f / 16384.0f));
}
void f093c6644(void *self) __asm__("FUN_093c6644");
void f093c6644(void *self)
{
    set093c6644(self, 1.0f);
}
void f093c7450(void *self) __asm__("FUN_093c7450");
void f093c7450(void *self)
{
    set093c7450(self, gain093c7450);
}
struct FFI {
    float a;
    float b;
    int c;
};
void f0937b278(FFI *z, float v) __asm__("FUN_0937b278");
void f0937b278(FFI *z, float v)
{
    z->a = v;
    z->b = 0.0f;
    z->c = 0;
}
struct FFI2 {
    float a;
    float b;
    int c;
};
void f0937b29c(FFI2 *d, const FFI2 *s) __asm__("FUN_0937b29c");
void f0937b29c(FFI2 *d, const FFI2 *s)
{
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
}
float sqrtf092b37a0(float v) __asm__("FUN_08049788");
void f0935d920(const int *a, double *d) __asm__("FUN_0935d920");
void f0935d920(const int *a, double *d)
{
    d[0] = a[0];
    d[1] = a[1];
}
float f09375f88(char *s) __asm__("FUN_09375f88");
float f09375f88(char *s)
{
    return *(float *)(s + 0x398) * 5.0f * 4.8828125f + 2500.0f;
}
int f09259a98(double x) __asm__("FUN_09259a98");
int f09259a98(double x)
{
    return x < 0.0 ? (int)(x - 0.5) : (int)(x + 0.5);
}
float f092b37a0(const int *v) __asm__("FUN_092b37a0");
float f092b37a0(const int *v)
{
    return sqrtf092b37a0((float)(v[0] * v[0] + v[1] * v[1]));
}
void clampCb0937e4ec(char *s) __asm__("FUN_0937e498");
struct GainE24 {
    int id;
    float gain;
    char pad[16];
};
struct GainE28 {
    int id;
    float gain;
    char pad[20];
};
struct FFI3 {
    float a;
    float b;
    int c;
};
void f093c5574(FFI3 *d, const int *p) __asm__("FUN_093c5574");
void f093c5574(FFI3 *d, const int *p)
{
    float a = p[0];
    float b = p[1];
    d->a = a;
    d->b = b;
    d->c = 0;
}
void f0937b044(GainE24 *e, int v) __asm__("FUN_0937b044");
void f0937b044(GainE24 *e, int v)
{
    float k = v;
    const float *w = (const float *)((char *)e + 0x144);
    for (int i = 0; i < 5; i++)
        e[i].gain += w[i] * k;
}
void f0937e8ac(GainE28 *e, int v) __asm__("FUN_0937e8ac");
void f0937e8ac(GainE28 *e, int v)
{
    float k = v;
    const float *w = (const float *)((char *)e + 0x1cc);
    for (int i = 0; i < 6; i++)
        e[i].gain += w[i] * k;
}
void f0937e4ec(char *s) __asm__("FUN_0937e4ec");
void f0937e4ec(char *s)
{
    float v = *(float *)(s + 0x3a4);
    if (v < 0.0f || v > 1.0f)
        clampCb0937e4ec(s);
}
