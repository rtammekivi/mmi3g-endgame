/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CMessagePostData {
    void *m_0;
    int m_4;
    int m_8;
    int m_12;
};

struct CMessagePost {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    int m_4;
    char m_8[12];
    CMessagePostData m_data;
};

struct C080888a8 {
    CMessagePost *create() __asm__("FUN_080885e8");
    void f(int b, int c, int d, const int e) __asm__("FUN_080888a8");
};

void C080888a8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0808a75c {
    CMessagePost *create() __asm__("FUN_0808a064");
    void f(int b, int c, int d, const int e) __asm__("FUN_0808a75c");
};

void C0808a75c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C080d1d8c {
    CMessagePost *create() __asm__("FUN_080d19a8");
    void f(int b, int c, int d, const int e) __asm__("FUN_080d1d8c");
};

void C080d1d8c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C080ebb9c {
    CMessagePost *create() __asm__("FUN_080eb9d0");
    void f(int b, int c, int d, const int e) __asm__("FUN_080ebb9c");
};

void C080ebb9c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C080f00f4 {
    CMessagePost *create() __asm__("FUN_080eff04");
    void f(int b, int c, int d, const int e) __asm__("FUN_080f00f4");
};

void C080f00f4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C080f2d38 {
    CMessagePost *create() __asm__("FUN_080f2b54");
    void f(int b, int c, int d, const int e) __asm__("FUN_080f2d38");
};

void C080f2d38::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08106e3c {
    CMessagePost *create() __asm__("FUN_08105c20");
    void f(int b, int c, int d, const int e) __asm__("FUN_08106e3c");
};

void C08106e3c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08177324 {
    CMessagePost *create() __asm__("FUN_08175568");
    void f(int b, int c, int d, const int e) __asm__("FUN_08177324");
};

void C08177324::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081cc9b0 {
    CMessagePost *create() __asm__("FUN_081cc224");
    void f(int b, int c, int d, const int e) __asm__("FUN_081cc9b0");
};

void C081cc9b0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081ce9fc {
    CMessagePost *create() __asm__("FUN_081ce538");
    void f(int b, int c, int d, const int e) __asm__("FUN_081ce9fc");
};

void C081ce9fc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081d0f28 {
    CMessagePost *create() __asm__("FUN_081d0878");
    void f(int b, int c, int d, const int e) __asm__("FUN_081d0f28");
};

void C081d0f28::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081d37dc {
    CMessagePost *create() __asm__("FUN_081d2f04");
    void f(int b, int c, int d, const int e) __asm__("FUN_081d37dc");
};

void C081d37dc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081d6834 {
    CMessagePost *create() __asm__("FUN_081d6300");
    void f(int b, int c, int d, const int e) __asm__("FUN_081d6834");
};

void C081d6834::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081d8450 {
    CMessagePost *create() __asm__("FUN_081d7e4c");
    void f(int b, int c, int d, const int e) __asm__("FUN_081d8450");
};

void C081d8450::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081da93c {
    CMessagePost *create() __asm__("FUN_081da6ac");
    void f(int b, int c, int d, const int e) __asm__("FUN_081da93c");
};

void C081da93c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081dbffc {
    CMessagePost *create() __asm__("FUN_081dbc00");
    void f(int b, int c, int d, const int e) __asm__("FUN_081dbffc");
};

void C081dbffc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081dd4f4 {
    CMessagePost *create() __asm__("FUN_081dd07c");
    void f(int b, int c, int d, const int e) __asm__("FUN_081dd4f4");
};

void C081dd4f4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C081df668 {
    CMessagePost *create() __asm__("FUN_081deccc");
    void f(int b, int c, int d, const int e) __asm__("FUN_081df668");
};

void C081df668::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0838deb4 {
    CMessagePost *create() __asm__("FUN_0838dbd0");
    void f(int b, int c, int d, const int e) __asm__("FUN_0838deb4");
};

void C0838deb4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08391244 {
    CMessagePost *create() __asm__("FUN_0839082c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08391244");
};

