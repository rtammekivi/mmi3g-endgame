/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavStubMessage.h"

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CZoomPosition {
public:
    CZoomPosition &operator=(const CZoomPosition &other) __asm__("FUN_081db978");

private:
    int m_0[5];
};

class CSNCNavIntersectionZoomData {
public:
    CHBByteBuffer m_0;
    CZoomPosition m_24;
};

class CSNCNavIntersectionZoomAttributes : public CSNCNavIntersectionZoomData {
public:
    void setValue0(const CHBByteBuffer &value) { m_0 = value; }
    void setValue24(const CZoomPosition &value) { m_24 = value; }
};

struct SNCNavIntersectionZoomAttributeMessage {
    char m_header[56];
    CSNCNavIntersectionZoomAttributes m_data;
};

class CSNCNavIntersectionZoomStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e56c20");

private:
    enum { VALID = 2 };

    SNCNavIntersectionZoomAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e5698c");

    char m_32[76];
    CHBByteBuffer m_108;
    CZoomPosition m_132;
    int m_states[2];
};

void CSNCNavIntersectionZoomStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavIntersectionZoomAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavIntersectionZoomAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue24(m_132);
            sendAttribute(target, message);
        }
        break;
    }
}
