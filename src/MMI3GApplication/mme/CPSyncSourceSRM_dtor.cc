/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CPSyncSourceBaseD2Ev=0x09034c2c _ZN15CPSyncSourceSRMD1Ev=0x0874b360 _ZTV15CPSyncSourceSRM=0x095e0360 */
#pragma interface

class CPSyncSourceBase {
public:
    virtual ~CPSyncSourceBase();

private:
    char m_state[56];
};

class ISyncAllocation {
public:
    virtual void notify0();
    virtual void notify1();
    virtual void notify2();
    virtual void notify3();
    virtual void notify4();
    virtual void notify5();
};

class ISyncChannel {
public:
    virtual void notify0();
};

class CPSyncSourceSRM : public CPSyncSourceBase, public ISyncAllocation, public ISyncChannel {
public:
    virtual ~CPSyncSourceSRM();
    virtual void handle0();
    virtual void handle1();
    virtual void handle2();
    virtual void handle3();
    virtual void handle4();
    virtual void handle5();
    virtual void handle6();
    virtual void handle7();
    virtual void handle8();
    virtual void handle9();
    virtual void handle10();
    virtual void handle11();
    virtual void handle12();
    virtual void handle13();
    virtual void handle14();
    virtual void handle15();
    virtual void handle16();
    virtual void handle17();
    virtual void handle18();
    virtual void handle19();
    virtual void handle20();
    virtual void handle21();
};

CPSyncSourceSRM::~CPSyncSourceSRM()
{
}
