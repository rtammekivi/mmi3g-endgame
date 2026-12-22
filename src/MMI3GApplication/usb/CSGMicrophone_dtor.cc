/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSGMicrophoneBaseD2Ev=0x080753b4 _ZN17CSGMicrophoneStubD2Ev=0x089c7ef4 _ZN24CAudioManagementListenerD2Ev=0x08391aa4 _ZN25CMicrophoneDeviceListenerD2Ev=0x080b43a4 _ZN13CSGMicrophoneD1Ev=0x089c7ac0 _ZN13CSGMicrophoneD0Ev=0x089c7a04 _ZTV13CSGMicrophone=0x0971d44c _ZdlPv=0x0807e414 */
#pragma interface

extern const char audioRoleName[] __asm__("s_0971d5fc");

class CAudioManagementProxy {
public:
    static void releaseProxy(const char *roleName) __asm__("FUN_083907e4");
};

class CSGMicrophoneBase {
public:
    virtual ~CSGMicrophoneBase();
    virtual void vf2();
    virtual void vf3();

private:
    int m_4[4];
};

class CSGMicrophoneStub {
public:
    virtual ~CSGMicrophoneStub();
    virtual void vf2();
    virtual void vf3();
    virtual void responseSwitchPreprocMode(const int &mode);
    virtual void vf5();

private:
    int m_4[26];
};

class CAudioManagementListener {
public:
    virtual ~CAudioManagementListener();
    virtual void vf2();

private:
    int m_4[3];
};

class CMicrophoneDeviceListener {
public:
    virtual ~CMicrophoneDeviceListener();

private:
    int m_4[3];
};

class CMicrophoneDevice {
public:
    void removeListener(CMicrophoneDeviceListener *listener) __asm__("FUN_08c6f068");
};

class CSGMicrophone : public CSGMicrophoneBase,
                      public CSGMicrophoneStub,
                      public CAudioManagementListener,
                      public CMicrophoneDeviceListener {
public:
    virtual ~CSGMicrophone();

private:
    int m_160;
    CMicrophoneDevice *m_device;
};

CSGMicrophone::~CSGMicrophone()
{
    CAudioManagementProxy::releaseProxy(audioRoleName);
    m_device->removeListener(this);
}
