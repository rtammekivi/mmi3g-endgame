/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9V08076fb8=0x08076fb0 _ZN9V08076fb8C1Ei=0x08054680 _ZN9V08076fb8C2Ev=0x080546d4 _ZN9V08076fb8C1Ev=0x08054724 _ZN9V08076fd0C2Ev=0x0805e164 _ZN9R08076fb8C1EPv=0x08054170 */

struct V08076fe4 {
    virtual ~V08076fe4();
    virtual int p2() = 0;
    virtual void p3() = 0;
    virtual void p4();
    virtual int p5() = 0;
};

struct V08076fe8 {
    virtual ~V08076fe8();
    virtual void q2() = 0;
    virtual int q3() = 0;
    virtual void q4();
    virtual int q5() = 0;
};

struct V08076fd0 : V08076fe4, V08076fe8 {
    V08076fd0();
    virtual ~V08076fd0();
};

struct R08076fb8 {
    void *p;
    R08076fb8(void *q);
};

struct V08076fb8 : V08076fd0 {
    R08076fb8 m8;
    int m12;
    int m16;
    int m20;
    V08076fb8();
    V08076fb8(int n);
    virtual ~V08076fb8();
    virtual int p2();
    virtual void p3();
    virtual int p5();
    virtual void q2();
    virtual int q3();
    virtual int q5();
};

void *alloc08054680(int n) __asm__("FUN_08054484");

V08076fb8::V08076fb8(int n) : m8(alloc08054680(n)), m12(n), m16(0), m20(0)
{
}

V08076fb8::V08076fb8() : m8(alloc08054680(0)), m12(0), m16(0), m20(0)
{
}
