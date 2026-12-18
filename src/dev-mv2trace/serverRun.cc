/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0804584c _ZN9V0804eab8C1Ei=0x080493f4 _ZN9V0804eadcC1Ev=0x080495c8 _ZN9B0804911c4openEi=0x08048ff4 _ZN9B0804911c3runEv=0x080492c8 */

void *operator new(unsigned int size) throw();
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_08046300");
void sleep08046ae4(unsigned int ms) __asm__("FUN_08046ae4");
void post0804a3f0(void *p, void *o) __asm__("FUN_0804a3f0");
void next0804a600(void *s) __asm__("FUN_0804a600");
void run0804a330(void *t) __asm__("FUN_0804a330");
extern char none0804a3f0[] __asm__("d_08051920");

struct X08049178 {
    virtual void f0();
    virtual void f1();
    virtual int f2();
    virtual int f3();
    virtual void f4();
    virtual int f5();
    virtual int f6();
    virtual int f7();
    virtual int f8();
};

struct O0804911c {
    virtual ~O0804911c();
    virtual int open();
    virtual int f3(int a);
    virtual void f4();
    virtual int f5();
    virtual void *f6();
};

struct V0804eab8 : O0804911c {
    char m[36];
    V0804eab8(int port);
};

struct V0804eadc : O0804911c {
    void *m4;
    V0804eadc();
};

struct B0804911c;
void stop0804928c(B0804911c *s) __asm__("FUN_0804928c");

struct B0804911c {
    X08049178 *m0;
    int m4;
    char m8[0x20a0 - 8];
    char m20a0[0x20f8 - 0x20a0];
    int m20f8;
    O0804911c *m20fc;
    int open(int mode);
    void run();
};

int B0804911c::open(int mode)
{
    if (m20fc) {
        delete m20fc;
        m20fc = 0;
    }
    int r = 0;
    switch (mode) {
    case 0:
        m20fc = new V0804eab8(m0->f2());
        r = m20fc->open();
        if (!r)
            hbLog(0, 1, "Cannot open server socket at port %d", m0->f2());
        break;
    case 1:
        m20fc = new V0804eadc;
        r = m20fc->open();
        if (!r)
            hbLog(0, 1, "Cannot open trace console");
        break;
    }
    return r;
}

void B0804911c::run()
{
    sleep08046ae4(m0->f5() * 1000);
    if (!open(m0->f7()))
        stop0804928c(this);
    while (m20f8 && m20fc) {
        if (!m20fc->f5()) {
            post0804a3f0(m8, none0804a3f0);
            O0804911c *c = m20fc;
            if (c->f3(m0->f3()) && m20f8) {
                post0804a3f0(m8, m20fc->f6());
                if (!m0->f8())
                    run0804a330(m20a0);
            }
        }
        if (m20fc->f5() && m20f8)
            next0804a600(m8);
    }
    post0804a3f0(m8, none0804a3f0);
}
