/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");

struct S090721b4 { int v[4]; S090721b4 &operator=(const S090721b4 &s) __asm__("FUN_080d6bd4"); };
struct D090721b4 { int f0; int f4; S090721b4 f8; int f24; };
struct M090721b4 { char h[52]; int m_52; D090721b4 d; };
M090721b4 *create090721b4(CHBProxy *self, int kind) __asm__("FUN_09071f94");
void post090721b4(CHBProxy *self, M090721b4 *m) __asm__("FUN_08093164");
int f090721b4(CHBProxy *self, int a, int p1, int p2, const S090721b4 &p3, int p4) __asm__("FUN_090721b4");
int f090721b4(CHBProxy *self, int a, int p1, int p2, const S090721b4 &p3, const int p4)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    M090721b4 *m = create090721b4(self, 0);
    D090721b4 &d = m->d;
    m->d.f0 = p1;
    d.f4 = p2;
    d.f8 = p3;
    d.f24 = p4;
    m->m_52 = self->m_16;
    post090721b4(self, m);
    return self->m_16;
}

struct D09125b44 {
    char g0[336]; int f336; int f340; char g344[12]; int f356;
};
struct M09125b44 { char h[52]; int m_52; D09125b44 d; };
M09125b44 *create09125b44(CHBProxy *self, int kind) __asm__("FUN_091258a8");
void post09125b44(CHBProxy *self, M09125b44 *m) __asm__("FUN_08093164");
int f09125b44(CHBProxy *self, int a, int p1, int p2, const int *p3) __asm__("FUN_09125b44");
int f09125b44(CHBProxy *self, int a, int p1, int p2, const int *const p3)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    M09125b44 *m = create09125b44(self, 5);
    D09125b44 &d = m->d;
    d.f336 = p1;
    d.f340 = p2;
    d.f356 = *p3;
    m->m_52 = self->m_16;
    post09125b44(self, m);
    return self->m_16;
}

struct D09125dc0 {
    char g0[336]; int f336; int f340; char g344[12]; int f356;
};
struct M09125dc0 { char h[52]; int m_52; D09125dc0 d; };
M09125dc0 *create09125dc0(CHBProxy *self, int kind) __asm__("FUN_091258a8");
void post09125dc0(CHBProxy *self, M09125dc0 *m) __asm__("FUN_08093164");
int f09125dc0(CHBProxy *self, int a, int p1, int p2, const int *p3) __asm__("FUN_09125dc0");
int f09125dc0(CHBProxy *self, int a, int p1, int p2, const int *const p3)
{
    proxyTrack(self, 0x8000000d, ++self->m_16, a);
    M09125dc0 *m = create09125dc0(self, 16);
    D09125dc0 &d = m->d;
    d.f336 = p1;
    d.f340 = p2;
    d.f356 = *p3;
    m->m_52 = self->m_16;
    post09125dc0(self, m);
    return self->m_16;
}

struct S09135ef8 { int v[1]; S09135ef8 &operator=(const S09135ef8 &s) __asm__("FUN_080641d0"); };
struct D09135ef8 {
    int f0; S09135ef8 f4; int f8;
};
struct M09135ef8 { char h[52]; int m_52; D09135ef8 d; };
M09135ef8 *create09135ef8(CHBProxy *self, int kind) __asm__("FUN_09135e74");
void post09135ef8(CHBProxy *self, M09135ef8 *m) __asm__("FUN_08093164");
int f09135ef8(CHBProxy *self, int a, const S09135ef8 &p1, const int *p2) __asm__("FUN_09135ef8");
int f09135ef8(CHBProxy *self, int a, const S09135ef8 &p1, const int *p2)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    M09135ef8 *m = create09135ef8(self, 3);
    D09135ef8 &d = m->d;
    d.f4 = p1;
    d.f8 = *p2;
    m->m_52 = self->m_16;
    post09135ef8(self, m);
    return self->m_16;
}

