/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CCarServicePresCtrlD1Ev=0x08874014 _ZN19CCarServicePresCtrlD0Ev=0x08873d70 _ZTV19CCarServicePresCtrl=0x0967c628 _ZdlPv=0x0807e414 _ZN12CCarPresCtrlD2Ev=0x080753b4 _ZN15CCarServiceBaseD2Ev=0x09160af0 _ZN14CCarServiceTwoD2Ev=0x0871d830 _ZN16CCarServiceThreeD2Ev=0x0871a394 _ZN15CCarServiceFourD2Ev=0x080b43a4 _ZN15CCarServiceFiveD2Ev=0x080857fc _ZN14CCarServiceSixD2Ev=0x08708800 _ZN16CCarServiceSevenD2Ev=0x091b7830 */
#pragma interface

extern const char persistenceName[] __asm__("s_0967cd58");
void removeListener(char *target, void *listener) __asm__("FUN_08c6e32c");
void removeModelListener(int model, void *listener) __asm__("FUN_08c6f068");
char *resolveA(int model) __asm__("FUN_091f79ec");
char *resolveB(int model) __asm__("FUN_091f7a12");
char *resolveC(int model) __asm__("FUN_091f7a26");
char *resolveD(int model) __asm__("FUN_091f7a3a");
char *resolveE(int model) __asm__("FUN_091f7a4e");
char *resolveF(int model) __asm__("FUN_091f7a62");
char *resolveG(int model) __asm__("FUN_091f79fe");
char *resolveH(int model) __asm__("FUN_091f7a76");
char *resolveI(int model) __asm__("FUN_091f399e");
char *resolveJ(int model) __asm__("FUN_091f39b2");
char *resolveK(int model) __asm__("FUN_091f39c6");

class CCarPresCtrl {
public:
    virtual ~CCarPresCtrl();
    char m_pad[16];
};

class CCarServiceBase {
public:
    virtual ~CCarServiceBase();
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    char m_pad[0x18c - 4];
};

class CCarServiceTwoA {
public:
    virtual ~CCarServiceTwoA();
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    char m_pad[12];
};

class CCarServiceTwoB {
public:
    virtual ~CCarServiceTwoB();
    virtual void c0();
    virtual void c1();
    char m_pad[8];
};

class CCarServiceTwo : public CCarServiceTwoA, public CCarServiceTwoB {
public:
    virtual ~CCarServiceTwo();
};

class CCarServiceThree {
public:
    virtual ~CCarServiceThree();
    virtual void d0();
    char m_pad[12];
};

class CCarServiceFour {
public:
    virtual ~CCarServiceFour();
    virtual void e0();
    char m_pad[12];
};

class CCarServiceFive {
public:
    virtual ~CCarServiceFive();
    virtual void f0();
    char m_pad[12];
};

class CCarServiceSix;
class CCarSpeedSource {
public:
    void removeListener(CCarServiceSix *l) __asm__("FUN_08708200");
};
void releaseSpeedSource(CCarSpeedSource *s) __asm__("FUN_08708190");

class CCarServiceSix {
public:
    virtual ~CCarServiceSix();
    virtual void g0();
    char m_pad[12];
};

class CCarServiceSeven {
public:
    virtual ~CCarServiceSeven();
    char m_pad[12];
    int m_modelA;
    int m_modelB;
};

class CCarServiceThree;
class CCarPersistence {
public:
    void removeListener(CCarServiceThree *l) __asm__("FUN_08719618");
};
void releasePresCtrl(const char *name) __asm__("FUN_08719578");

class CCarServicePresCtrl : public CCarPresCtrl, public CCarServiceBase, public CCarServiceTwo, public CCarServiceThree,
                            public CCarServiceFour, public CCarServiceFive, public CCarServiceSix,
                            public CCarServiceSeven {
public:
    virtual ~CCarServicePresCtrl();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    void applyStage(const int &on) __asm__("FUN_08873b10");
    char m_pad2[0x244 - 0x214];
    CCarPersistence *m_persistence;
    CCarSpeedSource *m_speed;
};

CCarServicePresCtrl::~CCarServicePresCtrl()
{
    removeListener(resolveA(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveB(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveC(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveD(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveE(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveF(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveG(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveH(m_modelB), (CCarServiceFour *)this);
    removeListener(resolveI(m_modelA), (CCarServiceFour *)this);
    removeListener(resolveJ(m_modelA), (CCarServiceFour *)this);
    removeListener(resolveK(m_modelA), (CCarServiceFour *)this);
    removeModelListener(m_modelA, (CCarServiceFour *)this);
    removeModelListener(m_modelB, (CCarServiceFour *)this);
    if (m_persistence) {
        CCarServicePresCtrl *self = this;
        m_persistence->removeListener(self);
        releasePresCtrl(persistenceName);
    }
    CCarServiceSix *six = this;
    m_speed->removeListener(six);
    releaseSpeedSource(m_speed);
    applyStage(0);
}
