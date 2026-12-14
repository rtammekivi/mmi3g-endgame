/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct D0916a574 {
    int f0; int f4; short f8; char f10; unsigned short f12; unsigned char f14;
    void set8(const short &v) { f8 = v; }
    void set10(const char &v) { f10 = v; }
    void set12(const unsigned short &v) { f12 = v; }
    void set14(const unsigned char &v) { f14 = v; }
};
struct M0916a574 { char h[52]; int m_52; D0916a574 d; };
M0916a574 *create0916a574(void *self, int kind) __asm__("FUN_0916a524");
void post0916a574(void *self, M0916a574 *m) __asm__("FUN_08093164");
void f0916a574(void *self, const int *p1, int p2, short p3, char p4, unsigned short p5, unsigned char p6) __asm__("FUN_0916a574");
void f0916a574(void *self, const int *p1, int p2, const short p3, char p4, const unsigned short p5, const unsigned char p6)
{
    M0916a574 *m = create0916a574(self, 0);
    m->d.f0 = *p1;
    m->d.f4 = p2;
    m->d.set8(p3);
    m->d.set10(p4);
    m->d.set12(p5);
    m->d.set14(p6);
    post0916a574(self, m);
}

struct S0916a628 { int v[1]; S0916a628 &operator=(const S0916a628 &s) __asm__("FUN_080641d0"); };
struct D0916a628 {
    int f0; int f4; short f8; char f10; char g12[8]; int f20; int f24; S0916a628 f28;
    void set8(const short &v) { f8 = v; }
    void set10(const char &v) { f10 = v; }
};
struct M0916a628 { char h[52]; int m_52; D0916a628 d; };
M0916a628 *create0916a628(void *self, int kind) __asm__("FUN_0916a524");
void post0916a628(void *self, M0916a628 *m) __asm__("FUN_08093164");
void f0916a628(void *self, const int *p1, short p2, char p3, int p4, const S0916a628 &p5) __asm__("FUN_0916a628");
void f0916a628(void *self, const int *p1, const short p2, const char p3, const int p4, const S0916a628 &p5)
{
    M0916a628 *m = create0916a628(self, 2);
    D0916a628 &d = m->d;
    d.f20 = *p1;
    m->d.set8(p2);
    m->d.set10(p3);
    d.f24 = p4;
    d.f28 = p5;
    post0916a628(self, m);
}

struct D0916a698 {
    int f0; int f4; short f8; char f10; short f12;
    void set8(const short &v) { f8 = v; }
    void set10(const char &v) { f10 = v; }
    void set12(const short &v) { f12 = v; }
};
struct M0916a698 { char h[56]; D0916a698 d; };
M0916a698 *create0916a698(void *self, int kind) __asm__("FUN_0916a524");
void post0916a698(void *self, M0916a698 *m) __asm__("FUN_08093164");
void f0916a698(void *self, short p1, char p2, int p3, short p4) __asm__("FUN_0916a698");
void f0916a698(void *self, const short p1, const char p2, int p3, short p4)
{
    M0916a698 *m = create0916a698(self, 3);
    m->d.set8(p1);
    m->d.set10(p2);
    m->d.f4 = p3;
    m->d.set12(p4);
    post0916a698(self, m);
}

struct D0917e47c {
    int f0; char f4; char f5; char f6; char f7; int f8;
    void set4(const char &v) { f4 = v; }
    void set5(const char &v) { f5 = v; }
    void set6(const char &v) { f6 = v; }
    void set7(const char &v) { f7 = v; }
};
struct M0917e47c { char h[52]; int m_52; D0917e47c d; };
M0917e47c *create0917e47c(void *self, int kind) __asm__("FUN_0917e3e4");
void post0917e47c(void *self, M0917e47c *m) __asm__("FUN_08093164");
void f0917e47c(void *self, char p1, char p2, char p3, char p4, int p5) __asm__("FUN_0917e47c");
void f0917e47c(void *self, const char p1, const char p2, const char p3, char p4, const int p5)
{
    M0917e47c *m = create0917e47c(self, 1);
    D0917e47c &d = m->d;
    m->d.set4(p1);
    m->d.set5(p2);
    m->d.set6(p3);
    m->d.set7(p4);
    d.f8 = p5;
    post0917e47c(self, m);
}