void C08391244::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08395ff0 {
    CMessagePost *create() __asm__("FUN_08395380");
    void f(int b, int c, int d, const int e) __asm__("FUN_08395ff0");
};

void C08395ff0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0844a600 {
    CMessagePost *create() __asm__("FUN_0844a128");
    void f(int b, int c, int d, const int e) __asm__("FUN_0844a600");
};

void C0844a600::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0844cedc {
    CMessagePost *create() __asm__("FUN_0844cc44");
    void f(int b, int c, int d, const int e) __asm__("FUN_0844cedc");
};

void C0844cedc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0844ed80 {
    CMessagePost *create() __asm__("FUN_0844e9bc");
    void f(int b, int c, int d, const int e) __asm__("FUN_0844ed80");
};

void C0844ed80::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08451518 {
    CMessagePost *create() __asm__("FUN_084511f8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08451518");
};

void C08451518::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08452e84 {
    CMessagePost *create() __asm__("FUN_08452cac");
    void f(int b, int c, int d, const int e) __asm__("FUN_08452e84");
};

void C08452e84::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084544a8 {
    CMessagePost *create() __asm__("FUN_084541ac");
    void f(int b, int c, int d, const int e) __asm__("FUN_084544a8");
};

void C084544a8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0845631c {
    CMessagePost *create() __asm__("FUN_08455f94");
    void f(int b, int c, int d, const int e) __asm__("FUN_0845631c");
};

void C0845631c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0845921c {
    CMessagePost *create() __asm__("FUN_08458f20");
    void f(int b, int c, int d, const int e) __asm__("FUN_0845921c");
};

void C0845921c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0845c55c {
    CMessagePost *create() __asm__("FUN_0845bde0");
    void f(int b, int c, int d, const int e) __asm__("FUN_0845c55c");
};

void C0845c55c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0845edcc {
    CMessagePost *create() __asm__("FUN_0845eb50");
    void f(int b, int c, int d, const int e) __asm__("FUN_0845edcc");
};

void C0845edcc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084628c4 {
    CMessagePost *create() __asm__("FUN_08461fb4");
    void f(int b, int c, int d, const int e) __asm__("FUN_084628c4");
};

void C084628c4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08466000 {
    CMessagePost *create() __asm__("FUN_08465b10");
    void f(int b, int c, int d, const int e) __asm__("FUN_08466000");
};

void C08466000::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084688d0 {
    CMessagePost *create() __asm__("FUN_0846880c");
    void f(int b, int c, int d, const int e) __asm__("FUN_084688d0");
};

void C084688d0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0846fd78 {
    CMessagePost *create() __asm__("FUN_0846f918");
    void f(int b, int c, int d, const int e) __asm__("FUN_0846fd78");
};

void C0846fd78::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08472b00 {
    CMessagePost *create() __asm__("FUN_0847287c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08472b00");
};

void C08472b00::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084784cc {
    CMessagePost *create() __asm__("FUN_08477fbc");
    void f(int b, int c, int d, const int e) __asm__("FUN_084784cc");
};

void C084784cc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0847c23c {
    CMessagePost *create() __asm__("FUN_0847baa0");
    void f(int b, int c, int d, const int e) __asm__("FUN_0847c23c");
};

void C0847c23c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0847e370 {
    CMessagePost *create() __asm__("FUN_0847dc7c");
    void f(int b, int c, int d, const int e) __asm__("FUN_0847e370");
};

void C0847e370::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0848a9f8 {
    CMessagePost *create() __asm__("FUN_0848a5f4");
    void f(int b, int c, int d, const int e) __asm__("FUN_0848a9f8");
};

void C0848a9f8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0848cd18 {
    CMessagePost *create() __asm__("FUN_0848c92c");
    void f(int b, int c, int d, const int e) __asm__("FUN_0848cd18");
};

void C0848cd18::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084c8ccc {
    CMessagePost *create() __asm__("FUN_084c8810");
    void f(int b, int c, int d, const int e) __asm__("FUN_084c8ccc");
};

void C084c8ccc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084ceec8 {
    CMessagePost *create() __asm__("FUN_084ceb50");
    void f(int b, int c, int d, const int e) __asm__("FUN_084ceec8");
};

