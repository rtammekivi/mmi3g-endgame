/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN17CMostRegistryLockD1Ev=0x08075598 _Znwj=0x0807e738 _ZN20CNetworkMasterDeviceC1EhiiPvS0_=0x09210fbc _ZN14CMostSubsystemC2EhiiPvi=0x08de690c _ZTV20CNetworkMasterDevice=0x099e26a0 _ZN17CMMIStatePropertyC1Ev=0x0921078c _ZN20CSystemStatePropertyC1Ev=0x0921091c _ZN22CShutDownStatePropertyC1Ev=0x09210aac _ZN18CDiagnosisPropertyC1Ev=0x09210c3c */
#include "CMostFblockRegistry.h"

class CMostSubsystem {
public:
    CMostSubsystem(unsigned char instance, int fblock, int client, void *control, int active);
    virtual ~CMostSubsystem();
    void registerFunction(void *function) __asm__("FUN_08091478");
    int setActive(int active) __asm__("FUN_0808fa64");

protected:
    unsigned char m_instance;
    char m_5[163];
    int m_notificationMode;
    unsigned char m_retries[3];
    unsigned char m_timeouts[3];
    char m_178[1530];
};

class CMMIStateProperty {
public:
    CMMIStateProperty();
    char m_0[276];
};

class CSystemStateProperty {
public:
    CSystemStateProperty();
    char m_0[276];
};

class CShutDownStateProperty {
public:
    CShutDownStateProperty();
    char m_0[276];
};

class CDiagnosisProperty {
public:
    CDiagnosisProperty();
    char m_0[404];
};

class CNetworkMasterDevice : public CMostSubsystem {
public:
    CNetworkMasterDevice(unsigned char instance, int fblock, int client, void *control, void *previous);
    virtual ~CNetworkMasterDevice();
    void init(unsigned char instance, void *previous) __asm__("FUN_09210f30");

private:
    CMMIStateProperty m_mmiState;
    CSystemStateProperty m_systemState;
    CShutDownStateProperty m_shutDownState;
    CDiagnosisProperty m_diagnosis;
};

CMostFblock *createNetworkMaster(int fblock, int client, int options) __asm__("FUN_09210674");
extern const char sCGMostSubsystemConfigCpp[] __asm__("s_099e24a4");

CMostFblock *createNetworkMaster(int fblock, int client, int options)
{
    if (options)
        hbAssertFailed(763, sCGMostSubsystemConfigCpp);
    unsigned char instance = configuredFblockId(mostConfiguration(), 2);
    int address = instance << 8 | fblock;
    CMostFblockRegistry *registry = fblockRegistry();
    CMostFblock *existing = registry->find(address);
    CMostFblock *device = existing;
    if (!existing) {
        CMostRegistryLock lock;
        void *control = mostControlClient();
        device = (CMostFblock *)new CNetworkMasterDevice(instance, fblock, client, control, existing);
        registry->add(address, device);
    } else {
        device->addDevice((void *)client);
    }
    return device;
}

CNetworkMasterDevice::CNetworkMasterDevice(unsigned char instance, int fblock, int client, void *control,
                                           void *previous)
    : CMostSubsystem(instance, fblock, client, control, 1)
{
    init(instance, previous);
}

void CNetworkMasterDevice::init(unsigned char instance, void *previous)
{
    m_instance = instance;
    if (previous == 0)
        setActive(1);
    registerFunction(&m_mmiState);
    registerFunction(&m_systemState);
    registerFunction(&m_shutDownState);
    registerFunction(&m_diagnosis);
    m_timeouts[0] = 2;
    m_notificationMode = 1;
    m_timeouts[1] = 4;
    int none = 0;
    m_timeouts[2] = none;
    m_retries[0] = 2;
    m_retries[1] = 4;
    m_retries[2] = none;
}
