/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV16CMostPropertyCtl=0x093dab18 _ZN16CMostFunctionCtlD2Ev=0x080aebd8 _ZN16CMostPropertyCtlD1Ev=0x080ab7a4 _ZN16CMostPropertyCtlD0Ev=0x080ab7e0 _ZdlPv=0x0807e414 */
#pragma interface

class CMostFunction {
public:
    CMostFunction();
    virtual ~CMostFunction();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();

    int m_4[34];
};

class CMostListener {
public:
    CMostListener();
    virtual ~CMostListener();
    int m_4[5];
};

class CMostFunctionCtl : public CMostFunction, public CMostListener {
public:
    CMostFunctionCtl();
    virtual ~CMostFunctionCtl();
};

class CMostPropertyCtl : public CMostFunctionCtl {
public:
    CMostPropertyCtl();
    virtual ~CMostPropertyCtl();
};

CMostPropertyCtl::~CMostPropertyCtl()
{
}
