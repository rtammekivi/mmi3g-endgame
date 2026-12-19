/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB0850e838D2Ev=0x08c603d4 _ZTV9V0850e838=0x09547134 _ZN9V0850e838D1Ev=0x0850e838 _ZN10VB0850e9f8D2Ev=0x08c603d4 _ZTV9V0850e9f8=0x09545efc _ZN9V0850e9f8D1Ev=0x0850e9f8 _ZN10VB0850ebb8D2Ev=0x08c603d4 _ZTV9V0850ebb8=0x095468c0 _ZN9V0850ebb8D1Ev=0x0850ebb8 _ZN10VB0850f880D2Ev=0x08c603d4 _ZTV9V0850f880=0x09546074 _ZN9V0850f880D1Ev=0x0850f880 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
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
struct VB0850e838 {
    virtual ~VB0850e838();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850e838 : VB0850e838 {
    virtual void key();
    ~V0850e838();
    PL l0;
    PL l1;
};
V0850e838::~V0850e838()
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
    vunreg(vctx(), m136);
}

struct VB0850e9f8 {
    virtual ~VB0850e9f8();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850e9f8 : VB0850e9f8 {
    virtual void key();
    ~V0850e9f8();
    PL l0;
    PL l1;
};
V0850e9f8::~V0850e9f8()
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
    vunreg(vctx(), m136);
}

struct VB0850ebb8 {
    virtual ~VB0850ebb8();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850ebb8 : VB0850ebb8 {
    virtual void key();
    ~V0850ebb8();
    PL l0;
    PL l1;
};
V0850ebb8::~V0850ebb8()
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
    vunreg(vctx(), m136);
}

struct VB0850f880 {
    virtual ~VB0850f880();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850f880 : VB0850f880 {
    virtual void key();
    ~V0850f880();
    PL l0;
    PL l1;
};
V0850f880::~V0850f880()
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
    vunreg(vctx(), m136);
}
