/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CGMediaLauncherDevCtrlD1Ev=0x085dd63c _ZN22CGMediaLauncherDevCtrlD0Ev=0x085dd458 _ZTV22CGMediaLauncherDevCtrl=0x09592590 _ZdlPv=0x0807e414 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CMediaRuleListD1Ev=0x08c779a4 _ZN20CSGMediaLauncherStubD2Ev=0x085f7ea8 _ZN9CHBDevObjD2Ev=0x080753b4 _ZN27CMediaLauncherTimerListenerD2Ev=0x080857fc _ZN23CDeviceInsertedListenerD2Ev=0x085dd3d8 _ZN22CDeviceEjectedListenerD2Ev=0x085dd3f8 _ZN21CMediaLauncherRequestD1Ev=0x085f7288 _ZN19CMediaLauncherReplyD1Ev=0x085f738c _ZN14CUsbDeviceInfoD1Ev=0x085f74e0 _ZN22CUsbDeviceInfoExtendedD1Ev=0x085f75d0 */
#pragma interface

class CHBTimer {
public:
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
};

class CSGMediaLauncherStub {
public:
    virtual ~CSGMediaLauncherStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();

private:
    int m_4[38];
};

class CHBDevObj {
public:
    virtual ~CHBDevObj();

private:
    int m_4[4];
};

class CMediaLauncherTimerListener {
public:
    virtual ~CMediaLauncherTimerListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDeviceInsertedListener {
public:
    virtual ~CDeviceInsertedListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDeviceEjectedListener {
public:
    virtual ~CDeviceEjectedListener();
    virtual void slot2();

private:
    int m_4[2];
};

class CMediaLauncherRequest {
public:
    ~CMediaLauncherRequest();
};

class CMediaLauncherReply {
public:
    ~CMediaLauncherReply();
};

class CUsbDeviceInfo {
public:
    ~CUsbDeviceInfo();
};

class CUsbDeviceInfoExtended {
public:
    ~CUsbDeviceInfoExtended();
};

class CMediaRuleList {
public:
    ~CMediaRuleList();

private:
    int m_0[10];
};

class CGMediaLauncherDevCtrl : public CSGMediaLauncherStub,
                               public CHBDevObj,
                               public CMediaLauncherTimerListener,
                               public CDeviceInsertedListener,
                               public CDeviceEjectedListener {
public:
    virtual ~CGMediaLauncherDevCtrl();

private:
    int m_220;
    int m_file;
    unsigned short m_thread;
    CMediaRuleList m_rules;
    CMediaLauncherRequest *m_request;
    CMediaLauncherReply *m_reply;
    CUsbDeviceInfo *m_deviceInfo;
    CUsbDeviceInfoExtended *m_deviceInfoExtended;
    int m_288;
    CHBTimer *m_timer;
};

void removeEjectedListener(CDeviceEjectedListener *listener) __asm__("FUN_085dccf8");
void removeInsertedListener(CDeviceInsertedListener *listener) __asm__("FUN_085dcd14");
int waitForProcess(unsigned short process) __asm__("FUN_080836a4");
int closeFile(int file) __asm__("FUN_0804d12c");

CGMediaLauncherDevCtrl::~CGMediaLauncherDevCtrl()
{
    removeEjectedListener(this);
    removeInsertedListener(this);
    waitForProcess(m_thread);
    if (m_file) {
        closeFile(m_file);
        m_file = -1;
    }
    if (m_request) {
        delete m_request;
        m_request = 0;
    }
    if (m_reply) {
        delete m_reply;
        m_reply = 0;
    }
    if (m_deviceInfo) {
        delete m_deviceInfo;
        m_deviceInfo = 0;
    }
    if (m_deviceInfoExtended) {
        delete m_deviceInfoExtended;
        m_deviceInfoExtended = 0;
    }
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
        m_timer = 0;
    }
}
