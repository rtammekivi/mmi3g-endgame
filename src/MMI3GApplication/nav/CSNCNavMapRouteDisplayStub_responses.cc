/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN26SNavMapRouteDisplayMessagenwEj=0x0807e738 _ZN26SNavMapRouteDisplayMessageC1ERKijj=0x081db214 */
#include "CSNCNavStubMessage.h"

struct CProxyHandle {
    int m_0[3];
};

class CSNCNavMapRouteDisplayData {
public:
    char m_0[36];
    CProxyHandle m_36;
    char m_48[36];
    int m_84;
    int m_88;
    int m_92;
};

struct SNavMapRouteDisplayMessage {
    enum { MAXIMUM = 512 };

    SNavMapRouteDisplayMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavMapRouteDisplayData m_data;
};

class CSNCNavMapRouteDisplayStub : public CSNCNavStubBase {
public:
    void respondRouteRange(const CProxyHandle &client, const int &route, const int &first, const int &last) __asm__("FUN_08e56254");
};

void CSNCNavMapRouteDisplayStub::respondRouteRange(const CProxyHandle &client, const int &route, const int &first, const int &last)
{
    int target = findClient(0x80000001);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavMapRouteDisplayMessage *message = new SNavMapRouteDisplayMessage(address, SNavMapRouteDisplayMessage::MAXIMUM, 0x80000001);
        CSNCNavMapRouteDisplayData &data = message->m_data;
        data.m_36 = client;
        data.m_84 = route;
        data.m_88 = first;
        data.m_92 = last;
        respond(target, message);
    }
}
