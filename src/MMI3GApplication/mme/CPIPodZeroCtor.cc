/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vtblZero[] __asm__("d_0961398c");

struct CPIPodZeroRaw {
    char *m_vptr;
    int m_4;
    long long m_8;
    int m_16;
};

void ctorZeroRaw(CPIPodZeroRaw *self) __asm__("FUN_087b77e8");

void ctorZeroRaw(CPIPodZeroRaw *self)
{
    self->m_vptr = vtblZero;
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_16 = 0;
}

struct CPIPodZeroRaw2 {
    int m_0;
    int m_4;
    int m_8;
    long long m_12;
};

void ctorZeroRaw2(CPIPodZeroRaw2 *self) __asm__("FUN_08787ffc");

void ctorZeroRaw2(CPIPodZeroRaw2 *self)
{
    self->m_0 = 0;
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_12 = 0;
}

extern char vtbl8787640[] __asm__("d_095f2cc0");
extern char vtbl8787640b[] __asm__("d_09a31390");
extern const char name8787640[] __asm__("s_095f2cd0");

struct Raw8787640 {
    char *m_vptr;
    int m_4[3];
    int m_16;
    int m_20;
    long long m_24;
    int m_32[21];
    int m_116;
    long long m_120;
    char *m_vptr2;
    int m_132;
    long long m_136;
    int m_144;
};

void base8787640(Raw8787640 *self) __asm__("FUN_08463170");
int lookup8787640(const char *name) __asm__("FUN_08461f58");
void sub8787640(long long *p) __asm__("FUN_087875c4");
void ctor8787640(Raw8787640 *self, int a) __asm__("FUN_08787640");

void ctor8787640(Raw8787640 *self, int a)
{
    base8787640(self);
    self->m_vptr = vtbl8787640;
    self->m_16 = a;
    self->m_20 = lookup8787640(name8787640);
    sub8787640(&self->m_24);
    self->m_116 = 0;
    self->m_120 = 0;
    int k = 128;
    __asm__("" : "+r"(k));
    *(char **)((char *)self + k) = vtbl8787640b;
    self->m_132 = 0;
    self->m_136 = 0;
    self->m_144 = 0;
    self->m_24 = 0;
}
