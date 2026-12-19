/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10VB084eea18D2Ev=0x08c603d4 _ZTV9V084eea18=0x09542cf4 _ZN9V084eea18D0Ev=0x084eea18 _ZN10VB084eee88D2Ev=0x08c603d4 _ZTV9V084eee88=0x09542c80 _ZN9V084eee88D0Ev=0x084eee88 _ZN10VB084ef9c4D2Ev=0x08c603d4 _ZTV9V084ef9c4=0x09541f34 _ZN9V084ef9c4D0Ev=0x084ef9c4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2PLD1Ev=0x0805f374 _ZdlPv=0x0807e414 */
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
struct VB084eea18 {
    virtual ~VB084eea18();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084eea18 : VB084eea18 {
    virtual void key();
    ~V084eea18();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
};
V084eea18::~V084eea18()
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
    vunreg(vctx(), m136);
}

struct VB084eee88 {
    virtual ~VB084eee88();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084eee88 : VB084eee88 {
    virtual void key();
    ~V084eee88();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
};
V084eee88::~V084eee88()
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
    vunreg(vctx(), m136);
}

struct VB084ef9c4 {
    virtual ~VB084ef9c4();
    char pad[132];
    int m136;
    char pad2[286];
    unsigned char n;
    char pad3[13];
};
struct V084ef9c4 : VB084ef9c4 {
    virtual void key();
    ~V084ef9c4();
    PL l0;
    PL l1;
    PL l2;
    PL l3;
    PL l4;
    PL l5;
    PL l6;
};
V084ef9c4::~V084ef9c4()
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
    vunreg(vctx(), m136);
}
