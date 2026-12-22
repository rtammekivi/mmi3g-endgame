/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN23SNavWPNavigationMessagenwEj=0x0807e738 _ZN23SNavWPNavigationMessageC1ERKijj=0x081e0a64 */
#include "CSNCNavStubMessage.h"

struct CProxyHandle {
    int m_0[3];
};

class CNavTrackpoint {
public:
    virtual ~CNavTrackpoint();

private:
    int m_longitude;
    int m_latitude;
    int m_altitude;
    int m_timeHigh;
    int m_timeLow;
    unsigned short m_flags;
    int m_speed;
};

class CNavWayPointState {
public:
    CNavWayPointState &operator=(const CNavWayPointState &other) __asm__("FUN_081de844");

private:
    char m_0[10];
};

class CSNCNavWPNavigationData {
public:
    char m_0[228];
    CProxyHandle m_228;
    char m_240[2304];
    unsigned short m_2544;
    CNavTrackpoint m_2548;
    CNavWayPointState m_2580;
    char m_2590[22];
};

struct SNavWPNavigationMessage {
    enum { MAXIMUM = 512 };

    SNavWPNavigationMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavWPNavigationData m_data;
};

class CSNCNavWPNavigationStub : public CSNCNavStubBase {
public:
    void respondWayPoint(const CProxyHandle &client, const unsigned short &index, const CNavTrackpoint &point, const CNavWayPointState &state) __asm__("FUN_08e58278");
};

void CSNCNavWPNavigationStub::respondWayPoint(const CProxyHandle &client, const unsigned short &index, const CNavTrackpoint &point, const CNavWayPointState &state)
{
    int target = findClient(0x80000007);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavWPNavigationMessage *message = new SNavWPNavigationMessage(address, SNavWPNavigationMessage::MAXIMUM, 0x80000007);
        CSNCNavWPNavigationData &data = message->m_data;
        data.m_228 = client;
        data.m_2544 = index;
        data.m_2548 = point;
        data.m_2580 = state;
        respond(target, message);
    }
}
