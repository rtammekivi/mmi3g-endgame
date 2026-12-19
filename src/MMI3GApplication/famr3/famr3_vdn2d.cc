/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB0850e754D2Ev=0x08c603d4 _ZTV9V0850e754=0x09547134 _ZN9V0850e754D0Ev=0x0850e754 _ZN10VB0850e914D2Ev=0x08c603d4 _ZTV9V0850e914=0x09545efc _ZN9V0850e914D0Ev=0x0850e914 _ZN10VB0850ead4D2Ev=0x08c603d4 _ZTV9V0850ead4=0x095468c0 _ZN9V0850ead4D0Ev=0x0850ead4 _ZN10VB0850f79cD2Ev=0x08c603d4 _ZTV9V0850f79c=0x09546074 _ZN9V0850f79cD0Ev=0x0850f79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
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
struct VB0850e754 {
    virtual ~VB0850e754();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850e754 : VB0850e754 {
    virtual void key();
    ~V0850e754();
    PL l0;
    PL l1;
};
V0850e754::~V0850e754()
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

struct VB0850e914 {
    virtual ~VB0850e914();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850e914 : VB0850e914 {
    virtual void key();
    ~V0850e914();
    PL l0;
    PL l1;
};
V0850e914::~V0850e914()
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

struct VB0850ead4 {
    virtual ~VB0850ead4();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850ead4 : VB0850ead4 {
    virtual void key();
    ~V0850ead4();
    PL l0;
    PL l1;
};
V0850ead4::~V0850ead4()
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

struct VB0850f79c {
    virtual ~VB0850f79c();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V0850f79c : VB0850f79c {
    virtual void key();
    ~V0850f79c();
    PL l0;
    PL l1;
};
V0850f79c::~V0850f79c()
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
