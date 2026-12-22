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
    long long key() const { return ((unsigned long long)(unsigned)m_target << 32) | (unsigned)m_session; }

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
    void reset(int position) __asm__("FUN_08df0938");
    void append(const CHBString &text) __asm__("FUN_08df07ac");
    void rewind() __asm__("FUN_08df0924");
    void readByte(unsigned char &value) __asm__("FUN_08df0278");
    const unsigned char *data() const __asm__("FUN_0807d964");
    int size() const { return m_size; }
    int write(const unsigned char *data, int size) __asm__("FUN_08deff34");
    void appendByte(unsigned char value) __asm__("FUN_08df01a0");

private:
    int m_0[4];
    int m_size;
    int m_20[4];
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
    void sendError(const CMostHandle &handle, unsigned char code, const CHBLogdevStream &data) __asm__("FUN_08defdb4");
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

class CPositionProperty : public CNavFblockProperty {
public:
    int setQuality(unsigned char quality) __asm__("FUN_08dfae00");
    int setLongitude(int longitude) __asm__("FUN_08dfae58");
    int setLatitude(int latitude) __asm__("FUN_08dfaeb0");
    int setHeight(short height) __asm__("FUN_08dfaf08");
    int setHeading(unsigned char heading) __asm__("FUN_08dfaf60");
    int setCountry(int country) __asm__("FUN_08dfafb8");
    int setState(int state) __asm__("FUN_08dfb010");
    int setCity(int city) __asm__("FUN_08dfb068");
    int setDistrict(int district) __asm__("FUN_08dfb0c0");
    int setStreet(int street) __asm__("FUN_08dfb118");
    int setCrossing(int crossing) __asm__("FUN_08dfb170");
};

class CGpsInfoProperty : public CNavFblockProperty {
public:
    int setFix(unsigned char fix) __asm__("FUN_08e16920");
    int setVisible(unsigned char visible) __asm__("FUN_08e1697c");
    int setUsed(unsigned char used) __asm__("FUN_08e169d8");
    int setHdop(unsigned char hdop) __asm__("FUN_08e16a34");
    int setVdop(unsigned char vdop) __asm__("FUN_08e16a90");
    int setPdop(unsigned char pdop) __asm__("FUN_08e16aec");
    int setTime(const int &time) __asm__("FUN_08e16b48");
};

class CPositionDescriptionProperty : public CNavFblockProperty {
public:
    int setLongitude(int longitude) __asm__("FUN_08dfc140");
    int setLatitude(int latitude) __asm__("FUN_08dfc198");
    int setHeading(unsigned short heading) __asm__("FUN_08dfc1f0");
    int setCountry(int country) __asm__("FUN_08dfc248");
    int setState(int state) __asm__("FUN_08dfc2a0");
    int setCity(int city) __asm__("FUN_08dfc2f8");
    int setDistrict(int district) __asm__("FUN_08dfc350");
    int setStreet(int street) __asm__("FUN_08dfc3a8");
    int setCrossing(int crossing) __asm__("FUN_08dfc400");
    int setText(const CHBLogdevStream &text) __asm__("FUN_08dfc458");
};

class CPositionSearchProperty : public CNavFblockProperty {
};

class CPositionConversionProperty : public CNavFblockProperty {
public:
    int setPosition(const int &position) __asm__("FUN_08dfbd54");
};

class CMapRouteSegmentsProperty : public CNavFblockProperty {
};

class CDatabaseStateProperty : public CNavFblockProperty {
public:
    int setState(unsigned char state) __asm__("FUN_08df8938");
};

class CSelfTestProperty : public CNavFblockProperty {
public:
    int setResult(unsigned char result) __asm__("FUN_08df8bd0");
};

class CNavVersionProperty : public CNavFblockProperty {
public:
    int setHardware(unsigned char version) __asm__("FUN_08e1254c");
    int setMinor(unsigned char version) __asm__("FUN_08e125a4");
    int setRevision(unsigned char version) __asm__("FUN_08e125fc");
    int setMajor(unsigned char version) __asm__("FUN_08e12654");
    int setBuild(unsigned short build) __asm__("FUN_08e126ac");
    int setDatabase(unsigned short database) __asm__("FUN_08e127b4");
    int setBuildDate(const int &date) __asm__("FUN_08e12704");
    int setDatabaseDate(const int &date) __asm__("FUN_08e1275c");
};

