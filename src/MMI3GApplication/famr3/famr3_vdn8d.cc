/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB084ede2cD2Ev=0x08c603d4 _ZTV9V084ede2c=0x095437c4 _ZN9V084ede2cD0Ev=0x084ede2c _ZN10VB084ee324D2Ev=0x08c603d4 _ZTV9V084ee324=0x0954333c _ZN9V084ee324D0Ev=0x084ee324 _ZN10VB084f0074D2Ev=0x08c603d4 _ZTV9V084f0074=0x0954224c _ZN9V084f0074D0Ev=0x084f0074 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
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
struct VB084ede2c {
    virtual ~VB084ede2c();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084ede2c : VB084ede2c {
    virtual void key();
    ~V084ede2c();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    PL l7;
};
V084ede2c::~V084ede2c()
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

struct VB084ee324 {
    virtual ~VB084ee324();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084ee324 : VB084ee324 {
    virtual void key();
    ~V084ee324();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    PL l7;
};
V084ee324::~V084ee324()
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

struct VB084f0074 {
    virtual ~VB084f0074();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084f0074 : VB084f0074 {
    virtual void key();
    ~V084f0074();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
    PL l7;
};
V084f0074::~V084f0074()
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
