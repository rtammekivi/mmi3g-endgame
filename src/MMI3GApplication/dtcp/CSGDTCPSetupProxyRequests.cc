/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBRequestProxy.h"

class CDTCPSetupKey {
public:
    int assign(const CDTCPSetupKey &other) __asm__("FUN_0848c366");

private:
    int m_0[4];
};

struct CSGDTCPSetupRequestData {
    char m_0[72];
    CDTCPSetupKey m_key;
};

struct CSGDTCPSetupRequestMessage : public CHBRequestMessage {
    CSGDTCPSetupRequestData &data() { return m_data; }

    CSGDTCPSetupRequestData m_data;
};

class CSGDTCPSetupProxyRequests : public CHBRequestProxy {
public:
    int request05(const void *owner, const CDTCPSetupKey &key) __asm__("FUN_0848cb1c");

private:
    CSGDTCPSetupRequestMessage *createMessage(int kind) __asm__("FUN_0848c99c");
};

int CSGDTCPSetupProxyRequests::request05(const void *owner, const CDTCPSetupKey &key)
{
    attach(0x80000005, ++m_sequence, owner);
    CSGDTCPSetupRequestMessage *message = createMessage(3);
    message->data().m_key.assign(key);
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}
