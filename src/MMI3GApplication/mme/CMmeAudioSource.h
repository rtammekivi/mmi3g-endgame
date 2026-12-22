#ifndef CMMEAUDIOSOURCE_H
#define CMMEAUDIOSOURCE_H

#pragma interface

class CGMmeDevCtrl;

struct CLogicalDeviceEvent {
    int m_0[5];
    int m_type;
};

class CHBMediaBrokerClient {
public:
    CHBMediaBrokerClient();
    virtual ~CHBMediaBrokerClient();
    virtual void onDeviceEvent(const CLogicalDeviceEvent &event);
    virtual void onDeviceError();

private:
    int m_4[3];
};

class CAudioManagementClient {
public:
    CAudioManagementClient();
    virtual ~CAudioManagementClient();

private:
    int m_4[3];
};

struct CLogicalDevice {
    int isConnected() const { return m_id != 0x7fff; }
    int m_0;
    short m_4;
    short m_id;
};

struct CAudioRegistry {
    void registerSource(const int &source, unsigned char fblockId, unsigned char instanceId, unsigned char sourceId)
        __asm__("FUN_08390948");
    int isValid() const { return m_status == 2; }
    const int &isAvailable() const { return m_isAvailable; }
    char m_0[100];
    int m_isAvailable;
    char m_104[132];
    int m_status;
};

class CMmeAudioSource : public CHBMediaBrokerClient, public CAudioManagementClient {
public:
    CMmeAudioSource(CGMmeDevCtrl *devCtrl);
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    virtual ~CMmeAudioSource();
    virtual void onDeviceEvent(const CLogicalDeviceEvent &event) __asm__("FUN_083e1f68");
    void initialize() __asm__("FUN_083e1d28");
    void deinitialize() __asm__("FUN_083e1d6c");
    int onAvailable() __asm__("FUN_083e1f08");

private:
    void registerSources() __asm__("FUN_083e1da0");

    CGMmeDevCtrl *m_devCtrl;
    CLogicalDevice *m_device;
    CAudioRegistry *m_registry;
    int m_isAvailable;
};

struct CHddProxy {
    const int &hddState(int &status) const
    {
        status = m_status;
        return m_state;
    }
    char m_0[104];
    int m_state;
    char m_108[336];
    int m_status;
};

struct CHddEvent {
    char m_0[28];
    unsigned m_attribute;
};

class CMmeHddClient {
public:
    CMmeHddClient(CGMmeDevCtrl *devCtrl);
    void initialize() __asm__("FUN_083e1c34");
    void deinitialize() __asm__("FUN_083e1c60");
    int state() const { return m_state; }
    virtual ~CMmeHddClient();
    virtual void onAttribute(const CHddEvent &event) __asm__("FUN_083e1bbc");

private:
    int m_4[3];
    CGMmeDevCtrl *m_devCtrl;
    CHddProxy *m_proxy;
    int m_state;
};

#endif