struct S09135fd4 { int v[1]; S09135fd4 &operator=(const S09135fd4 &s) __asm__("FUN_080641d0"); };
struct D09135fd4 {
    int f0; S09135fd4 f4; int f8;
};
struct M09135fd4 { char h[52]; int m_52; D09135fd4 d; };
M09135fd4 *create09135fd4(CHBProxy *self, int kind) __asm__("FUN_09135e74");
void post09135fd4(CHBProxy *self, M09135fd4 *m) __asm__("FUN_08093164");
int f09135fd4(CHBProxy *self, int a, const S09135fd4 &p1, const int *p2) __asm__("FUN_09135fd4");
int f09135fd4(CHBProxy *self, int a, const S09135fd4 &p1, const int *p2)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    M09135fd4 *m = create09135fd4(self, 4);
    D09135fd4 &d = m->d;
    d.f4 = p1;
    d.f8 = *p2;
    m->m_52 = self->m_16;
    post09135fd4(self, m);
    return self->m_16;
}

struct D091360b0 {
    char g0[12]; int f12; int f16; int f20;
};
struct M091360b0 { char h[52]; int m_52; D091360b0 d; };
M091360b0 *create091360b0(CHBProxy *self, int kind) __asm__("FUN_09135e74");
void post091360b0(CHBProxy *self, M091360b0 *m) __asm__("FUN_08093164");
int f091360b0(CHBProxy *self, int a, int p1, int p2, const int *p3) __asm__("FUN_091360b0");
int f091360b0(CHBProxy *self, int a, int p1, int p2, const int *const p3)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    M091360b0 *m = create091360b0(self, 0);
    D091360b0 &d = m->d;
    d.f12 = p1;
    d.f16 = p2;
    d.f20 = *p3;
    m->m_52 = self->m_16;
    post091360b0(self, m);
    return self->m_16;
}

struct S0913615c { int v[1]; S0913615c &operator=(const S0913615c &s) __asm__("FUN_080641d0"); };
struct D0913615c {
    int f0; S0913615c f4; char g8[16]; S0913615c f24; int f28; int f32;
};
struct M0913615c { char h[52]; int m_52; D0913615c d; };
M0913615c *create0913615c(CHBProxy *self, int kind) __asm__("FUN_09135e74");
void post0913615c(CHBProxy *self, M0913615c *m) __asm__("FUN_08093164");
int f0913615c(CHBProxy *self, int a, const S0913615c &p1, const S0913615c &p2, const int *p3, const int *p4) __asm__("FUN_0913615c");
int f0913615c(CHBProxy *self, int a, const S0913615c &p1, const S0913615c &p2, const int *const p3, const int *const p4)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    M0913615c *m = create0913615c(self, 5);
    D0913615c &d = m->d;
    d.f24 = p1;
    d.f4 = p2;
    d.f28 = *p3;
    d.f32 = *p4;
    m->m_52 = self->m_16;
    post0913615c(self, m);
    return self->m_16;
}

struct S091363c0 { int v[1]; S091363c0 &operator=(const S091363c0 &s) __asm__("FUN_080641d0"); };
struct D091363c0 { int f0; S091363c0 f4; int f8; char g[32]; int f44; };
struct M091363c0 { char h[52]; int m_52; D091363c0 d; };
M091363c0 *create091363c0(CHBProxy *self, int kind) __asm__("FUN_09135e74");
void post091363c0(CHBProxy *self, M091363c0 *m) __asm__("FUN_08093164");
int f091363c0(CHBProxy *self, int a, const S091363c0 &p1, const int *p2, int p3) __asm__("FUN_091363c0");
int f091363c0(CHBProxy *self, int a, const S091363c0 &p1, const int *p2, const int p3)
{
    proxyTrack(self, 0x8000000c, ++self->m_16, a);
    M091363c0 *m = create091363c0(self, 14);
    D091363c0 &d = m->d;
    d.f4 = p1;
    d.f8 = *p2;
    d.f44 = p3;
    m->m_52 = self->m_16;
    post091363c0(self, m);
    return self->m_16;
}

