/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB084ef480D2Ev=0x08c603d4 _ZTV9V084ef480=0x09542168 _ZN9V084ef480D0Ev=0x084ef480 _ZN10VB0850f194D2Ev=0x08c603d4 _ZTV9V0850f194=0x09546e70 _ZN9V0850f194D0Ev=0x0850f194 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
struct O {
    virtual ~O();
};
struct PL {
    O **at(int i) __asm__("FUN_0805f3e4");
    void remove(int a, int b) __asm__("FUN_080772e0");
    ~PL();
    char b[16];
};
void *vctx() __asm__("FUN_08c59114");
void vunreg(void *c, int h) __asm__("FUN_08c59a58");
struct VB084ef480 {
    virtual ~VB084ef480();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084ef480 : VB084ef480 {
    virtual void key();
    ~V084ef480();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
};
V084ef480::~V084ef480()
{
    int i;
    for (i = n - 1; i >= 0; i--) {
        O *o = *l0.at(i);
        l0.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l1.at(i);
        l1.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l2.at(i);
        l2.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l3.at(i);
        l3.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l4.at(i);
        l4.remove(i, i);
        delete o;
    }
    vunreg(vctx(), m136);
}

struct VB0850f194 {
    virtual ~VB0850f194();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850f194 : VB0850f194 {
    virtual void key();
    ~V0850f194();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
};
V0850f194::~V0850f194()
{
    int i;
    for (i = n - 1; i >= 0; i--) {
        O *o = *l0.at(i);
        l0.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l1.at(i);
        l1.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l2.at(i);
        l2.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l3.at(i);
        l3.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l4.at(i);
        l4.remove(i, i);
        delete o;
    }
    vunreg(vctx(), m136);
}
