#ifndef CSGMICROPHONESOURCE_H
#define CSGMICROPHONESOURCE_H

#pragma interface

extern const char audioRoleName[] __asm__("s_0971d5fc");

class CAudioManagementProxy {
public:
    static void releaseProxy(const char *roleName) __asm__("FUN_083907e4");
    void registerSource(const int &id, unsigned char fblock, unsigned char instance, unsigned number) __asm__("FUN_08390948");
    void registerSink(const int &id, unsigned char fblock, unsigned char instance, unsigned number) __asm__("FUN_083909fc");
    const int &getAvailable() const { return m_available; }
    int getAvailableValidity() const { return m_availableValidity; }

private:
    char m_0[100];
    int m_available;
    char m_104[0xec - 104];
    int m_availableValidity;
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
    int isConnected() const { return m_instance != 0x7fff; }
    unsigned char getFBlockId() const { return m_fblockId; }
    unsigned char getInstanceId() const { return m_instanceId; }

private:
    char m_0[4];
    unsigned char m_fblockId;
    char m_5;
    unsigned short m_instance;
    char m_8[64 - 8];
    unsigned char m_instanceId;
};

class CSGMicrophone : public CSGMicrophoneBase,
                      public CSGMicrophoneStub,
                      public CAudioManagementListener,
                      public CMicrophoneDeviceListener {
public:
    virtual ~CSGMicrophone();
    void registerAudio() __asm__("FUN_089c7694");

private:
    CAudioManagementProxy *m_audioManagement;
    CMicrophoneDevice *m_device;
};

#endif
