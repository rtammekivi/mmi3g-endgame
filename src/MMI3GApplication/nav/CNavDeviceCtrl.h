#ifndef CNAVDEVICECTRL_H
#define CNAVDEVICECTRL_H

#pragma interface

#include "CHBRequestProxy.h"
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
    int device() const { return m_device; }
    int session() const { return m_session; }
    void setSession(int session) { m_session = session; }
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
    CHBLogdevStream &operator=(const CHBLogdevStream &other);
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

class CNavSegmentList {
public:
    CNavSegmentList();
    ~CNavSegmentList();
    CNavSegmentList &operator=(const CNavSegmentList &other);

private:
    int m_0[5];
};

class CChannelList {
public:
    CChannelList();
    CChannelList(int capacity);
    ~CChannelList();
    CChannelList &operator=(const CChannelList &other);
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    void insert(int index, int count, const unsigned char *values) __asm__("FUN_080669f4");
    int size() const { return m_size; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

private:
    int m_size;
    int m_4[3];
};

class CSelectionCriteria {
public:
    CSelectionCriteria();
    CSelectionCriteria(const CSelectionCriteria &other);
    ~CSelectionCriteria();
    CSelectionCriteria &operator=(const CSelectionCriteria &other);

private:
    int m_0[14];
};

class CWaypointFilter {
public:
    CWaypointFilter();
    ~CWaypointFilter();
    CWaypointFilter &operator=(const CWaypointFilter &other);
    int parse(const CMostPayload &filter) __asm__("FUN_08e30dcc");

private:
    int m_0[42];
};

class CHBLogger {
public:
    CHBLogger(const CHBString &name, int console);
    ~CHBLogger();
    void info(int level, const char *fmt, ...) __asm__("FUN_08df1e54");
    void error(int level, const char *fmt, ...) __asm__("FUN_08df1bbc");
    void warning(int level, const char *fmt, ...) __asm__("FUN_08df1db0");
    void fatal(int level, const char *fmt, ...) __asm__("FUN_08df1b14");

private:
    int m_0[3];
};

class CHBByteReader {
public:
    CHBByteReader(const CMostPayload &payload);
    ~CHBByteReader();
    void read(int &value) __asm__("FUN_08df0f34");
    void read(unsigned short &value) __asm__("FUN_08df0dec");
    void read(unsigned char &value) __asm__("FUN_08df0d28");

private:
    int m_0[3];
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

class CNewTripProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08dffad4");
    int setRouteHandle(long long key, unsigned short handle) __asm__("FUN_08dffb70");
    int endSession(long long key) __asm__("FUN_080ae940");
};

class CTripChangeProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e00b1c");
};

class CRouteDeleteProperty : public CNavFblockProperty {
public:
    int setRouteHandle(long long key, unsigned short handle) __asm__("FUN_08e047c8");
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e04770");
    int endSession(long long key) __asm__("FUN_080ae940");
};

class CRouteSwitchProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e013b4");
};

class CDeviationProperty : public CNavFblockProperty {
public:
    int setRouteHandle(long long key, unsigned short handle) __asm__("FUN_08e13d4c");
    int setState(long long key, unsigned char state) __asm__("FUN_08e13dfc");
    int setSegments(long long key, const int &segments) __asm__("FUN_08e13eac");
    int endSession(long long key) __asm__("FUN_080ae940");
};

class CRouteListProperty : public CNavFblockProperty {
public:
    int setCount(int count) __asm__("FUN_08e15f34");
    int setRoutes(const CHBLogdevStream &routes) __asm__("FUN_08e15f8c");
    unsigned short position() __asm__("FUN_08e15e70");
    int size() __asm__("FUN_08e15e8c");
    int criteria() __asm__("FUN_08e15ea8");
    int direction() __asm__("FUN_08e15ec4");
    int mode() __asm__("FUN_08e15ee0");
    unsigned char filter() __asm__("FUN_08e15efc");
    int options() __asm__("FUN_08e15f18");
};

class CRouteActivationProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e00db0");
    unsigned short mode() __asm__("FUN_08e00d94");
};

class CRouteActivationErrorProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e010ac");
};