struct D09185960 {
    char g0[8]; int f8; int f12; char g16[88]; int f104; int f108; int f112;
};
struct M09185960 { char h[52]; int m_52; D09185960 d; };
M09185960 *create09185960(CHBProxy *self, int kind) __asm__("FUN_09185548");
void post09185960(CHBProxy *self, M09185960 *m) __asm__("FUN_08093164");
int f09185960(CHBProxy *self, int a, int p1, int p2, const int *p3, int p4, int p5) __asm__("FUN_09185960");
int f09185960(CHBProxy *self, int a, int p1, int p2, const int *const p3, const int p4, const int p5)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    M09185960 *m = create09185960(self, 12);
    D09185960 &d = m->d;
    d.f8 = p1;
    d.f12 = p2;
    d.f104 = *p3;
    d.f108 = p4;
    d.f112 = p5;
    m->m_52 = self->m_16;
    post09185960(self, m);
    return self->m_16;
}

struct D09185a78 {
    char g0[8]; int f8; int f12; char g16[112]; int f128;
};
struct M09185a78 { char h[52]; int m_52; D09185a78 d; };
M09185a78 *create09185a78(CHBProxy *self, int kind) __asm__("FUN_09185548");
void post09185a78(CHBProxy *self, M09185a78 *m) __asm__("FUN_08093164");
int f09185a78(CHBProxy *self, int a, int p1, int p2, int p3) __asm__("FUN_09185a78");
int f09185a78(CHBProxy *self, int a, int p1, int p2, const int p3)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    M09185a78 *m = create09185a78(self, 24);
    D09185a78 &d = m->d;
    d.f8 = p1;
    d.f12 = p2;
    d.f128 = p3;
    m->m_52 = self->m_16;
    post09185a78(self, m);
    return self->m_16;
}

struct D09191110 {
    char g0[16]; int f16; int f20; int f24; int f28; int f32;
};
struct M09191110 { char h[52]; int m_52; D09191110 d; };
M09191110 *create09191110(CHBProxy *self, int kind) __asm__("FUN_0919103c");
void post09191110(CHBProxy *self, M09191110 *m) __asm__("FUN_08093164");
int f09191110(CHBProxy *self, int a, int p1, int p2, const int *p3, int p4, int p5) __asm__("FUN_09191110");
int f09191110(CHBProxy *self, int a, int p1, int p2, const int *const p3, const int p4, const int p5)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    M09191110 *m = create09191110(self, 0);
    D09191110 &d = m->d;
    d.f16 = p1;
    d.f20 = p2;
    d.f24 = *p3;
    d.f28 = p4;
    d.f32 = p5;
    m->m_52 = self->m_16;
    post09191110(self, m);
    return self->m_16;
}

struct D091c48bc {
    char g0[8]; int f8; int f12; int f16;
};
struct M091c48bc { char h[52]; int m_52; D091c48bc d; };
M091c48bc *create091c48bc(CHBProxy *self, int kind) __asm__("FUN_091c480c");
void post091c48bc(CHBProxy *self, M091c48bc *m) __asm__("FUN_08093164");
int f091c48bc(CHBProxy *self, int a, int p1, int p2, const int *p3) __asm__("FUN_091c48bc");
int f091c48bc(CHBProxy *self, int a, int p1, int p2, const int *const p3)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    M091c48bc *m = create091c48bc(self, 0);
    D091c48bc &d = m->d;
    d.f8 = p1;
    d.f12 = p2;
    d.f16 = *p3;
    m->m_52 = self->m_16;
    post091c48bc(self, m);
    return self->m_16;
}

