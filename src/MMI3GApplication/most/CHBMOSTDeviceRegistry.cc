/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBMOSTDeviceC1Ettti=0x08063ac0 _ZN13CHBMOSTDeviceD1Ev=0x08063ade _ZN17CHBMOSTDeviceListC1Ev=0x080631c8 _ZN17CHBMOSTDeviceListD1Ev=0x0806318c _ZN14CHBMOSTAddressD1Ev=0x080624a4 _ZN14CHBMOSTAddressC1Ev=0x0806244c _ZN12CHBMOSTNamesC1Ev=0x080642b0 _ZN12CHBMOSTNamesD1Ev=0x0804d4b0 */
#include "CHBLogDevAdmin.h"
#include "CHBString.h"

extern const char deviceRegistryFile[] __asm__("s_093d392c");
extern const char deviceClassName[] __asm__("s_093d3948");
extern const char brokerName[] __asm__("s_093d3958");

struct CHBMOSTRegistration {
    unsigned char m_fblockId;
    const char *m_name;
    unsigned char m_instanceId;
};

extern int deviceRegistrationCount __asm__("d_09a31254");
extern CHBMOSTRegistration *deviceRegistrations __asm__("d_09a31258");
extern int shadowRegistrationCount __asm__("d_09a3125c");
extern CHBMOSTRegistration *shadowRegistrations __asm__("d_09a31260");

struct CHBServiceEntry {
    int m_0;
    unsigned short m_threadId;
};

const CHBServiceEntry &hbFindService(const char *name, const char *className) __asm__("FUN_0806d6c8");
int hbNotifyService(const char *name) __asm__("FUN_08085020");
int hbCurrentComponent() __asm__("FUN_0807543c");
void hbSetCurrentComponent(const int &address) __asm__("FUN_08075598");

class CHBMOSTDeviceList : public CHBMOSTDevices {
public:
    CHBMOSTDeviceList();
    ~CHBMOSTDeviceList();
    int insert(const CHBMOSTDevice &device) __asm__("FUN_080648f0");
};

class CHBMOSTBroker {
public:
    void registerDevices(const CHBMOSTDevices &devices, int replace) __asm__("FUN_0808a17c");
};

CHBMOSTBroker *hbGetBroker(const char *name) __asm__("FUN_08089fc0");
void hbReleaseBroker(const char *name) __asm__("FUN_0808a01c");

class CHBMOSTAddress {
public:
    CHBMOSTAddress();
    ~CHBMOSTAddress();

    int count() const { return m_count; }
    int indexOf(const unsigned short &address) const __asm__("FUN_080642d0");
    void append(const unsigned short &address) __asm__("FUN_08064768");
    void remove(int first, int last) __asm__("FUN_0806451c");

private:
    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

void **hbThreadSlot(int key) __asm__("FUN_08080f34");

class CHBMOSTPending {
public:
    CHBMOSTAddress *get() const { return *(CHBMOSTAddress **)hbThreadSlot(m_key); }
    void set(CHBMOSTAddress *const &value) __asm__("FUN_08063b48");
    int isSet() const { return get() != 0; }

private:
    char m_0[12];
    int m_key;
};

int operator==(CHBMOSTAddress *value, const CHBMOSTPending &slot) __asm__("FUN_08064304");

extern CHBMOSTPending pendingAddresses __asm__("d_09a6af70");

struct CHBMOSTNamedDevice {
    unsigned short m_address;
    CHBString m_name;
};

class CHBMOSTNames {
public:
    CHBMOSTNames();
    ~CHBMOSTNames();

    int count() const { return m_count; }
    CHBString &at(int index) __asm__("FUN_080643b4");
    void append(const CHBString &name) __asm__("FUN_08064d54");

private:
    int m_count;
    int m_0[3];
};

struct CHBMOSTServiceMessage {
    char m_0[20];
    int m_sender;
    char m_24[4];
    int m_receiver;
    char m_32[8];
    int m_link;
};

class CHBMOSTReply {
public:
    static CHBMOSTReply *create(const char *link) __asm__("FUN_08065548");
    void send(const int &sender, const int &receiver) __asm__("FUN_08073964");
};

class CHBMOSTNameMap {
public:
    int count() const { return m_count; }
    CHBMOSTNamedDevice &at(int index) __asm__("FUN_08064508");
    int indexOf(const unsigned short &address) __asm__("FUN_08064ee8");
    void remove(int index) __asm__("FUN_08064e14");
    void clear() __asm__("FUN_0806510c");
    int insert(const unsigned short &address, const CHBString &name) __asm__("FUN_08065324");
    void collect() __asm__("FUN_08065360");
    void announce(const CHBLogDevMessage *message) __asm__("FUN_08065580");

private:
    int m_count;
};

bool hbRegisterDevices() __asm__("FUN_08064964");
void hbNotifyShadows(int fblockId) __asm__("FUN_08064254");
bool hbRemovePending(const unsigned short address) __asm__("FUN_0806457c");

int CHBMOSTAddress::indexOf(const unsigned short &address) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        while (--i != -1 && address != m_data[i])
            ;
    }
    return i;
}

