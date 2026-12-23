/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN16SNavRouteMessagenwEj=0x0807e738 _ZN16SNavRouteMessageC1ERKijj=0x081d4c10 */
#include "CSNCNavRouteData.h"
#include "CSNCNavStubMessage.h"

struct SNavRouteMessage {
    enum { MAXIMUM = 512 };

    SNavRouteMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavRouteData m_data;
};

class CSNCNavRouteStub : public CSNCNavStubBase {
public:
    void respondTripName(const CProxyHandle &client, const int &index, const CHBString &name) __asm__("FUN_08e52c04");
    void respondDistances(const CProxyHandle &client, const long &first, const long &second, const long &third) __asm__("FUN_08e52fc4");
    void respondTripOrder(const CProxyHandle &client, const int &result, const CNavValue8e34890 &order) __asm__("FUN_08e5308c");
    void respondTripRange(const CProxyHandle &client, const unsigned short &trip, const long &first, const long &last) __asm__("FUN_08e53158");
    void respondTripData(const CProxyHandle &client, const unsigned short &trip, const unsigned char &kind, const CHBByteBuffer &buffer) __asm__("FUN_08e532ec");
    void respondTripRoute(const CProxyHandle &client, const unsigned short &trip, const CNavTripRoute &route, const unsigned &flags, const CNavSelectionCriteria &location) __asm__("FUN_08e53470");
};

void CSNCNavRouteStub::respondTripName(const CProxyHandle &client, const int &index, const CHBString &name)
{
    int target = findClient(0x8000000f);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavRouteMessage *message = new SNavRouteMessage(address, SNavRouteMessage::MAXIMUM, 0x8000000f);
        CSNCNavRouteData &data = message->m_data;
        data.m_52 = client;
        data.m_2464 = index;
        data.m_2468 = name;
        respond(target, message);
    }
}

void CSNCNavRouteStub::respondDistances(const CProxyHandle &client, const long &first, const long &second, const long &third)
{
    int target = findClient(0x8000000a);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavRouteMessage *message = new SNavRouteMessage(address, SNavRouteMessage::MAXIMUM, 0x8000000a);
        CSNCNavRouteData &data = message->m_data;
        data.m_52 = client;
        data.m_2412 = first;
        data.m_2416 = second;
        data.m_2420 = third;
        respond(target, message);
    }
}

void CSNCNavRouteStub::respondTripOrder(const CProxyHandle &client, const int &result, const CNavValue8e34890 &order)
{
    int target = findClient(0x80000009);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavRouteMessage *message = new SNavRouteMessage(address, SNavRouteMessage::MAXIMUM, 0x80000009);
        CSNCNavRouteData &data = message->m_data;
        data.m_52 = client;
        data.m_2388 = result;
        data.m_2392 = order;
        respond(target, message);
    }
}

void CSNCNavRouteStub::respondTripRange(const CProxyHandle &client, const unsigned short &trip, const long &first, const long &last)
{
    int target = findClient(0x80000008);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavRouteMessage *message = new SNavRouteMessage(address, SNavRouteMessage::MAXIMUM, 0x80000008);
        CSNCNavRouteData &data = message->m_data;
        data.m_52 = client;
        data.m_64 = trip;
        data.m_2380 = first;
        data.m_2384 = last;
        respond(target, message);
    }
}

void CSNCNavRouteStub::respondTripData(const CProxyHandle &client, const unsigned short &trip, const unsigned char &kind, const CHBByteBuffer &buffer)
{
    int target = findClient(0x80000006);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavRouteMessage *message = new SNavRouteMessage(address, SNavRouteMessage::MAXIMUM, 0x80000006);
        CSNCNavRouteData &data = message->m_data;
        data.m_52 = client;
        data.m_64 = trip;
        data.m_2328 = kind;
        data.m_2332 = buffer;
        respond(target, message);
    }
}

void CSNCNavRouteStub::respondTripRoute(const CProxyHandle &client, const unsigned short &trip, const CNavTripRoute &route, const unsigned &flags, const CNavSelectionCriteria &location)
{
    int target = findClient(0x80000004);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavRouteMessage *message = new SNavRouteMessage(address, SNavRouteMessage::MAXIMUM, 0x80000004);
        CSNCNavRouteData &data = message->m_data;
        data.m_52 = client;
        data.m_64 = trip;
        data.m_68 = route;
        data.m_2268 = flags;
        data.m_2272 = location;
        respond(target, message);
    }
}