struct D091c4920 {
    int f0; char g4[16]; int f20;
};
struct M091c4920 { char h[52]; int m_52; D091c4920 d; };
M091c4920 *create091c4920(CHBProxy *self, int kind) __asm__("FUN_091c480c");
void post091c4920(CHBProxy *self, M091c4920 *m) __asm__("FUN_08093164");
int f091c4920(CHBProxy *self, int a, const int *p1, int p2) __asm__("FUN_091c4920");
int f091c4920(CHBProxy *self, int a, const int *p1, int p2)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    M091c4920 *m = create091c4920(self, 1);
    D091c4920 &d = m->d;
    m->d.f0 = *p1;
    d.f20 = p2;
    m->m_52 = self->m_16;
    post091c4920(self, m);
    return self->m_16;
}

struct T091c4d0c { int v[1]; T091c4d0c &operator=(const T091c4d0c &s) __asm__("FUN_0887d848"); };
struct S091c4d0c { int v[1]; S091c4d0c &operator=(const S091c4d0c &s) __asm__("FUN_080641d0"); };
struct D091c4d0c {
    char g0[32]; int f32; T091c4d0c f36; char g40[16]; int f56; S091c4d0c f60; int f64;
};
struct M091c4d0c { char h[52]; int m_52; D091c4d0c d; };
M091c4d0c *create091c4d0c(CHBProxy *self, int kind) __asm__("FUN_091c480c");
void post091c4d0c(CHBProxy *self, M091c4d0c *m) __asm__("FUN_08093164");
int f091c4d0c(CHBProxy *self, int a, const int *p1, const S091c4d0c &p2, const int *p3, const int *p4, const T091c4d0c &p5) __asm__("FUN_091c4d0c");
int f091c4d0c(CHBProxy *self, int a, const int *p1, const S091c4d0c &p2, const int *const p3, const int *const p4, const T091c4d0c &p5)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    M091c4d0c *m = create091c4d0c(self, 7);
    D091c4d0c &d = m->d;
    d.f56 = *p1;
    d.f60 = p2;
    d.f64 = *p3;
    d.f32 = *p4;
    d.f36 = p5;
    m->m_52 = self->m_16;
    post091c4d0c(self, m);
    return self->m_16;
}

struct T091c4da0 { int v[1]; T091c4da0 &operator=(const T091c4da0 &s) __asm__("FUN_0887d848"); };
struct D091c4da0 {
    char g0[28]; int f28; int f32; T091c4da0 f36;
};
struct M091c4da0 { char h[52]; int m_52; D091c4da0 d; };
M091c4da0 *create091c4da0(CHBProxy *self, int kind) __asm__("FUN_091c480c");
void post091c4da0(CHBProxy *self, M091c4da0 *m) __asm__("FUN_08093164");
int f091c4da0(CHBProxy *self, int a, const int *p1, const int *p2, const T091c4da0 &p3) __asm__("FUN_091c4da0");
int f091c4da0(CHBProxy *self, int a, const int *p1, const int *p2, const T091c4da0 &p3)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    M091c4da0 *m = create091c4da0(self, 5);
    D091c4da0 &d = m->d;
    d.f28 = *p1;
    d.f32 = *p2;
    d.f36 = p3;
    m->m_52 = self->m_16;
    post091c4da0(self, m);
    return self->m_16;
}

struct S091cb71c { int v[1]; S091cb71c &operator=(const S091cb71c &s) __asm__("FUN_080641d0"); };
struct D091cb71c { int f0; S091cb71c f4; S091cb71c f8; };
struct M091cb71c { char h[52]; int m_52; D091cb71c d; };
M091cb71c *create091cb71c(CHBProxy *self, int kind) __asm__("FUN_091cb684");
void post091cb71c(CHBProxy *self, M091cb71c *m) __asm__("FUN_08093164");
int f091cb71c(CHBProxy *self, int a, const int *p1, const S091cb71c &p2, const S091cb71c &p3) __asm__("FUN_091cb71c");
int f091cb71c(CHBProxy *self, int a, const int *p1, const S091cb71c &p2, const S091cb71c &p3)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    M091cb71c *m = create091cb71c(self, 2);
    m->d.f0 = *p1;
    m->d.f4 = p2;
    m->d.f8 = p3;
    m->m_52 = self->m_16;
    post091cb71c(self, m);
    return self->m_16;
}