void C084ceec8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C084d8434 {
    CMessagePost *create() __asm__("FUN_084d796c");
    void f(int b, int c, int d, const int e) __asm__("FUN_084d8434");
};

void C084d8434::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08524b20 {
    CMessagePost *create() __asm__("FUN_085248dc");
    void f(int b, int c, int d, const int e) __asm__("FUN_08524b20");
};

void C08524b20::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08527b8c {
    CMessagePost *create() __asm__("FUN_08527838");
    void f(int b, int c, int d, const int e) __asm__("FUN_08527b8c");
};

void C08527b8c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C085299c8 {
    CMessagePost *create() __asm__("FUN_085295f0");
    void f(int b, int c, int d, const int e) __asm__("FUN_085299c8");
};

void C085299c8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0852af40 {
    CMessagePost *create() __asm__("FUN_0852ac34");
    void f(int b, int c, int d, const int e) __asm__("FUN_0852af40");
};

void C0852af40::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0852c11c {
    CMessagePost *create() __asm__("FUN_0852bd00");
    void f(int b, int c, int d, const int e) __asm__("FUN_0852c11c");
};

void C0852c11c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0853837c {
    CMessagePost *create() __asm__("FUN_0853803c");
    void f(int b, int c, int d, const int e) __asm__("FUN_0853837c");
};

void C0853837c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0853fffc {
    CMessagePost *create() __asm__("FUN_0853fcf0");
    void f(int b, int c, int d, const int e) __asm__("FUN_0853fffc");
};

void C0853fffc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C085422ac {
    CMessagePost *create() __asm__("FUN_085420c4");
    void f(int b, int c, int d, const int e) __asm__("FUN_085422ac");
};

void C085422ac::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C085f38d8 {
    CMessagePost *create() __asm__("FUN_085f35cc");
    void f(int b, int c, int d, const int e) __asm__("FUN_085f38d8");
};

void C085f38d8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C085f5cb0 {
    CMessagePost *create() __asm__("FUN_085f5460");
    void f(int b, int c, int d, const int e) __asm__("FUN_085f5cb0");
};

void C085f5cb0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0860857c {
    CMessagePost *create() __asm__("FUN_08608310");
    void f(int b, int c, int d, const int e) __asm__("FUN_0860857c");
};

void C0860857c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C086bfd94 {
    CMessagePost *create() __asm__("FUN_086bfbb0");
    void f(int b, int c, int d, const int e) __asm__("FUN_086bfd94");
};

void C086bfd94::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C086c3428 {
    CMessagePost *create() __asm__("FUN_086c2cfc");
    void f(int b, int c, int d, const int e) __asm__("FUN_086c3428");
};

void C086c3428::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08705c38 {
    CMessagePost *create() __asm__("FUN_087059a4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08705c38");
};

void C08705c38::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08706b80 {
    CMessagePost *create() __asm__("FUN_08706914");
    void f(int b, int c, int d, const int e) __asm__("FUN_08706b80");
};

void C08706b80::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08708444 {
    CMessagePost *create() __asm__("FUN_087081a8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08708444");
};

void C08708444::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08712790 {
    CMessagePost *create() __asm__("FUN_087110c4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08712790");
};

void C08712790::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08719a38 {
    CMessagePost *create() __asm__("FUN_087195c0");
    void f(int b, int c, int d, const int e) __asm__("FUN_08719a38");
};

void C08719a38::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0871ba5c {
    CMessagePost *create() __asm__("FUN_0871b838");
    void f(int b, int c, int d, const int e) __asm__("FUN_0871ba5c");
};

void C0871ba5c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0871e09c {
    CMessagePost *create() __asm__("FUN_0871de48");
    void f(int b, int c, int d, const int e) __asm__("FUN_0871e09c");
};

void C0871e09c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08721214 {
    CMessagePost *create() __asm__("FUN_08720c8c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08721214");
};

void C08721214::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08723ebc {
    CMessagePost *create() __asm__("FUN_08723bd4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08723ebc");
};

