/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Rec {
    char m_0[28];
    int m_28;
    char m_32[4];
    char m_36[4];
};

struct Peer {
};

class Owner;

struct HolderA {
    int fn40(int v) __asm__("FUN_08970040");
    int fn80(int v) __asm__("FUN_08970080");
};

struct Slot {
    char m_0[4];
};

struct HolderB {
    virtual void v0();
    virtual int call(const Slot &a, const Slot &b);
};

HolderA *holderA(Peer *p) __asm__("FUN_08968024");
HolderB *holderB(Peer *p) __asm__("FUN_08968046");
extern const CHBTraceInfo trace08970ecc __asm__("d_09d05e38");
Rec *rec08970ecc(Owner *o) __asm__("FUN_08970328");
extern const CHBTraceInfo trace08970f28 __asm__("d_09d05e2c");
Rec *rec08970f28(Owner *o) __asm__("FUN_089703c0");
extern const CHBTraceInfo trace08970ff4 __asm__("d_09d05e14");
Rec *rec08970ff4(Owner *o) __asm__("FUN_089703c0");
extern const CHBTraceInfo trace08970e04 __asm__("d_09d05e5c");
Rec *rec08970e04(Owner *o) __asm__("FUN_08970290");
extern const CHBTraceInfo trace08970e68 __asm__("d_09d05e44");
Rec *rec08970e68(Owner *o) __asm__("FUN_08970328");
extern const CHBTraceInfo trace08971050 __asm__("d_09d05e08");
Rec *rec08971050(Owner *o) __asm__("FUN_089703c0");

class Owner {
public:
    void f08970ecc() __asm__("FUN_08970ecc");
    void f08970f28() __asm__("FUN_08970f28");
    void f08970ff4() __asm__("FUN_08970ff4");
    void f08970e04() __asm__("FUN_08970e04");
    void f08970e68() __asm__("FUN_08970e68");
    void f08971050() __asm__("FUN_08971050");

private:
    char m_0[8];
    Peer *m_8;
};

void Owner::f08970ecc()
{
    CHBTrace trace(&trace08970ecc);
    Rec *r = rec08970ecc(this);
    if (r)
        holderA(m_8)->fn80(r->m_28);
}

void Owner::f08970f28()
{
    CHBTrace trace(&trace08970f28);
    Rec *r = rec08970f28(this);
    if (r)
        holderA(m_8)->fn40(r->m_28);
}

void Owner::f08970ff4()
{
    CHBTrace trace(&trace08970ff4);
    Rec *r = rec08970ff4(this);
    if (r)
        holderA(m_8)->fn80(r->m_28);
}

void Owner::f08970e04()
{
    CHBTrace trace(&trace08970e04);
    Rec *r = rec08970e04(this);
    if (r)
        holderB(m_8)->call(*(const Slot *)((char *)r + 32), *(const Slot *)((char *)r + 36));
}

void Owner::f08970e68()
{
    CHBTrace trace(&trace08970e68);
    Rec *r = rec08970e68(this);
    if (r)
        holderB(m_8)->call(*(const Slot *)((char *)r + 44), *(const Slot *)((char *)r + 28));
}

void Owner::f08971050()
{
    CHBTrace trace(&trace08971050);
    Rec *r = rec08971050(this);
    if (r)
        holderB(m_8)->call(*(const Slot *)((char *)r + 44), *(const Slot *)((char *)r + 28));
}