class CTripStoreProperty : public CNavFblockProperty {
public:
    int setTripId(unsigned char type, int id) __asm__("FUN_08e1bea0");
    int setRouteHandle(unsigned char type, unsigned short handle) __asm__("FUN_08e1bcb4");
    int setState(unsigned char type, unsigned char state) __asm__("FUN_08e1bc10");
};

class CRouteSectionsProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e03aec");
    int setSections(const int &sections) __asm__("FUN_08e03b44");
    unsigned short routeId() __asm__("FUN_08e03ab4");
    const CMostPayload &sections() __asm__("FUN_08e03ad0");
};

class CTripImportProperty : public CNavFblockProperty {
public:
    int setResult(long long key, unsigned short result) __asm__("FUN_08e002d4");
    int setResult(unsigned short result) __asm__("FUN_08e00174");
    int endSession(long long key) __asm__("FUN_080ae940");
};

class CTripExportProperty : public CNavFblockProperty {
public:
    int setTripId(int id) __asm__("FUN_08e198d4");
    int setTrip(const int &trip) __asm__("FUN_08e1992c");
};

class CTripListProperty : public CNavFblockProperty {
public:
    int setTrips(const int &trips) __asm__("FUN_08e19bf8");
};

class CCalculationProgressProperty : public CNavFblockProperty {
public:
    int setProgress(int progress) __asm__("FUN_08e05054");
};

class CCalculationStateProperty : public CNavFblockProperty {
public:
    int setState(int state) __asm__("FUN_08e05218");
};

class CRouteCriteriaProperty : public CNavFblockProperty {
public:
    int setRouteHandle(int handle) __asm__("FUN_08e04324");
    int setCriteria(int criteria) __asm__("FUN_08e0437c");
    int setDynamic(int dynamic) __asm__("FUN_08e043d4");
    int setOptions(int options) __asm__("FUN_08e0442c");
};

class CRouteCountProperty : public CNavFblockProperty {
public:
    int setCount(int count) __asm__("FUN_08e04ca4");
};

class CRouteCapacityProperty : public CNavFblockProperty {
public:
    int setCapacity(unsigned char capacity) __asm__("FUN_08e04e90");
};

class CDeviationInfoProperty : public CNavFblockProperty {
public:
    int setLength(int length) __asm__("FUN_08e141d0");
    int setTime(int time) __asm__("FUN_08e14228");
    int setState(int state) __asm__("FUN_08e14178");
};

class CActiveTripProperty : public CNavFblockProperty {
public:
    int setTripId(int id) __asm__("FUN_08e18a6c");
    int setTrip(const CHBLogdevStream &trip) __asm__("FUN_08e18ac8");
};

class CRouteStatusProperty : public CNavFblockProperty {
public:
    int setRouteHandle(unsigned short handle) __asm__("FUN_08e16324");
    int setState(unsigned char state) __asm__("FUN_08e1637c");
    int setProgress(unsigned short progress) __asm__("FUN_08e163d4");
    int setLength(int length) __asm__("FUN_08e1642c");
    int setTime(int time) __asm__("FUN_08e16484");
    int setDelay(int delay) __asm__("FUN_08e164dc");
    int setCriteria(int criteria) __asm__("FUN_08e16534");
    int setAvoided(int avoided) __asm__("FUN_08e1658c");
    int setOptions(int options) __asm__("FUN_08e165e4");
};

class CSpeechListProperty : public CNavFblockProperty {
public:
    int setList(const int &list) __asm__("FUN_08e14864");
};

class CTrailRecordingProperty : public CNavFblockProperty {
public:
    int setState(int state) __asm__("FUN_08e1132c");
};

class CWaypointListProperty : public CNavFblockProperty {
public:
    int position() __asm__("FUN_08e0bc20");
    int count() __asm__("FUN_08e0bc3c");
    unsigned short fields() __asm__("FUN_08e0bc58");
    const CMostPayload &filter() __asm__("FUN_08e0bc74");
};

