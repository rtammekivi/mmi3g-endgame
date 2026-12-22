/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavStubMessage.h"

class CTrackpointGuidance {
public:
    CTrackpointGuidance &operator=(const CTrackpointGuidance &other) __asm__("FUN_081de532");

private:
    int m_0[3];
};

class CDistanceToGo {
public:
    CDistanceToGo &operator=(const CDistanceToGo &other) __asm__("FUN_081de58a");

private:
    int m_0[2];
};

class CNavSelectionCriteria {
public:
    CNavSelectionCriteria &operator=(const CNavSelectionCriteria &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CTimedLength {
public:
    CTimedLength &operator=(const CTimedLength &other) __asm__("FUN_081de5e4");

private:
    int m_0[4];
};

class CRouteCounters {
public:
    CRouteCounters &operator=(const CRouteCounters &other) __asm__("FUN_081de642");

private:
    int m_0[4];
};

class CWaypointDistance {
public:
    CWaypointDistance &operator=(const CWaypointDistance &other) __asm__("FUN_081de6a2");

private:
    int m_0[3];
};

class CWaypointDirection {
public:
    CWaypointDirection &operator=(const CWaypointDirection &other) __asm__("FUN_081de704");

private:
    char m_0[2];
};

class CWaypointInfo {
public:
    CWaypointInfo &operator=(const CWaypointInfo &other) __asm__("FUN_081de790");

private:
    int m_0[9];
};

class CWaypointDistanceTime {
public:
    CWaypointDistanceTime &operator=(const CWaypointDistanceTime &other) __asm__("FUN_081de844");

private:
    short m_0[5];
};

class CSNCNavWPNavigationData {
public:
    CTrackpointGuidance m_0;
    CDistanceToGo m_12;
    CNavSelectionCriteria m_20;
    CTimedLength m_76;
    CRouteCounters m_92;
    CWaypointDistance m_108;
    CWaypointDistance m_120;
    CWaypointDirection m_132;
    CWaypointInfo m_136;
    CWaypointInfo m_172;
    CWaypointDistanceTime m_208;
    CWaypointDistanceTime m_218;
};

class CSNCNavWPNavigationAttributes : public CSNCNavWPNavigationData {
public:
    void setValue0(const CTrackpointGuidance &value) { m_0 = value; }
    void setValue12(const CDistanceToGo &value) { m_12 = value; }
    void setValue20(const CNavSelectionCriteria &value) { m_20 = value; }
    void setValue76(const CTimedLength &value) { m_76 = value; }
    void setValue92(const CRouteCounters &value) { m_92 = value; }
    void setValue108(const CWaypointDistance &value) { m_108 = value; }
    void setValue120(const CWaypointDistance &value) { m_120 = value; }
    void setValue132(const CWaypointDirection &value) { m_132 = value; }
    void setValue136(const CWaypointInfo &value) { m_136 = value; }
    void setValue172(const CWaypointInfo &value) { m_172 = value; }
    void setValue208(const CWaypointDistanceTime &value) { m_208 = value; }
    void setValue218(const CWaypointDistanceTime &value) { m_218 = value; }
};

struct SNCNavWPNavigationAttributeMessage {
    char m_header[56];
    CSNCNavWPNavigationAttributes m_data;
};

class CSNCNavWPNavigationStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e588d8");

private:
    enum { VALID = 2 };

    SNCNavWPNavigationAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e57f38");

    char m_32[76];
    CTrackpointGuidance m_108;
    CDistanceToGo m_120;
    CNavSelectionCriteria m_128;
    CTimedLength m_184;
    CRouteCounters m_200;
    CWaypointDistance m_216;
    CWaypointDistance m_228;
    CWaypointDirection m_240;
    CWaypointInfo m_244;
    CWaypointInfo m_280;
    CWaypointDistanceTime m_316;
    CWaypointDistanceTime m_326;
    int m_states[12];
};

void CSNCNavWPNavigationStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue12(m_120);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue20(m_128);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000003:
        m_states[3] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue76(m_184);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000004:
        m_states[4] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue92(m_200);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue108(m_216);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000006:
        m_states[6] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue120(m_228);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000007:
        m_states[7] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue132(m_240);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000008:
        m_states[8] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue136(m_244);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000009:
        m_states[9] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue172(m_280);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000a:
        m_states[10] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue208(m_316);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000b:
        m_states[11] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavWPNavigationAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue218(m_326);
            sendAttribute(target, message);
        }
        break;
    }
}
