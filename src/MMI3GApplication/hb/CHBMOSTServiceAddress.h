#ifndef CHBMOSTSERVICEADDRESS_H
#define CHBMOSTSERVICEADDRESS_H

#pragma interface

struct CHBMOSTServiceAddress {
    CHBMOSTServiceAddress();
    CHBMOSTServiceAddress(int contextId, int fblockKey, int deviceId, int state);
    ~CHBMOSTServiceAddress();
    CHBMOSTServiceAddress &operator=(const CHBMOSTServiceAddress &other) __asm__("FUN_08063b16");

    unsigned char instance() const { return m_fblockKey; }
    unsigned char fblock() const { return m_fblockKey >> 8; }
    unsigned short contextId() const { return m_contextId; }
    unsigned short fblockKey() const { return m_fblockKey; }
    unsigned short deviceId() const { return m_deviceId; }
    void setContextId(unsigned short contextId) { m_contextId = contextId; }
    void setFBlockKey(unsigned short fblockKey) { m_fblockKey = fblockKey; }
    void setInstance(unsigned short instance) { m_fblockKey = (instance & 0xff) | (fblock() << 8); }
    void setDeviceId(unsigned short deviceId) { m_deviceId = deviceId; }

    unsigned short m_contextId;
    unsigned short m_fblockKey;
    unsigned short m_deviceId;
    int m_state;
};

struct CHBMOSTServiceAddressOrder {
};

class CHBMOSTServiceAddressList {
public:
    CHBMOSTServiceAddressList();
    ~CHBMOSTServiceAddressList();

    int count() const { return m_count; }
    CHBMOSTServiceAddress &at(int index) __asm__("FUN_08085cd4");
    const CHBMOSTServiceAddress &at(int index) const __asm__("FUN_08063eb0");
    int find(const CHBMOSTServiceAddress &address) const __asm__("FUN_08066430");
    CHBMOSTServiceAddressList &operator=(const CHBMOSTServiceAddressList &other) __asm__("FUN_08063528");
    int insert(const CHBMOSTServiceAddress &address) __asm__("FUN_080648f0");
    void remove(const CHBMOSTServiceAddress &address) __asm__("FUN_08086d88");
    void clear() __asm__("FUN_0808690c");

private:
    int m_count;
    int m_capacity;
    CHBMOSTServiceAddress *m_data;
    CHBMOSTServiceAddress m_default;
    int m_allowDuplicates;
    CHBMOSTServiceAddressOrder m_order;
};

class CHBMOSTServiceAddressCopy : public CHBMOSTServiceAddressList {
public:
    CHBMOSTServiceAddressCopy(const CHBMOSTServiceAddressList &other);
    ~CHBMOSTServiceAddressCopy();
};

#endif