class CWaypointSearchProperty : public CNavFblockProperty {
public:
    int position() __asm__("FUN_08e0c2d4");
    int count() __asm__("FUN_08e0c2f0");
    unsigned short fields() __asm__("FUN_08e0c30c");
    const CMostPayload &filter() __asm__("FUN_08e0c328");
    int setResult(int result) __asm__("FUN_08e0c344");
};

class CWaypointDetailProperty : public CNavFblockProperty {
public:
    int setIndex(int index) __asm__("FUN_08e0cac8");
    int setId(int id) __asm__("FUN_08e0cb20");
    int setType(unsigned char type) __asm__("FUN_08e0cb78");
    int setDistance(unsigned short distance) __asm__("FUN_08e0cbd0");
    int setDirection(unsigned short direction) __asm__("FUN_08e0cc28");
    int setTime(unsigned short time) __asm__("FUN_08e0cc80");
};

class CWaypointImportProperty : public CNavFblockProperty {
public:
    int setSession(unsigned short session) __asm__("FUN_08e100f0");
    int setImported(short count) __asm__("FUN_08e10148");
    int setRejected(short count) __asm__("FUN_08e101a0");
    int setTotal(short count) __asm__("FUN_08e101f8");
    int setState(unsigned char state) __asm__("FUN_08e10250");
    int setText(const CMostPayload &text) __asm__("FUN_08e102a8");
};

class CWaypointExportProperty : public CNavFblockProperty {
public:
    int setSession(unsigned short session) __asm__("FUN_08e10db0");
};

class CWaypointGuidanceProperty : public CNavFblockProperty {
public:
    int setActive(int active) __asm__("FUN_08e0da7c");
    int setMode(int mode) __asm__("FUN_08e0dad4");
    int setRouteId(int id) __asm__("FUN_08e0db2c");
};

class CWaypointStatusProperty : public CNavFblockProperty {
public:
    int setState(int state) __asm__("FUN_08e0dd3c");
    int setCount(int count) __asm__("FUN_08e0dd94");
};

class CNextWaypointProperty : public CNavFblockProperty {
public:
    int setIndex(int index) __asm__("FUN_08e0e1d8");
    int setDistance(int distance) __asm__("FUN_08e0e230");
    int setDirection(int direction) __asm__("FUN_08e0e288");
    int setTime(int time) __asm__("FUN_08e0e2e0");
};

class CWaypointCompassProperty : public CNavFblockProperty {
public:
    int setHeading(int heading) __asm__("FUN_08e0e564");
    int setBearing(int bearing) __asm__("FUN_08e0e5c0");
    int setDistance(int distance) __asm__("FUN_08e0e618");
    int setState(int state) __asm__("FUN_08e0e670");
};

class CWaypointArrivalProperty : public CNavFblockProperty {
public:
    int setDistance(int distance) __asm__("FUN_08e0e8d4");
    int setTime(int time) __asm__("FUN_08e0e92c");
    int setState(int state) __asm__("FUN_08e0e984");
};

class CWaypointSpeedProperty : public CNavFblockProperty {
public:
    int setSpeed(int speed) __asm__("FUN_08e0ebe8");
    int setAverage(int average) __asm__("FUN_08e0ec40");
    int setState(int state) __asm__("FUN_08e0ec98");
};

class CWaypointAltitudeProperty : public CNavFblockProperty {
public:
    int setAltitude(int altitude) __asm__("FUN_08e0eea8");
    int setState(int state) __asm__("FUN_08e0ef00");
};

class CWaypointPositionProperty : public CNavFblockProperty {
public:
    int setLongitude(int longitude) __asm__("FUN_08e0f710");
    int setLatitude(int latitude) __asm__("FUN_08e0f768");
    int setAltitude(int altitude) __asm__("FUN_08e0f7c0");
    int setHeading(int heading) __asm__("FUN_08e0f818");
    int setState(int state) __asm__("FUN_08e0f870");
};

class CWaypointTrackProperty : public CNavFblockProperty {
public:
    int setIndex(int index) __asm__("FUN_08e0fb58");
    int setCount(int count) __asm__("FUN_08e0fbb0");
    int setLength(int length) __asm__("FUN_08e0fc08");
    int setTime(int time) __asm__("FUN_08e0fc60");
    int setState(int state) __asm__("FUN_08e0fcb8");
};

