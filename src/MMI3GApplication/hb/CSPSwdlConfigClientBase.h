#pragma interface

#include "CHBClientBase.h"
#include "CHBString.h"

class CHBClient_08608d14;

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CSwdlConfigStringList {
public:
    CSwdlConfigStringList &operator=(const CSwdlConfigStringList &list) __asm__("FUN_080b1208");

private:
    int m_count;
    int m_capacity;
    void *m_data;
    CHBString m_default;
};

class CSwdlConfigFlagList {
public:
    CSwdlConfigFlagList &operator=(const CSwdlConfigFlagList &list) __asm__("FUN_080d6bd4");

private:
    int m_count;
    int m_capacity;
    void *m_data;
    int m_default;
};

class CSwdlConfigEntry {
public:
    CSwdlConfigEntry &operator=(const CSwdlConfigEntry &entry) __asm__("FUN_08607d54");

private:
    CHBString m_name;
    CSwdlConfigStringList m_keys;
    CSwdlConfigStringList m_values;
};

class CSwdlConfigData {
public:
    const CSwdlConfigStringList &devices() const { return m_devices; }
    const CSwdlConfigFlagList &available() const { return m_available; }
    const CSwdlConfigFlagList &selected() const { return m_selected; }
    const CSwdlConfigFlagList &enabled() const { return m_enabled; }

    CSwdlConfigEntry m_current;
    CHBString m_name;
    CSwdlConfigEntry m_requested;

private:
    CSwdlConfigStringList m_devices;
    CSwdlConfigFlagList m_available;
    CSwdlConfigFlagList m_selected;
    CSwdlConfigFlagList m_enabled;
};

class CSwdlConfigNotification {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");

    int m_0[8];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    int m_2c[3];
    CSwdlConfigData m_data;
};

class CSPSwdlConfigClientBaseBroker {
public:
    void handleMessage(const CSwdlConfigNotification &message) __asm__("FUN_086087f0");
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned key, unsigned id, unsigned type, int sequence) __asm__("FUN_08093a20");
    static CSPSwdlConfigClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_086082c8");
    void detach(CHBClient_08608d14 *client) __asm__("FUN_08608368");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_086082f8");
    void request(int id, CHBClient_08608d14 *client) __asm__("FUN_08608340");
    void cancel(int id, CHBClient_08608d14 *client) __asm__("FUN_08608354");

    int m_0[9];
    CInterfaceVersion m_version;
    int m_2c[14];
    CSwdlConfigEntry m_current;
    CHBString m_name;
    CSwdlConfigEntry m_requested;
    int m_currentState;
    int m_nameState;
    int m_requestedState;
    int m_devicesState;
    int m_availableState;
    int m_selectedState;
    int m_enabledState;
    CSwdlConfigStringList m_devices;
    CSwdlConfigFlagList m_available;
    CSwdlConfigFlagList m_selected;
    CSwdlConfigFlagList m_enabled;
};

class CHBClient_08608d14 {
public:
    CHBClient_08608d14();
    virtual ~CHBClient_08608d14();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPSwdlConfigClientBase : public CHBClient_08608d14, public CHBListener_093d4d2c {
public:
    CSPSwdlConfigClientBase(void *context);
    virtual ~CSPSwdlConfigClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0860810c");
    virtual void vf3(const CSwdlConfigEntry &entry, const int &state) __asm__("FUN_0860800c");
    virtual void vf4(const CHBString &name, const int &state) __asm__("FUN_08608020");
    virtual void vf5(const CSwdlConfigEntry &entry, const int &state) __asm__("FUN_08608034");
    virtual void vf6(int type) __asm__("FUN_08608048");
    virtual void vf7(int type) __asm__("FUN_0860805c");
    virtual void vf8(const CSwdlConfigStringList &devices, const CSwdlConfigFlagList &available, const CSwdlConfigFlagList &selected,
                    const CSwdlConfigFlagList &enabled) __asm__("FUN_08608070");
    virtual void vf9(int type) __asm__("FUN_08608084");
    virtual void vf10(int type) __asm__("FUN_08608098");
    virtual void vf11(int type) __asm__("FUN_086080ac");
    virtual void vf12(unsigned id) __asm__("FUN_086080c0");
    virtual void notify1() __asm__("FUN_086080e0");
    virtual void notify2() __asm__("FUN_086080fc");

    void request(int id, bool start) __asm__("FUN_08607fc4");

private:
    CSPSwdlConfigClientBaseBroker *m_broker;
    int m_sequence;
};
