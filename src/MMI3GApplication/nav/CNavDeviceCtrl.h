#ifndef CNAVDEVICECTRL_H
#define CNAVDEVICECTRL_H

#pragma interface

#include "CHBTrace.h"
#include "../most/CMostProperty.h"

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CMostNotificationClient {
public:
    CMostNotificationClient();
    virtual ~CMostNotificationClient();
    virtual void n2();
    virtual void n3();
    virtual void n4();
    virtual void n5();

private:
    int m_4[26];
};

struct CMostEventMessage : public CMostMessage {
    int m_session;
    int m_device;
};

struct CMostEvent {
    int m_0[5];
    CMostEventMessage m_message;
};

class CMostHandle {
public:
    CMostHandle();
    CMostHandle(int session, int device, int sender);
    ~CMostHandle();
    int target() const { return m_target; }

private:
    int m_target;
    int m_device;
    int m_session;
};

class CMostEventClient {
public:
    CMostEventClient();
    virtual ~CMostEventClient();
    virtual void processEvent(const CMostEvent &event);

private:
    int m_4[3];
};

struct SNCUpdate {
    int m_0[2];
    unsigned m_id;
};

struct SNCUpdateEvent {
    int m_0[5];
    SNCUpdate m_update;
};

class CHBLogdevStream {
public:
    CHBLogdevStream(int capacity);
    ~CHBLogdevStream();
    void append(int value) __asm__("FUN_08df0550");
    void appendByte(unsigned char value) __asm__("FUN_08df01a0");

private:
    int m_0[9];
};

class CNavFblockProperty {
public:
    int send() __asm__("FUN_08099b1a");
    void sendResult() __asm__("FUN_080adce0");
    void setTarget(int target) __asm__("FUN_08099c64");
    void addClient(int device) __asm__("FUN_080a0760");
    void removeClient(int device) __asm__("FUN_080a06fc");
    void registerClient(CMostEventClient *client) __asm__("FUN_08099e90");
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CMostPayload &data) __asm__("FUN_08099bc4");
    void setErrorData(const CHBLogdevStream &data) __asm__("FUN_08099bc4");
    void sendError(int target, unsigned char code, const CMostPayload &data) __asm__("FUN_08defd68");
};

class CSpeechVolumeProperty : public CNavFblockProperty {
public:
    int setVolume(unsigned char volume) __asm__("FUN_08e07a90");
};

class CSpeechStatusProperty : public CNavFblockProperty {
public:
    int setActive(int active) __asm__("FUN_08e076d0");
    int setState(int state) __asm__("FUN_08e07678");
};

class CSpeechSpeakersProperty : public CNavFblockProperty {
};

class CSpeechOutputProperty : public CNavFblockProperty {
};

class CSpeechTestProperty : public CNavFblockProperty {
public:
    int setResult(unsigned short result) __asm__("FUN_08e19230");
};

class CRouteInfoProperty : public CNavFblockProperty {
public:
    int setRouteId(unsigned id) __asm__("FUN_08e01a00");
    int setDistance(short distance) __asm__("FUN_08e01a58");
    int setDeviation(short deviation) __asm__("FUN_08e01ab0");
    int setTime(short time) __asm__("FUN_08e01b08");
    int setValid(unsigned char valid) __asm__("FUN_08e01b60");
};

class CRouteInfoExProperty : public CNavFblockProperty {
public:
    int setRouteId(unsigned id) __asm__("FUN_08e01e48");
    int setDistance(int distance) __asm__("FUN_08e01ea0");
    int setDeviation(int deviation) __asm__("FUN_08e01ef8");
    int setTime(int time) __asm__("FUN_08e01f50");
    int setValid(unsigned char valid) __asm__("FUN_08e01fa8");
};

class CDestinationInfoProperty : public CNavFblockProperty {
public:
    int setRouteId(unsigned id) __asm__("FUN_08e02538");
    int setDistance(short distance) __asm__("FUN_08e02590");
    int setDeviation(short deviation) __asm__("FUN_08e025e8");
    int setTime(short time) __asm__("FUN_08e02640");
    int setValid(unsigned char valid) __asm__("FUN_08e02698");
};

class CWaypointInfoProperty : public CNavFblockProperty {
public:
    int setRouteId(unsigned id) __asm__("FUN_08e029d8");
    int setWaypoint(unsigned waypoint) __asm__("FUN_08e02a30");
    int setDistance(short distance) __asm__("FUN_08e02a88");
    int setDeviation(short deviation) __asm__("FUN_08e02ae0");
    int setTime(short time) __asm__("FUN_08e02b38");
    int setValid(unsigned char valid) __asm__("FUN_08e02b90");
};

class CGuidanceVersionProperty : public CNavFblockProperty {
public:
    int version() __asm__("FUN_08e16da8");
    int supportedVersion() __asm__("FUN_08e16e1c");
};

class CTurnListProperty : public CNavFblockProperty {
public:
    int setRouteId(unsigned id) __asm__("FUN_08e0b1d0");
    int setTurns(const CMostPayload &turns) __asm__("FUN_08e0b228");
};

class CLaneInfoProperty : public CNavFblockProperty {
public:
    int setState(unsigned char state) __asm__("FUN_08e06440");
    int setLanes(const int &lanes) __asm__("FUN_08e06498");
};

class CNavigationMostFblock {
public:
    CRouteInfoProperty &routeInfo() { return *(CRouteInfoProperty *)(m_0 + 26652); }
    CRouteInfoExProperty &routeInfoEx() { return *(CRouteInfoExProperty *)(m_0 + 27104); }
    CDestinationInfoProperty &destinationInfo() { return *(CDestinationInfoProperty *)(m_0 + 28032); }
    CWaypointInfoProperty &waypointInfo() { return *(CWaypointInfoProperty *)(m_0 + 28484); }
    CGuidanceVersionProperty &guidanceVersion() { return *(CGuidanceVersionProperty *)(m_0 + 0x11e04); }
    CTurnListProperty &turnList() { return *(CTurnListProperty *)(m_0 + 0xbbd8); }
    CLaneInfoProperty &laneInfo() { return *(CLaneInfoProperty *)(m_0 + 0x97d8); }
    CSpeechVolumeProperty &speechVolume() { return *(CSpeechVolumeProperty *)(m_0 + 0xa4b4); }
    CSpeechSpeakersProperty &speechSpeakers() { return *(CSpeechSpeakersProperty *)(m_0 + 0x9fe4); }
    CSpeechOutputProperty &speechOutput() { return *(CSpeechOutputProperty *)(m_0 + 0xa338); }
    CSpeechTestProperty &speechTest() { return *(CSpeechTestProperty *)(m_0 + 0x133d4); }
    CSpeechStatusProperty &speechStatus() { return *(CSpeechStatusProperty *)(m_0 + 0xa1bc); }
    void unregisterClient(CMostEventClient *client) __asm__("FUN_0808fecc");

private:
    char m_0[84880];
};

CNavigationMostFblock *getNavigationFblock(int instance, CMostEventClient *client, int reserved) __asm__("FUN_081bb6bc");

#endif