class CDaylightSavingProperty : public CNavFblockProperty {
public:
    int setActive(int active) __asm__("FUN_08df7a9c");
};

class CTimeZoneProperty : public CNavFblockProperty {
public:
    int setActive(int active) __asm__("FUN_08df7e50");
};

class CDatabaseInfoProperty : public CNavFblockProperty {
public:
    int setState(unsigned char state) __asm__("FUN_08df85d8");
    int setText(const CMostPayload &text) __asm__("FUN_08df8630");
    int setText(const CHBLogdevStream &text) __asm__("FUN_08df8630");
};

class CDiagnosisProperty : public CNavFblockProperty {
public:
    int beginSession(long long key) __asm__("FUN_08e1333c");
    int setResult(long long key, const CHBString &result) __asm__("FUN_08e13380");
    int endSession(long long key) __asm__("FUN_080ae940");
};

class CDatabaseUpdateProperty : public CNavFblockProperty {
public:
    int setProgress(const int &progress) __asm__("FUN_08e1880c");
};

class CDatabaseActivationProperty : public CNavFblockProperty {
public:
    int setState(unsigned short state) __asm__("FUN_08e18e7c");
};

class CNavigationMostFblock {
public:
    CNavFblockProperty &userLanguage() { return *(CNavFblockProperty *)(m_0 + 6244); }
    CNavFblockProperty &databaseLanguage() { return *(CNavFblockProperty *)(m_0 + 7072); }
    CDaylightSavingProperty &daylightSaving() { return *(CDaylightSavingProperty *)(m_0 + 7900); }
    CTimeZoneProperty &timeZone() { return *(CTimeZoneProperty *)(m_0 + 8656); }
    CDatabaseInfoProperty &databaseInfo() { return *(CDatabaseInfoProperty *)(m_0 + 9796); }
    CDatabaseStateProperty &databaseState() { return *(CDatabaseStateProperty *)(m_0 + 10576); }
    CSelfTestProperty &selfTest() { return *(CSelfTestProperty *)(m_0 + 10852); }
    CNavFblockProperty &dateTime() { return *(CNavFblockProperty *)(m_0 + 11232); }
    CNavVersionProperty &version() { return *(CNavVersionProperty *)(m_0 + 0xfa5c); }
    CDiagnosisProperty &diagnosis() { return *(CDiagnosisProperty *)(m_0 + 0x102fc); }
    CDatabaseUpdateProperty &databaseUpdate() { return *(CDatabaseUpdateProperty *)(m_0 + 0x12e78); }
    CDatabaseActivationProperty &databaseActivation() { return *(CDatabaseActivationProperty *)(m_0 + 0x131f8); }
    CPositionProperty &position() { return *(CPositionProperty *)(m_0 + 14208); }
    CPositionSearchProperty &positionSearch() { return *(CPositionSearchProperty *)(m_0 + 15612); }
    CPositionConversionProperty &positionConversion() { return *(CPositionConversionProperty *)(m_0 + 16036); }
    CPositionDescriptionProperty &positionDescription() { return *(CPositionDescriptionProperty *)(m_0 + 16528); }
    CGpsInfoProperty &gpsInfo() { return *(CGpsInfoProperty *)(m_0 + 0x11be4); }
    CMapRouteSegmentsProperty &mapRouteSegments() { return *(CMapRouteSegmentsProperty *)(m_0 + 0x11338); }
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
    void unregisterNotification(CMostEventClient *client) __asm__("FUN_0808ee78");
    void unregisterClient(CMostEventClient *client) __asm__("FUN_0808fecc");

private:
    char m_0[84880];
};

CNavigationMostFblock *getNavigationFblock(int instance, CMostEventClient *client, int reserved) __asm__("FUN_081bb6bc");

#endif
