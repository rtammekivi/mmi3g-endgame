/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV16CMostMainManager=0x093d2b68 _ZN16CMostManagerBaseD2Ev=0x0805f9b4 _ZN16CMostMainManagerD1Ev=0x0805f8cc _ZN16CMostMainManagerD0Ev=0x0805f908 _ZdlPv=0x0807e414 */
#pragma interface

class CMostManagerPart {
public:
    CMostManagerPart();
    virtual ~CMostManagerPart();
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
    virtual void p30();
    virtual void p31();

    int m_4[120];
};

class CMostListener {
public:
    CMostListener();
    virtual ~CMostListener();
    int m_4[5];
};

class CMostManagerBase : public CMostManagerPart, public CMostListener {
public:
    CMostManagerBase();
    virtual ~CMostManagerBase();
};

class CMostMainManager : public CMostManagerBase {
public:
    CMostMainManager();
    virtual ~CMostMainManager();
};

CMostMainManager::~CMostMainManager()
{
}
