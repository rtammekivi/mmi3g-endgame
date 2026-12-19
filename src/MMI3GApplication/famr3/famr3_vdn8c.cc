/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB084ee0acD2Ev=0x08c603d4 _ZTV9V084ee0ac=0x095437c4 _ZN9V084ee0acD1Ev=0x084ee0ac _ZN10VB084ee5a4D2Ev=0x08c603d4 _ZTV9V084ee5a4=0x0954333c _ZN9V084ee5a4D1Ev=0x084ee5a4 _ZN10VB084f02f4D2Ev=0x08c603d4 _ZTV9V084f02f4=0x0954224c _ZN9V084f02f4D1Ev=0x084f02f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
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
struct VB084ee0ac {
    virtual ~VB084ee0ac();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084ee0ac : VB084ee0ac {
    virtual void key();
    ~V084ee0ac();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    PL l7;
};
V084ee0ac::~V084ee0ac()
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
    for (i = n - 1; i >= 0; i--) {
        O *o = *l5.at(i);
        l5.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l6.at(i);
        l6.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l7.at(i);
        l7.remove(i, i);
        delete o;
    }
    vunreg(vctx(), m136);
}

struct VB084ee5a4 {
    virtual ~VB084ee5a4();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084ee5a4 : VB084ee5a4 {
    virtual void key();
    ~V084ee5a4();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    PL l7;
};
V084ee5a4::~V084ee5a4()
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
    for (i = n - 1; i >= 0; i--) {
        O *o = *l5.at(i);
        l5.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l6.at(i);
        l6.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l7.at(i);
        l7.remove(i, i);
        delete o;
    }
    vunreg(vctx(), m136);
}

struct VB084f02f4 {
    virtual ~VB084f02f4();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084f02f4 : VB084f02f4 {
    virtual void key();
    ~V084f02f4();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    PL l7;
};
V084f02f4::~V084f02f4()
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
    for (i = n - 1; i >= 0; i--) {
        O *o = *l5.at(i);
        l5.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l6.at(i);
        l6.remove(i, i);
        delete o;
    }
    for (i = n - 1; i >= 0; i--) {
        O *o = *l7.at(i);
        l7.remove(i, i);
        delete o;
    }
    vunreg(vctx(), m136);
}
