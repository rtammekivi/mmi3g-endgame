/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB0850e014D2Ev=0x08c603d4 _ZTV9V0850e014=0x0954862c _ZN9V0850e014D0Ev=0x0850e014 _ZN10VB0850e254D2Ev=0x08c603d4 _ZTV9V0850e254=0x09547424 _ZN9V0850e254D0Ev=0x0850e254 _ZN10VB0850ec94D2Ev=0x08c603d4 _ZTV9V0850ec94=0x095476a4 _ZN9V0850ec94D0Ev=0x0850ec94 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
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
struct VB0850e014 {
    virtual ~VB0850e014();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850e014 : VB0850e014 {
    virtual void key();
    ~V0850e014();
    PL l0;
    PL l1;
    PL l2;
};
V0850e014::~V0850e014()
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
    vunreg(vctx(), m136);
}

struct VB0850e254 {
    virtual ~VB0850e254();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850e254 : VB0850e254 {
    virtual void key();
    ~V0850e254();
    PL l0;
    PL l1;
    PL l2;
};
V0850e254::~V0850e254()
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
    vunreg(vctx(), m136);
}

struct VB0850ec94 {
    virtual ~VB0850ec94();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850ec94 : VB0850ec94 {
    virtual void key();
    ~V0850ec94();
    PL l0;
    PL l1;
    PL l2;
};
V0850ec94::~V0850ec94()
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
    vunreg(vctx(), m136);
}