class CZoomStateProperty : public CNavFblockProperty {
public:
    int setState(const CHBLogdevStream &state) __asm__("FUN_08e09b78");
};

class CZoomImageProperty : public CNavFblockProperty {
public:
    int setSession(unsigned short session) __asm__("FUN_08e0ad9c");
    int setImage(const int &image) __asm__("FUN_08e0adf4");
};

class CNavPowerProperty;

class CNavigationMostFblock {
public:
    CNavPowerProperty &sourceActivity() { return *(CNavPowerProperty *)(m_0 + 0x1558); }
    CTrailRecordingProperty &trailRecording() { return *(CTrailRecordingProperty *)(m_0 + 0xef6c); }
    CNavFblockProperty &trailList() { return *(CNavFblockProperty *)(m_0 + 0xf100); }
    CNavFblockProperty &trailDelete() { return *(CNavFblockProperty *)(m_0 + 0xf334); }
    CNavFblockProperty &trailRename() { return *(CNavFblockProperty *)(m_0 + 0xf520); }
    CNavFblockProperty &trailExport() { return *(CNavFblockProperty *)(m_0 + 0xf6e0); }
    CWaypointListProperty &waypointList() { return *(CWaypointListProperty *)(m_0 + 0xc27c); }
    CNavFblockProperty &waypointCount() { return *(CNavFblockProperty *)(m_0 + 0xc4c8); }
    CWaypointSearchProperty &waypointSearch() { return *(CWaypointSearchProperty *)(m_0 + 0xc670); }
    CNavFblockProperty &waypointStore() { return *(CNavFblockProperty *)(m_0 + 0xc878); }
    CWaypointDetailProperty &waypointDetail() { return *(CWaypointDetailProperty *)(m_0 + 0xca3c); }
    CNavFblockProperty &waypointDelete() { return *(CNavFblockProperty *)(m_0 + 0xcc48); }
    CNavFblockProperty &waypointRename() { return *(CNavFblockProperty *)(m_0 + 0xcdf4); }
    CWaypointGuidanceProperty &waypointGuidance() { return *(CWaypointGuidanceProperty *)(m_0 + 0xd260); }
    CWaypointStatusProperty &waypointStatus() { return *(CWaypointStatusProperty *)(m_0 + 0xd3f4); }
    CNextWaypointProperty &nextWaypoint() { return *(CNextWaypointProperty *)(m_0 + 0xd700); }
    CWaypointCompassProperty &waypointCompass() { return *(CWaypointCompassProperty *)(m_0 + 0xd8ac); }
    CWaypointArrivalProperty &waypointArrival() { return *(CWaypointArrivalProperty *)(m_0 + 0xda58); }
    CWaypointSpeedProperty &waypointSpeed() { return *(CWaypointSpeedProperty *)(m_0 + 0xdbe8); }
    CWaypointAltitudeProperty &waypointAltitude() { return *(CWaypointAltitudeProperty *)(m_0 + 0xdd78); }
    CWaypointPositionProperty &waypointPosition() { return *(CWaypointPositionProperty *)(m_0 + 0xe274); }
    CWaypointTrackProperty &waypointTrack() { return *(CWaypointTrackProperty *)(m_0 + 0xe438); }
    CWaypointImportProperty &waypointImport() { return *(CWaypointImportProperty *)(m_0 + 0xe5fc); }
    CNavFblockProperty &waypointImportCancel() { return *(CNavFblockProperty *)(m_0 + 0xe834); }
    CWaypointExportProperty &waypointExport() { return *(CWaypointExportProperty *)(m_0 + 0xec00); }
    CNavFblockProperty &waypointExportCancel() { return *(CNavFblockProperty *)(m_0 + 0xedd8); }
    CZoomStateProperty &zoomState() { return *(CZoomStateProperty *)(m_0 + 0xb14c); }
    CZoomImageProperty &zoomImage() { return *(CZoomImageProperty *)(m_0 + 0xb780); }
    CNavFblockProperty &selectionCriteriaDescription() { return *(CNavFblockProperty *)(m_0 + 17496); }
    CNavFblockProperty &selectionCriteria() { return *(CNavFblockProperty *)(m_0 + 17948); }
    CNavFblockProperty &locationDescriptionTransform() { return *(CNavFblockProperty *)(m_0 + 18464); }
    CNavFblockProperty &valueCount() { return *(CNavFblockProperty *)(m_0 + 18912); }
    CNavFblockProperty &valueList() { return *(CNavFblockProperty *)(m_0 + 19404); }
    CNavFblockProperty &valueSpell() { return *(CNavFblockProperty *)(m_0 + 19968); }
    CNavFblockProperty &valueDetail() { return *(CNavFblockProperty *)(m_0 + 20532); }
    CNavFblockProperty &bestMatch() { return *(CNavFblockProperty *)(m_0 + 0xaa78); }
    CNavFblockProperty &bestMatchPlus() { return *(CNavFblockProperty *)(m_0 + 0xacac); }
    CNavFblockProperty &releaseList() { return *(CNavFblockProperty *)(m_0 + 0x10dcc); }
    CNavFblockProperty &listInfo() { return *(CNavFblockProperty *)(m_0 + 0x10f60); }
    CNavFblockProperty &translateList() { return *(CNavFblockProperty *)(m_0 + 0x1114c); }
    CSpeechListProperty &prepareList() { return *(CSpeechListProperty *)(m_0 + 0x10bf4); }
    CNewTripProperty &newTrip() { return *(CNewTripProperty *)(m_0 + 22264); }
    CTripImportProperty &tripImport() { return *(CTripImportProperty *)(m_0 + 22736); }
    CNavFblockProperty &routeCancel() { return *(CNavFblockProperty *)(m_0 + 23304); }
    CTripChangeProperty &tripChange() { return *(CTripChangeProperty *)(m_0 + 24200); }
    CRouteActivationProperty &routeActivation() { return *(CRouteActivationProperty *)(m_0 + 24972); }
    CRouteActivationErrorProperty &routeActivationError() { return *(CRouteActivationErrorProperty *)(m_0 + 25352); }
    CRouteSwitchProperty &routeSwitch() { return *(CRouteSwitchProperty *)(m_0 + 25756); }
    CRouteSectionsProperty &routeSections() { return *(CRouteSectionsProperty *)(m_0 + 31268); }
    CTripStoreProperty &tripStore() { return *(CTripStoreProperty *)(m_0 + 32684); }
    CRouteCriteriaProperty &routeCriteria() { return *(CRouteCriteriaProperty *)(m_0 + 0x8134); }
    CRouteDeleteProperty &routeDelete() { return *(CRouteDeleteProperty *)(m_0 + 0x82e8); }
    CNavFblockProperty &routeStop() { return *(CNavFblockProperty *)(m_0 + 0x847c); }
    CRouteCountProperty &routeCount() { return *(CRouteCountProperty *)(m_0 + 0x8744); }
    CRouteCapacityProperty &routeCapacity() { return *(CRouteCapacityProperty *)(m_0 + 0x88a4); }
    CCalculationProgressProperty &calculationProgress() { return *(CCalculationProgressProperty *)(m_0 + 0x8a08); }
    CCalculationStateProperty &calculationState() { return *(CCalculationStateProperty *)(m_0 + 0x8b6c); }
    CDeviationProperty &deviation() { return *(CDeviationProperty *)(m_0 + 0x1063c); }
    CDeviationInfoProperty &deviationInfo() { return *(CDeviationInfoProperty *)(m_0 + 0x108a0); }
    CRouteListProperty &routeList() { return *(CRouteListProperty *)(m_0 + 0x11770); }
    CRouteStatusProperty &routeStatus() { return *(CRouteStatusProperty *)(m_0 + 0x119c0); }
    CActiveTripProperty &activeTrip() { return *(CActiveTripProperty *)(m_0 + 0x13050); }
    CTripExportProperty &tripExport() { return *(CTripExportProperty *)(m_0 + 0x13774); }
    CTripListProperty &tripList() { return *(CTripListProperty *)(m_0 + 0x13920); }
    CNavFblockProperty &tripDelete() { return *(CNavFblockProperty *)(m_0 + 0x13b0c); }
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
