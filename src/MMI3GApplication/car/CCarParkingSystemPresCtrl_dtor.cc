/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN25CCarParkingSystemPresCtrlD1Ev=0x0886b254 _ZN25CCarParkingSystemPresCtrlD0Ev=0x0886b2e8 _ZTV25CCarParkingSystemPresCtrl=0x09677b00 _ZN16CCarPresCtrlBaseD2Ev=0x080753b4 _ZN16CCarPresListenerD2Ev=0x0915cd2c _ZdlPv=0x0807e414 */
struct CCarPresCtrlBase {
    virtual ~CCarPresCtrlBase();
    char pad[16];
};
struct CCarPresListener {
    virtual ~CCarPresListener();
};
struct CCarPresItem {
    virtual ~CCarPresItem();
};
struct CCarParkingSystemPresCtrl : CCarPresCtrlBase, CCarPresListener {
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    ~CCarParkingSystemPresCtrl();
    char pad2[0x138 - 24];
    CCarPresItem *a;
    CCarPresItem *b;
    CCarPresItem *c;
};
CCarParkingSystemPresCtrl::~CCarParkingSystemPresCtrl()
{
    delete a;
    a = 0;
    delete b;
    b = 0;
    delete c;
    c = 0;
}
