/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV14CHBDeviceAdmin=0x093d3a30 _ZN14CHBDeviceAdminD1Ev=0x08068b20 _ZN14CHBDeviceAdminD0Ev=0x08068a84 _ZN16CHBMOSTComponentD2Ev=0x08088cf4 _ZN13CHBDeviceListD1Ev=0x08068764 _ZN16CHBDeviceNameMapD1Ev=0x08068854 _ZdlPv=0x0807e414 */
#include "CHBLogDevAdmin.h"

#pragma interface

extern const char deviceAdminFile[] __asm__("s_093d3a44");
extern const char mostSubSystem[] __asm__("s_093d3a58");

void hbReleaseSubSystem(const char *name) __asm__("FUN_080885a0");

class CHBDevice {
public:
    virtual ~CHBDevice();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf32();
    virtual void vf36();
    virtual void vf40();
    virtual void vf44();
    virtual void connect();
    virtual void disconnect();
    virtual void setInstance(int instanceId);
    void shutdown() __asm__("FUN_0808f044");
};

struct CHBDeviceEntry {
    unsigned short address() const { return m_address; }

    unsigned short m_address;
    CHBDevice *m_device;
};

class CHBDeviceList {
public:
    ~CHBDeviceList();

    int count() const { return m_count; }
    CHBDeviceEntry &at(int index) __asm__("FUN_08068438");
    const CHBDeviceEntry &constAt(int index) const __asm__("FUN_080684b4");
    int indexOf(const unsigned short &address) const __asm__("FUN_08068c70");
    void remove(int index) __asm__("FUN_08068a6c");
    int insert(const unsigned short &address, CHBDevice *const &device) __asm__("FUN_0806920c");

private:
    int m_count;
    int m_0[6];
};

class CHBDeviceNameMap {
public:
    ~CHBDeviceNameMap();

private:
    int m_0[7];
};

struct CHBComponentFlag {
    int isSet() const { return m_value; }

    int m_value;
};

struct CHBComponentState {
    int m_0[26];
    CHBComponentFlag m_busy;
};

struct CHBComponentEvent {
    int m_0[5];
    CHBComponentState *m_state;
    int m_id;
    int m_type;
};

class CHBMOSTComponent {
public:
    virtual ~CHBMOSTComponent();

private:
    int m_4[4];
};

class CHBDeviceAdmin : public CHBMOSTComponent {
public:
    virtual ~CHBDeviceAdmin();
    virtual void handleEvent(CHBComponentEvent *event) __asm__("FUN_0806844c");
    void disconnect(const CHBMOSTDevices &devices) __asm__("FUN_080684c8");
    void connect(const CHBMOSTDevices &devices) __asm__("FUN_080685bc");
    bool setInstance(const unsigned short address, int instanceId) __asm__("FUN_08069248");

private:
    CHBDeviceList m_devices;
    CHBDeviceNameMap m_names;
};

enum { COMPONENT_EVENT = 0xc0000001, EVENT_SHUTDOWN = 0x202 };

void CHBDeviceAdmin::handleEvent(CHBComponentEvent *event)
{
    if (event->m_type == COMPONENT_EVENT && event->m_id == EVENT_SHUTDOWN && event->m_state != 0
        && event->m_state->m_busy.isSet() == 0) {
        for (int i = m_devices.count(); i-- > 0;)
            m_devices.at(i).m_device->shutdown();
    }
}

void CHBDeviceAdmin::disconnect(const CHBMOSTDevices &devices)
{
    int i = 0;
    int j = 0;
    while (devices.count() > i && m_devices.count() > j) {
        if (devices.at(i).address() == m_devices.constAt(j).address() && hbThreadId() == devices.at(i).queueId()) {
            if (m_devices.constAt(j).m_device == 0)
                hbAssertFailed(170, deviceAdminFile);
            else
                m_devices.constAt(j++).m_device->disconnect();
        } else if (devices.at(i).address() > m_devices.constAt(j).address()) {
            j++;
        } else {
            i++;
        }
    }
}

void CHBDeviceAdmin::connect(const CHBMOSTDevices &devices)
{
    int i = 0;
    int j = 0;
    while (devices.count() > i && m_devices.count() > j) {
        if (devices.at(i).address() == m_devices.constAt(j).address() && hbThreadId() == devices.at(i).queueId()) {
            if (m_devices.constAt(j).m_device == 0)
                hbAssertFailed(144, deviceAdminFile);
            else
                m_devices.constAt(j++).m_device->connect();
        } else if (devices.at(i).address() > m_devices.constAt(j).address()) {
            j++;
        } else {
            i++;
        }
    }
}

CHBDeviceAdmin::~CHBDeviceAdmin()
{
    for (int i = m_devices.count(); i-- > 0;) {
        delete m_devices.at(i).m_device;
        m_devices.remove(i);
    }
    hbReleaseSubSystem(mostSubSystem);
}

bool CHBDeviceAdmin::setInstance(const unsigned short address, int instanceId)
{
    bool changed = false;
    unsigned short key = address;
    unsigned short newKey;
    CHBDevice *device = 0;
    int index = m_devices.indexOf(key);
    if (index != -1) {
        device = m_devices.at(index).m_device;
        if (device == 0) {
            hbAssertFailed(122, deviceAdminFile);
        } else {
            device->setInstance(instanceId);
            m_devices.remove(index);
            unsigned value = (key & 0xff00U) | instanceId;
            newKey = value;
            m_devices.insert(newKey, device);
            changed = true;
        }
    }
    return changed;
}
