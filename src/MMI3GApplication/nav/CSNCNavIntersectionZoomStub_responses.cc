/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN27SNavIntersectionZoomMessagenwEj=0x0807e738 _ZN27SNavIntersectionZoomMessageC1ERKijj=0x081dc91c */
#include "CHBString.h"
#include "CSNCNavStubMessage.h"

struct CProxyHandle {
    int m_0[3];
};

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CSNCNavIntersectionZoomData {
public:
    char m_0[44];
    CProxyHandle m_44;
    unsigned short m_56;
    int m_60;
    int m_64;
    int m_68;
    CHBByteBuffer m_72;
};

struct SNavIntersectionZoomMessage {
    enum { MAXIMUM = 512 };

    SNavIntersectionZoomMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavIntersectionZoomData m_data;
};

class CSNCNavIntersectionZoomStub : public CSNCNavStubBase {
public:
    void respondPicture(const CProxyHandle &client, const unsigned short &view, const CHBByteBuffer &buffer) __asm__("FUN_08e569cc");
    void respondDescription(const CProxyHandle &client, const unsigned short &view, const CHBByteBuffer &buffer) __asm__("FUN_08e56a8c");
    void respondView(const CProxyHandle &client, const unsigned short &view, const int &width, const int &height, const int &result) __asm__("FUN_08e56b4c");
};

void CSNCNavIntersectionZoomStub::respondPicture(const CProxyHandle &client, const unsigned short &view, const CHBByteBuffer &buffer)
{
    int target = findClient(0x80000002);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavIntersectionZoomMessage *message = new SNavIntersectionZoomMessage(address, SNavIntersectionZoomMessage::MAXIMUM, 0x80000002);
        CSNCNavIntersectionZoomData &data = message->m_data;
        data.m_44 = client;
        data.m_56 = view;
        data.m_72 = buffer;
        respond(target, message);
    }
}

void CSNCNavIntersectionZoomStub::respondDescription(const CProxyHandle &client, const unsigned short &view, const CHBByteBuffer &buffer)
{
    int target = findClient(0x80000001);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavIntersectionZoomMessage *message = new SNavIntersectionZoomMessage(address, SNavIntersectionZoomMessage::MAXIMUM, 0x80000001);
        CSNCNavIntersectionZoomData &data = message->m_data;
        data.m_44 = client;
        data.m_56 = view;
        data.m_72 = buffer;
        respond(target, message);
    }
}

void CSNCNavIntersectionZoomStub::respondView(const CProxyHandle &client, const unsigned short &view, const int &width, const int &height, const int &result)
{
    int target = findClient(0x80000000);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavIntersectionZoomMessage *message = new SNavIntersectionZoomMessage(address, SNavIntersectionZoomMessage::MAXIMUM, 0x80000000);
        CSNCNavIntersectionZoomData &data = message->m_data;
        data.m_44 = client;
        data.m_56 = view;
        data.m_60 = width;
        data.m_64 = height;
        data.m_68 = result;
        respond(target, message);
    }
}
