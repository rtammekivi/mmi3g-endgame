/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV19CExternalDtcDevCtrl=0x0971a26c _ZN23CExternalDtcDevCtrlBaseD2Ev=0x080753b4 _ZN16CExternalDtcStubD2Ev=0x09029ec8 _ZN27CExternalDtcEngineeringStubD2Ev=0x0902ba4c _ZN22CDtcFBlockInfoListenerD2Ev=0x080b43a4 _ZN20CErrorMemoryListenerD2Ev=0x0807105c _ZN12CMostPayloadD1Ev=0x0807d524 _ZN7CHBListIiED1Ev=0x0804d504 _ZN12CDtcRoleListD1Ev=0x0804d4b0 _ZN15CDtcRequestListD1Ev=0x089ba9b8 _ZN19CExternalDtcDevCtrlD1Ev=0x089bcad4 _ZN19CExternalDtcDevCtrlD0Ev=0x089bc8cc _ZdlPv=0x0807e414 */
#pragma interface

class CMostPayload {
public:
    ~CMostPayload();

private:
    int m_0[4];
};

template <class T> class CHBList {
public:
    ~CHBList();

private:
    int m_0[4];
};

class CDtcRoleList {
public:
    ~CDtcRoleList();

private:
    int m_0[4];
};

struct CDtcRequest {
    int m_0[2];
    CMostPayload m_payload;
};

class CDtcRequestList {
public:
    ~CDtcRequestList();
    CDtcRequest *&operator[](int index) __asm__("FUN_089ba9e0");
    void resize(int count, CDtcRequest *const &fill) __asm__("FUN_089bc824");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CDtcFBlockInfoListener;

class CDtcProperty {
public:
    int request() __asm__("FUN_08c5d4d0");
    void removeListener(CDtcFBlockInfoListener *listener) __asm__("FUN_08c6e32c");
};

class CDtcFBlock {
public:
    CDtcProperty *dtcList() __asm__("FUN_08754ecc");
    CDtcProperty *service() __asm__("FUN_08754eb8");
    void removeListener(CDtcFBlockInfoListener *listener) __asm__("FUN_08c6f068");
};

class CExternalDtcDevCtrlBase {
public:
    virtual ~CExternalDtcDevCtrlBase();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();

private:
    int m_4[4];
};

class CExternalDtcStub {
public:
    virtual ~CExternalDtcStub();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    void updateState(const int &state) __asm__("FUN_0902a0b4");

private:
    int m_4[28];
};

class CExternalDtcEngineeringStub {
public:
    virtual ~CExternalDtcEngineeringStub();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();

private:
    int m_4[26];
};

class CDtcFBlockInfoListener {
public:
    virtual ~CDtcFBlockInfoListener();
    virtual void vf2();

private:
    int m_4[3];
};

class CErrorMemoryListener {
public:
    virtual ~CErrorMemoryListener();
};

class CExternalDtcDevCtrl : public CExternalDtcDevCtrlBase,
                            public CExternalDtcStub,
                            public CExternalDtcEngineeringStub,
                            public CDtcFBlockInfoListener,
                            public CErrorMemoryListener {
public:
    virtual ~CExternalDtcDevCtrl();

private:
    CDtcFBlock *m_fblock;
    CHBList<int> m_ids;
    CDtcRoleList m_activeRoles[279];
    CDtcRoleList m_passiveRoles[279];
    CDtcRequestList m_requests;
};

CExternalDtcDevCtrl::~CExternalDtcDevCtrl()
{
    updateState(0);
    for (int i = 0; i < m_requests.count(); i++) {
        CDtcRequest *request = m_requests[i];
        delete request;
    }
    m_requests.resize(0, 0);
    m_fblock->dtcList()->request();
    m_fblock->service()->removeListener(this);
    m_fblock->dtcList()->removeListener(this);
    m_fblock->removeListener(this);
}