void C08723ebc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08726bb8 {
    CMessagePost *create() __asm__("FUN_087269f8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08726bb8");
};

void C08726bb8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0872c3c8 {
    CMessagePost *create() __asm__("FUN_0872bb2c");
    void f(int b, int c, int d, const int e) __asm__("FUN_0872c3c8");
};

void C0872c3c8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C087321bc {
    CMessagePost *create() __asm__("FUN_08731934");
    void f(int b, int c, int d, const int e) __asm__("FUN_087321bc");
};

void C087321bc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08737f8c {
    CMessagePost *create() __asm__("FUN_08737bc4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08737f8c");
};

void C08737f8c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08768a7c {
    CMessagePost *create() __asm__("FUN_08768890");
    void f(int b, int c, int d, const int e) __asm__("FUN_08768a7c");
};

void C08768a7c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0876bdd4 {
    CMessagePost *create() __asm__("FUN_0876b6f8");
    void f(int b, int c, int d, const int e) __asm__("FUN_0876bdd4");
};

void C0876bdd4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C088d2d64 {
    CMessagePost *create() __asm__("FUN_088d2b4c");
    void f(int b, int c, int d, const int e) __asm__("FUN_088d2d64");
};

void C088d2d64::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C088d3ee8 {
    CMessagePost *create() __asm__("FUN_088d3ccc");
    void f(int b, int c, int d, const int e) __asm__("FUN_088d3ee8");
};

void C088d3ee8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C0895da60 {
    CMessagePost *create() __asm__("FUN_0895d7c0");
    void f(int b, int c, int d, const int e) __asm__("FUN_0895da60");
};

void C0895da60::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C089bde98 {
    CMessagePost *create() __asm__("FUN_089bdc80");
    void f(int b, int c, int d, const int e) __asm__("FUN_089bde98");
};

void C089bde98::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C089c8440 {
    CMessagePost *create() __asm__("FUN_089c82f0");
    void f(int b, int c, int d, const int e) __asm__("FUN_089c8440");
};

void C089c8440::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C089c99d8 {
    CMessagePost *create() __asm__("FUN_089c9778");
    void f(int b, int c, int d, const int e) __asm__("FUN_089c99d8");
};

void C089c99d8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C089ee7f8 {
    CMessagePost *create() __asm__("FUN_089ee494");
    void f(int b, int c, int d, const int e) __asm__("FUN_089ee7f8");
};

void C089ee7f8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08d2304c {
    CMessagePost *create() __asm__("FUN_08d22da8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08d2304c");
};

void C08d2304c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08d249f4 {
    CMessagePost *create() __asm__("FUN_08d2461c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08d249f4");
};

void C08d249f4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08d25fc4 {
    CMessagePost *create() __asm__("FUN_08d25c30");
    void f(int b, int c, int d, const int e) __asm__("FUN_08d25fc4");
};

void C08d25fc4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08d2707c {
    CMessagePost *create() __asm__("FUN_08d26e2c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08d2707c");
};

void C08d2707c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08d2c080 {
    CMessagePost *create() __asm__("FUN_08d2ae34");
    void f(int b, int c, int d, const int e) __asm__("FUN_08d2c080");
};

void C08d2c080::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08d5f2b0 {
    CMessagePost *create() __asm__("FUN_08d5f0bc");
    void f(int b, int c, int d, const int e) __asm__("FUN_08d5f2b0");
};

void C08d5f2b0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08da4a18 {
    CMessagePost *create() __asm__("FUN_08da492c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08da4a18");
};

void C08da4a18::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08dcb288 {
    CMessagePost *create() __asm__("FUN_08dca828");
    void f(int b, int c, int d, const int e) __asm__("FUN_08dcb288");
};

void C08dcb288::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08dcc9bc {
    CMessagePost *create() __asm__("FUN_08dcc5b4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08dcc9bc");
};

void C08dcc9bc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08dd009c {
    CMessagePost *create() __asm__("FUN_08dcfb4c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08dd009c");
};

void C08dd009c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08dd2ba0 {
    CMessagePost *create() __asm__("FUN_08dd2804");
    void f(int b, int c, int d, const int e) __asm__("FUN_08dd2ba0");
};