struct S0917e530 { int v[4]; S0917e530 &operator=(const S0917e530 &s) __asm__("FUN_080641d0"); };
struct D0917e530 { char g0[24]; int f24; int f28; int f32; int f36; int f40; int f44; S0917e530 f48; };
struct M0917e530 { char h[56]; D0917e530 d; };
M0917e530 *create0917e530(void *self, int kind) __asm__("FUN_0917e3e4");
void post0917e530(void *self, M0917e530 *m) __asm__("FUN_08093164");
void f0917e530(void *self, int p1, int p2, int p3, int p4, int p5, int p6, const S0917e530 &p7) __asm__("FUN_0917e530");
void f0917e530(void *self, int p1, int p2, int p3, const int p4, const int p5, const int p6, const S0917e530 &p7)
{
    M0917e530 *m = create0917e530(self, 3);
    D0917e530 &d = m->d;
    d.f24 = p1;
    d.f28 = p2;
    d.f32 = p3;
    d.f36 = p4;
    d.f40 = p5;
    d.f44 = p6;
    d.f48 = p7;
    post0917e530(self, m);
}

char *create0918d768(void *self, int kind) __asm__("FUN_0918d6e4");
void post0918d768(void *self, char *m) __asm__("FUN_08093164");
void f0918d768(void *self, int p1, int p2, int p3, long long p4, int p6, const int *p7) __asm__("FUN_0918d768");
void f0918d768(void *self, int p1, int p2, int p3, const long long p4, const int p6, const int *const p7)
{
    char *m = create0918d768(self, 1);
    char *q = m + 56;
    *(int *)(q + 4) = p1;
    *(int *)(q + 8) = p2;
    *(long long *)(q + 12) = p4;
    *(int *)(q + 20) = p3;
    *(int *)(q + 24) = p6;
    *(int *)(q + 28) = *p7;
    post0918d768(self, m);
}

char *create091911b4(void *self, int kind) __asm__("FUN_0919103c");
void post091911b4(void *self, char *m) __asm__("FUN_08093164");
void f091911b4(void *self, int p1, const int *p2, const int *p3, long long p4, const int *p6) __asm__("FUN_091911b4");
void f091911b4(void *self, int p1, const int *p2, const int *p3, const long long p4, const int *const p6)
{
    char *m = create091911b4(self, 5);
    char *q = m + 56;
    *(int *)(q + 76) = p1;
    *(int *)(q + 80) = *p2;
    *(int *)(q + 84) = *p3;
    *(long long *)(q + 16) = p4;
    *(int *)(q + 24) = *p6;
    post091911b4(self, m);
}

struct S09191300 { int v[4]; S09191300 &operator=(const S09191300 &s) __asm__("FUN_080641d0"); };
struct D09191300 { int f0; int f4; int f8; char g12[76]; S09191300 f88; };
struct M09191300 { char h[56]; D09191300 d; };
M09191300 *create09191300(void *self, int kind) __asm__("FUN_0919103c");
void post09191300(void *self, M09191300 *m) __asm__("FUN_08093164");
void f09191300(void *self, int p1, int p2, int p3, const S09191300 &p4) __asm__("FUN_09191300");
void f09191300(void *self, int p1, int p2, int p3, const S09191300 &p4)
{
    M09191300 *m = create09191300(self, 12);
    m->d.f0 = p1;
    m->d.f4 = p2;
    D09191300 &d = m->d;
    d.f8 = p3;
    d.f88 = p4;
    post09191300(self, m);
}