void hbNotifyShadows(int fblockId)
{
    for (int i = shadowRegistrationCount; i-- > 0;) {
        const CHBMOSTRegistration &shadow = shadowRegistrations[i];
        if (shadow.m_fblockId == fblockId)
            hbNotifyService(shadow.m_name);
    }
}

bool hbRemovePending(const unsigned short address)
{
    bool found = false;
    if (pendingAddresses.isSet() != 0) {
        int index = pendingAddresses.get()->indexOf(address);
        if (index != -1) {
            found = true;
            pendingAddresses.get()->remove(index, index);
            if (pendingAddresses.get()->count() == 0) {
                delete pendingAddresses.get();
                pendingAddresses.set(0);
            }
        }
    }
    return found;
}

bool hbRegisterDevices()
{
    int saved = hbCurrentComponent();
    hbSetCurrentComponent(0xffff0000 | hbThreadId());
    CHBMOSTDeviceList devices;
    for (int i = deviceRegistrationCount; i-- > 0;) {
        const CHBMOSTRegistration &registration = deviceRegistrations[i];
        if (registration.m_name == 0) {
            hbAssertFailed(62, deviceRegistryFile);
            continue;
        }
        unsigned short queueId = hbFindService(registration.m_name, deviceClassName).m_threadId;
        if (queueId == MOST_QUEUE_NONE) {
            hbAssertFailed(65, deviceRegistryFile);
            continue;
        }
        devices.insert(CHBMOSTDevice(queueId, registration.m_instanceId | registration.m_fblockId << 8, 0, 1));
    }
    if (devices.count() > 0) {
        CHBMOSTBroker *broker = hbGetBroker(brokerName);
        if (broker == 0) {
            hbAssertFailed(77, deviceRegistryFile);
        } else {
            broker->registerDevices(devices, 0);
            hbReleaseBroker(brokerName);
        }
    }
    hbSetCurrentComponent(saved);
    bool complete = true;
    if (devices.count() != deviceRegistrationCount) {
        hbAssertFailed(86, deviceRegistryFile);
        complete = false;
    }
    return complete;
}

void CHBMOSTNameMap::collect()
{
    int i = deviceRegistrationCount;
    int threadId = hbThreadId();
    clear();
    while (i-- > 0) {
        const CHBMOSTRegistration &registration = deviceRegistrations[i];
        if (registration.m_name != 0
            && threadId == hbFindService(registration.m_name, deviceClassName).m_threadId
            && registration.m_fblockId != 0xff) {
            insert(registration.m_fblockId << 8 | registration.m_instanceId, registration.m_name);
        }
    }
}

void CHBMOSTNameMap::announce(const CHBLogDevMessage *message)
{
    if (count() == 0)
        return;
    CHBMOSTNames names;
    unsigned char instanceId = message->m_message.m_instanceId;
    unsigned char fblockId = message->m_message.m_fblockId;
    unsigned short address = instanceId | fblockId << 8;
    int i;
    if (((address & 0xff) == 0 || (address & 0xff) == 0xff) != 0) {
        if (0 == pendingAddresses)
            pendingAddresses.set(new CHBMOSTAddress);
        i = count();
        unsigned char fblockId = address >> 8;
        while (i-- > 0) {
            if (at(i).m_address >> 8 == fblockId) {
                names.append(at(i).m_name);
                pendingAddresses.get()->append(at(i).m_address);
            }
        }
        for (i = count() - 1; i > 0; i--) {
            if (at(i).m_address >> 8 == fblockId)
                remove(i);
        }
    } else {
        i = indexOf(address);
        if (i != -1) {
            if (0 == pendingAddresses)
                pendingAddresses.set(new CHBMOSTAddress);
            names.append(at(i).m_name);
            pendingAddresses.get()->append(address);
            remove(i);
        }
    }
    if (names.count() > 0) {
        for (int i = names.count(); i-- > 0;)
            hbNotifyService(names.at(i).c_str());
        const CHBMOSTServiceMessage *request = (const CHBMOSTServiceMessage *)message;
        CHBMOSTReply::create((const char *)&request->m_link)->send(request->m_sender, request->m_receiver);
    }
}