void C08dd2ba0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08dd3dc0 {
    CMessagePost *create() __asm__("FUN_08dd3c10");
    void f(int b, int c, int d, const int e) __asm__("FUN_08dd3dc0");
};

void C08dd3dc0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08de8004 {
    CMessagePost *create() __asm__("FUN_08de7bec");
    void f(int b, int c, int d, const int e) __asm__("FUN_08de8004");
};

void C08de8004::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08dea510 {
    CMessagePost *create() __asm__("FUN_08dea21c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08dea510");
};

void C08dea510::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08decb2c {
    CMessagePost *create() __asm__("FUN_08dec8e8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08decb2c");
};

void C08decb2c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08deeeb4 {
    CMessagePost *create() __asm__("FUN_08deec6c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08deeeb4");
};

void C08deeeb4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08e453d0 {
    CMessagePost *create() __asm__("FUN_08e45168");
    void f(int b, int c, int d, const int e) __asm__("FUN_08e453d0");
};

void C08e453d0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08e4a7b8 {
    CMessagePost *create() __asm__("FUN_08e4a5ac");
    void f(int b, int c, int d, const int e) __asm__("FUN_08e4a7b8");
};

void C08e4a7b8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08e4bd5c {
    CMessagePost *create() __asm__("FUN_08e4bb90");
    void f(int b, int c, int d, const int e) __asm__("FUN_08e4bd5c");
};

void C08e4bd5c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08e4d858 {
    CMessagePost *create() __asm__("FUN_08e4d5e8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08e4d858");
};

void C08e4d858::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08f5a814 {
    CMessagePost *create() __asm__("FUN_08f5a364");
    void f(int b, int c, int d, const int e) __asm__("FUN_08f5a814");
};

void C08f5a814::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08f5fab4 {
    CMessagePost *create() __asm__("FUN_08f5f228");
    void f(int b, int c, int d, const int e) __asm__("FUN_08f5fab4");
};

void C08f5fab4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08f64b64 {
    CMessagePost *create() __asm__("FUN_08f63fd4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08f64b64");
};

void C08f64b64::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08f6a9e0 {
    CMessagePost *create() __asm__("FUN_08f6a1c8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08f6a9e0");
};

void C08f6a9e0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fad368 {
    CMessagePost *create() __asm__("FUN_08fad140");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fad368");
};

void C08fad368::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fadc44 {
    CMessagePost *create() __asm__("FUN_08fad9c8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fadc44");
};

void C08fadc44::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fae608 {
    CMessagePost *create() __asm__("FUN_08fae274");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fae608");
};

void C08fae608::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08faf2ec {
    CMessagePost *create() __asm__("FUN_08faef48");
    void f(int b, int c, int d, const int e) __asm__("FUN_08faf2ec");
};

void C08faf2ec::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fb33a8 {
    CMessagePost *create() __asm__("FUN_08fb2950");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fb33a8");
};

void C08fb33a8::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fb6178 {
    CMessagePost *create() __asm__("FUN_08fb5ef8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fb6178");
};

void C08fb6178::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fb781c {
    CMessagePost *create() __asm__("FUN_08fb7764");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fb781c");
};

void C08fb781c::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fba030 {
    CMessagePost *create() __asm__("FUN_08fb9ed4");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fba030");
};

void C08fba030::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fd2c04 {
    CMessagePost *create() __asm__("FUN_08fd270c");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fd2c04");
};

void C08fd2c04::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fdd398 {
    CMessagePost *create() __asm__("FUN_08fdd1d0");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fdd398");
};

void C08fdd398::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fde2f0 {
    CMessagePost *create() __asm__("FUN_08fde094");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fde2f0");
};

void C08fde2f0::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fe00b4 {
    CMessagePost *create() __asm__("FUN_08fdfd28");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fe00b4");
};

void C08fe00b4::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08fe31ac {
    CMessagePost *create() __asm__("FUN_08fe2f04");
    void f(int b, int c, int d, const int e) __asm__("FUN_08fe31ac");
};

void C08fe31ac::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}
