/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBRequestProxy.h"
#include "CHBString.h"

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

struct CSGObjectAccessDeviceRequestData {
    char m_0[8];
    int m_entry;
    char m_12[4];
    CHBString m_text;
    char m_20[12];
    int m_field;
    char m_36[4];
    int m_storage;
    int m_mode;
    int m_storageMode;
    CHBPairList m_storages;
    int m_count;
    char m_72[4];
    CHBPairList m_entries;
};

struct CSGObjectAccessDeviceRequestMessage : public CHBRequestMessage {
    CSGObjectAccessDeviceRequestData &data() { return m_data; }

    CSGObjectAccessDeviceRequestData m_data;
};

class CSGObjectAccessDeviceProxyRequests : public CHBRequestProxy {
public:
    int request23(const void *owner, const int &entry, const int &field, const CHBString &text, const int &mode)
        __asm__("FUN_084c8afc");
    int request2b(const void *owner, const int &storage, const int &count, const CHBPairList &entries)
        __asm__("FUN_084c9060");
    int request33(const void *owner, const int &mode, const int &storageMode, const CHBPairList &storages)
        __asm__("FUN_084c90d8");

private:
    CSGObjectAccessDeviceRequestMessage *createMessage(int kind) __asm__("FUN_084c8880");
};

int CSGObjectAccessDeviceProxyRequests::request23(const void *owner, const int &entry, const int &field,
                                                  const CHBString &text, const int &mode)
{
    attach(0x80000023, ++m_sequence, owner);
    CSGObjectAccessDeviceRequestMessage *message = createMessage(35);
    message->data().m_entry = entry;
    message->data().m_field = field;
    message->data().m_text = text;
    message->data().m_mode = mode;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

int CSGObjectAccessDeviceProxyRequests::request2b(const void *owner, const int &storage, const int &count,
                                                  const CHBPairList &entries)
{
    attach(0x8000002b, ++m_sequence, owner);
    CSGObjectAccessDeviceRequestMessage *message = createMessage(43);
    message->data().m_storage = storage;
    message->data().m_count = count;
    message->data().m_entries = entries;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}

int CSGObjectAccessDeviceProxyRequests::request33(const void *owner, const int &mode, const int &storageMode,
                                                  const CHBPairList &storages)
{
    attach(0x80000033, ++m_sequence, owner);
    CSGObjectAccessDeviceRequestMessage *message = createMessage(51);
    message->data().m_mode = mode;
    message->data().m_storageMode = storageMode;
    message->data().m_storages = storages;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}
