#ifndef CGNAVDEVREQUESTS_H
#define CGNAVDEVREQUESTS_H

#pragma interface

#include "CGNavDevTypes.h"

class CNavTripStation;

class CNavTripDefinition {
public:
    explicit CNavTripDefinition(int capacity);
    CNavTripDefinition(const CNavTripDefinition &other);
    ~CNavTripDefinition();
    CNavTripDefinition &operator=(const CNavTripDefinition &other) __asm__("FUN_081d3a68");
    CNavTripStation &at(int index) __asm__("FUN_08e32594");

private:
    int m_0[550];
};

class CNavTripItemData {
public:
    CNavTripItemData();
    CNavTripItemData(const CNavTripItemData &other);
    ~CNavTripItemData();
    int size() const __asm__("FUN_08e3edd4");
    char *data(int size) __asm__("FUN_08e3ee64");

private:
    int m_0[2];
};

class CNavTripItem {
public:
    CNavTripItem();
    ~CNavTripItem();
    CNavTripItem &operator=(const CNavTripItem &other) __asm__("FUN_08d8a17c");
    int criterion() const { return m_criterion; }
    int format() const { return m_format; }
    const CNavTripItemData &data() const { return m_data; }
    int getText(CHBString &text) const __asm__("FUN_08e396b0");
    int getPosition(int &longitude, int &latitude) const __asm__("FUN_08e396d0");
    void set(int criterion, const CNavTripItemData &data) __asm__("FUN_08e39544");
    void set(int criterion, const CHBString &text) __asm__("FUN_08e395a0");
    void set(int criterion, int format, int longitude, int latitude) __asm__("FUN_08e395dc");

private:
    int m_0;
    int m_criterion;
    int m_format;
    CHBString m_text;
    CNavTripItemData m_data;
    int m_24[3];
};

class CNavTripStart {
public:
    CNavTripStart();
    CNavTripStart(const CNavTripStart &other);
    ~CNavTripStart();
    CNavTripStart &operator=(const CNavTripStart &other) __asm__("FUN_08e3abb0");
    int count() const { return m_count; }
    const CNavTripItem &at(int index) const __asm__("FUN_08e3ac84");
    int append(const CNavTripItem &item) __asm__("FUN_08e3af40");
    void clear() __asm__("FUN_08e3a9d8");

private:
    int m_0;
    int m_count;
    int m_8[12];
};

class CNavTripStation {
public:
    static unsigned checkedIndex(unsigned index)
    {
        if (index > 255)
            index = 0;
        return index;
    }
    int setCriteria(int count, const int *criteria) __asm__("FUN_08e31b34");
    int criterion(unsigned index) const { return m_criteria[checkedIndex(index)]; }

    int m_0;
    CNavTripStart m_start;
    int m_isActive;
    int m_criteriaCount;

private:
    int m_criteria[256];
};

class CNavTripStations {
public:
    int count() const { return m_count; }

private:
    int m_0[274];

public:
    int m_count;
};

class CGNavDevTestTrip {
public:
    CGNavDevTestTrip();
    ~CGNavDevTestTrip();
    const CNavTripStart &start() const { return m_start; }
    const CNavTripStations &stations() const { return m_stations; }
    const CNavTripStation &at(int index) const __asm__("FUN_08e34b10");

private:
    int m_0[2];

public:
    CNavTripStations m_stations;

private:
    int m_1108[276];
    CNavTripStart m_start;
};

const CNavRoute &navRoute(CNavRoute &route, const CGNavDevTestTrip &trip) __asm__("FUN_08d8b5e8");

class CNavTripStarts {
public:
    CNavTripStarts();
    ~CNavTripStarts();
    int count() const { return m_count; }
    const CNavTripStart &first() __asm__("FUN_08e3a3e4");
    const CNavTripStart &next() __asm__("FUN_08e3a3cc");

private:
    int m_0;
    int m_count;
    int m_8[24];
};

CNavRouteOption &navRouteOption(CNavRouteOption &option, const int *criteria, const int &count) __asm__("FUN_08d8aa18");

class CNavTripChange {
public:
    CNavTripChange();
    ~CNavTripChange();

private:
    int m_0[53];
};

struct CNavRouteCriteria {
    int m_criteria[32];
};

const CNavRouteCriteria &navRouteCriteria(CNavRouteCriteria &criteria, int &count, const CNavRouteOption &options) __asm__("FUN_08d8a3b8");
const CNavTripDefinition &navTripDefinition(CNavTripDefinition &definition, const CNavRoute &route) __asm__("FUN_08d8b2b0");
const CNavTripStart &navTripStart(CNavTripStart &start, const CNavLocation &location) __asm__("FUN_08d89e58");
CGNavDevSegmentId &navDevSegmentId(CGNavDevSegmentId &segmentId, const CGSegmentId &source) __asm__("FUN_08d8af98");
const CGSegmentId &navSegmentId(CGSegmentId &segmentId, const CGNavDevSegmentId &source) __asm__("FUN_08d8afe4");

const CNavLocation &navLocation(CNavLocation &location, const CNavTripStart &source) __asm__("FUN_08d8a1c8");

class CGNavDevDetailInfo {
public:
    CGNavDevDetailInfo();
    CGNavDevDetailInfo &operator=(const CGNavDevDetailInfo &other) __asm__("FUN_08d8b7bc");
    const int &criterion() const { return m_criterion; }
    const int &isPoi() const { return m_isPoi; }
    const CHBString &data() const { return m_data; }
    const int &hasNumber() const { return m_hasNumber; }
    const int &number() const { return m_number; }

    int m_criterion;
    int m_isPoi;
    CHBString m_data;
    int m_hasNumber;
    int m_number;
};

class CGNavDevDetailInfos {
public:
    explicit CGNavDevDetailInfos(int capacity);
    ~CGNavDevDetailInfos();
    int count() const { return m_count; }
    CGNavDevDetailInfo &at(int index) __asm__("FUN_08d97ed0");
    void append(const CGNavDevDetailInfo &detail) __asm__("FUN_08d8bb6c");
    void clear() __asm__("FUN_08d8b9c0");

private:
    int m_count;
    int m_4[7];
};

int navParseDetails(const CHBString &text, CHBString &name, CGNavDevDetailInfos &details) __asm__("FUN_08d8bb88");
int navParseGeoPos(const CHBString &text, CNavGeoPos &position) __asm__("FUN_08d8818c");
const char *navStateOfOperationName(int state) __asm__("FUN_08d88e2c");

class CGNavDevFunction {
public:
    int send() __asm__("FUN_08c6d43a");
    unsigned char errorCode() const { return error(); }

private:
    int error() const __asm__("FUN_080b40c0");
};

class CGNavDevRouteHandleValue {
public:
    short get() const __asm__("FUN_0809d2a8");

private:
    int m_0[1];
};

class CGNavDevKillRoute : public CGNavDevFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d70ccc");
    int prepare() __asm__("FUN_0819012c");
};

class CGNavDevCalculateRoute : public CGNavDevFunction {
public:
    void setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d70d24");
    int setOptions(unsigned short options) __asm__("FUN_08d70d7c");
    int prepare() __asm__("FUN_081906b0");
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[108];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevNewTrip : public CGNavDevFunction {
public:
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[131];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevStartGuidance : public CGNavDevFunction {
public:
    void setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d7271c");
    int prepare() __asm__("FUN_08193974");
    const CGNavDevRouteHandleValue &routeHandle() const { return m_routeHandle; }

private:
    int m_0[114];
    CGNavDevRouteHandleValue m_routeHandle;
};

class CGNavDevStopGuidance : public CGNavDevFunction {
public:
    int clear() __asm__("FUN_08c666fc");
    int prepare() __asm__("FUN_08c66730");
};

class CGNavDevByteValue {
public:
    unsigned char get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CGNavDevIntValue {
public:
    int get() const __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CGNavDevShortValue {
public:
    unsigned short get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d2a8");

    int m_0[6];
};

class CGNavDevDatabaseLanguages : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_08187ac8");
};

class CGNavDevDatabaseLanguage : public CGNavDevFunction {
public:
    int setFirst(unsigned char first) __asm__("FUN_08d77210");
    int setSecond(unsigned char second) __asm__("FUN_08d77250");
    int setVariant(unsigned short variant) __asm__("FUN_08d77290");
    const CGNavDevByteValue &first() const { return m_first; }
    const CGNavDevByteValue &second() const { return m_second; }
    const CGNavDevShortValue &variant() const { return m_variant; }
    const CGNavDevByteValue &loadStatus() const { return m_loadStatus; }

private:
    int m_0[106];
    CGNavDevByteValue m_first;
    CGNavDevByteValue m_second;
    CGNavDevShortValue m_variant;
    CGNavDevByteValue m_loadStatus;
};

class CGNavDevStatusValue {
public:
    short get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CGNavDevOperability : public CGNavDevFunction {
public:
    const CGNavDevStatusValue &status() const { return m_status; }

private:
    int m_0[106];
    CGNavDevStatusValue m_status;
};

class CGNavDevDiskStatus : public CGNavDevFunction {
public:
    const CGNavDevByteValue &status() const { return m_status; }

private:
    int m_0[106];
    CGNavDevByteValue m_status;
};

class CGNavDevDiskInsertStatus : public CGNavDevFunction {
public:
    const CGNavDevIntValue &status() const { return m_status; }

private:
    int m_0[106];
    CGNavDevIntValue m_status;
};

class CGNavDevSpeechLanguages : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_08195d40");
};

class CGNavDevSpeechLanguage : public CGNavDevFunction {
public:
    const CGNavDevByteValue &first() const { return m_first; }
    const CGNavDevByteValue &second() const { return m_second; }
    const CGNavDevShortValue &variant() const { return m_variant; }

private:
    int m_0[106];
    CGNavDevByteValue m_first;
    CGNavDevByteValue m_second;
    CGNavDevShortValue m_variant;
};

class CGNavDevSpeechSpeaker : public CGNavDevFunction {
public:
    int setSpeaker(unsigned char speaker) __asm__("FUN_08d78720");
    int prepare() __asm__("FUN_081965d0");
    int sendWithMode(int mode) __asm__("FUN_08c5ae20");
    const CGNavDevByteValue &speaker() const { return m_speaker; }
    const CGNavDevByteValue &loadStatus() const { return m_loadStatus; }

private:
    int m_0[106];
    CGNavDevByteValue m_speaker;
    CGNavDevByteValue m_loadStatus;
};

class CGNavDevTextValue {
public:
    int setValueString(const CHBString &text) __asm__("FUN_08c57c08");
    const CHBString &get() const __asm__("FUN_08c57118");

private:
    int m_0[8];
};

class CGNavDevFieldMask {
public:
    int isMarked(int index) const __asm__("FUN_0809b520");
    void mark(int index) __asm__("FUN_0809b566");

private:
    int m_0[19];
};

class CGNavDevNumberValue {
public:
    int get() const __asm__("FUN_0809d514");

private:
    int m_0[6];
};

class CGNavDevAngleValue {
public:
    int get() const __asm__("FUN_0809d630");

private:
    int m_0[6];
};

class CGNavDevSignedValue {
public:
    int get() const __asm__("FUN_0809e6ec");

private:
    int m_0[5];
};

class CGNavDevDistanceValue {
public:
    short get() const { return value(); }

private:
    int value() const __asm__("FUN_0809d3e4");

    int m_0[6];
};

class CGNavDevImportTours : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_081a6f80");
    const CGNavDevNumberValue &routeHandle() const { return m_routeHandle; }
    const CGNavDevTextValue &path() const { return m_path; }

private:
    int m_0[108];
    CGNavDevNumberValue m_routeHandle;
    CGNavDevTextValue m_path;
};

class CGNavDevManeuverDistanceStatus : public CGNavDevFunction {
public:
    const CGNavDevDistanceValue &distance() const { return m_distance; }
    const CGNavDevSignedValue &hasBarGraph() const { return m_hasBarGraph; }
    const CGNavDevByteValue &barGraph() const { return m_barGraph; }
    const CGNavDevAngleValue &longDistance() const { return m_longDistance; }

private:
    int m_0[106];
    CGNavDevDistanceValue m_distance;
    CGNavDevSignedValue m_hasBarGraph;
    CGNavDevByteValue m_barGraph;
    CGNavDevAngleValue m_longDistance;
};

class CGNavDevTripDestination : public CGNavDevFunction {
public:
    const CGNavDevByteValue &id() const { return m_id; }
    const CGNavDevAngleValue &flags() const { return m_flags; }
    const CGNavDevByteValue &softId() const { return m_softId; }
    const CGNavDevAngleValue &softFlags() const { return m_softFlags; }

private:
    int m_0[107];
    CGNavDevByteValue m_id;
    CGNavDevAngleValue m_flags;
    CGNavDevByteValue m_softId;
    CGNavDevAngleValue m_softFlags;
};

class CGNavDevTextStatus : public CGNavDevFunction {
public:
    const CGNavDevTextValue &text() const { return m_text; }

private:
    int m_0[106];
    CGNavDevTextValue m_text;
};

class CGNavDevAnnouncementTime : public CGNavDevFunction {
public:
    const CGNavDevAngleValue &maneuverTime() const { return m_maneuverTime; }
    const CGNavDevAngleValue &announcementTime() const { return m_announcementTime; }
    const CGNavDevAngleValue &distance() const { return m_distance; }
    const CGNavDevNumberValue &unit() const { return m_unit; }

private:
    int m_0[106];
    CGNavDevAngleValue m_maneuverTime;
    CGNavDevAngleValue m_announcementTime;
    CGNavDevAngleValue m_distance;
    CGNavDevNumberValue m_unit;
};

class CGNavDevDestinationDistance : public CGNavDevFunction {
public:
    const CGNavDevAngleValue &distance() const { return m_distance; }
    const CGNavDevAngleValue &airDistance() const { return m_airDistance; }
    const CGNavDevAngleValue &time() const { return m_time; }
    const CGNavDevByteValue &direction() const { return m_direction; }

private:
    int m_0[112];
    CGNavDevAngleValue m_distance;
    CGNavDevAngleValue m_airDistance;
    CGNavDevAngleValue m_time;
    CGNavDevByteValue m_direction;
};

class CGNavDevUnfulfilledOptions : public CGNavDevFunction {
public:
    const CGNavDevShortValue &routeHandle() const { return m_routeHandle; }
    const CGNavDevShortValue &options() const { return m_options; }

private:
    int m_0[106];
    CGNavDevShortValue m_routeHandle;
    CGNavDevShortValue m_options;
};

class CGNavDevRouteSummary : public CGNavDevFunction {
public:
    const unsigned char &count() const { return m_count; }
    int isValid(int record) { return getInt(m_valid, record); }
    unsigned short status(int record) { return getShort(m_status, record); }

private:
    struct Column {
        int m_0[8];
    };

    int getInt(const Column &column, int record) __asm__("FUN_08c626d8");
    int getShort(const Column &column, int record) __asm__("FUN_08c624e0");

    int m_0[108];
    unsigned char m_432[2];
    unsigned char m_count;
    int m_436;
    Column m_valid;
    Column m_status;
};

class CGNavDevTrackpointModeStatus : public CGNavDevFunction {
public:
    const CGNavDevIntValue &mode() const { return m_mode; }
    const CGNavDevNumberValue &parameter1() const { return m_parameter1; }
    const CGNavDevNumberValue &parameter2() const { return m_parameter2; }
    const CGNavDevNumberValue &parameter3() const { return m_parameter3; }

private:
    int m_0[106];
    CGNavDevIntValue m_mode;
    CGNavDevNumberValue m_parameter1;
    CGNavDevNumberValue m_parameter2;
    CGNavDevNumberValue m_parameter3;
};

class CGNavDevTrackpointClean : public CGNavDevFunction {
public:
    const CGNavDevNumberValue &count() const { return m_count; }

private:
    int m_0[143];
    CGNavDevNumberValue m_count;
};

class CGNavDevRecording : public CGNavDevFunction {
public:
    int setMode(unsigned char mode) __asm__("FUN_08d8e9e8");
    int prepare() __asm__("FUN_0819efac");
    const CGNavDevNumberValue &timestamp() const { return m_timestamp; }

private:
    int m_0[114];
    CGNavDevNumberValue m_timestamp;
};

class CGNavDevTrailMemory : public CGNavDevFunction {
public:
    int setStart(int start) __asm__("FUN_08d8e990");
    int prepare() __asm__("FUN_0819b3bc");
    const CGNavDevNumberValue &start() const { return m_start; }
    const CGNavDevNumberValue &end() const { return m_end; }
    const CGNavDevByteValue &usage() const { return m_usage; }
    const CGNavDevShortValue &trackpoints() const { return m_trackpoints; }
    const CGNavDevShortValue &freeTrackpoints() const { return m_freeTrackpoints; }
    const CGNavDevShortValue &maximumTrackpoints() const { return m_maximumTrackpoints; }

private:
    int m_0[114];
    CGNavDevNumberValue m_start;
    CGNavDevNumberValue m_end;
    CGNavDevByteValue m_usage;
    CGNavDevShortValue m_trackpoints;
    CGNavDevShortValue m_freeTrackpoints;
    CGNavDevShortValue m_maximumTrackpoints;
};

class CGNavDevBaseline : public CGNavDevFunction {
public:
    const CGNavDevAngleValue &distance() const { return m_distance; }
    const CGNavDevSignedValue &deviation() const { return m_deviation; }
    const CGNavDevByteValue &direction() const { return m_direction; }

private:
    int m_0[106];
    CGNavDevAngleValue m_distance;
    CGNavDevSignedValue m_deviation;
    CGNavDevByteValue m_direction;
};

class CGNavDevWaypointDirection : public CGNavDevFunction {
public:
    const CGNavDevByteValue &direction() const { return m_direction; }
    const CGNavDevByteValue &quality() const { return m_quality; }

private:
    int m_0[106];
    CGNavDevByteValue m_direction;
    CGNavDevByteValue m_quality;
};

class CGNavDevWaypointCreation : public CGNavDevFunction {
public:
    int prepare() __asm__("FUN_0819a86c");
};

class CGNavDevTrackpointOperatingMode : public CGNavDevFunction {
public:
    int setMode(int mode) __asm__("FUN_08d8e888");
    int setParameter1(int parameter) __asm__("FUN_08d8e8e0");
    int setParameter2(int parameter) __asm__("FUN_08d8e938");
    int prepare() __asm__("FUN_0819afa0");
    const CGNavDevIntValue &mode() const { return m_mode; }

private:
    int m_0[126];
    CGNavDevIntValue m_mode;
};

class CGNavDevVoiceRequest : public CGNavDevFunction {
public:
    const CGNavDevIntValue &flags() const { return m_flags; }

private:
    int m_0[106];
    CGNavDevIntValue m_flags;
};

class CGNavDevStreamValue {
public:
    const CHBMemoryStream &get() const __asm__("FUN_0809baa4");

private:
    int m_0[8];
};

class CGNavDevPositionAttributesStatus : public CGNavDevFunction {
public:
    const CGNavDevIntValue &country() const { return m_country; }
    const CGNavDevIntValue &roadClass() const { return m_roadClass; }
    const CGNavDevIntValue &roadType() const { return m_roadType; }
    const CGNavDevIntValue &speedLimit() const { return m_speedLimit; }
    const CGNavDevIntValue &speedUnit() const { return m_speedUnit; }
    const CGNavDevIntValue &drivingSide() const { return m_drivingSide; }
    const CGNavDevStreamValue &extensions() const { return m_extensions; }

private:
    int m_0[106];
    CGNavDevIntValue m_country;
    CGNavDevIntValue m_roadClass;
    CGNavDevIntValue m_roadType;
    CGNavDevIntValue m_speedLimit;
    CGNavDevIntValue m_speedUnit;
    CGNavDevIntValue m_drivingSide;
    CGNavDevStreamValue m_extensions;
};

class CGNavDevListFile : public CGNavDevFunction {
public:
    const CGNavDevTextValue &fileName() const { return m_fileName; }

private:
    int m_0[125];
    CGNavDevTextValue m_fileName;
};

class CGNavDevRouteCalculation : public CGNavDevFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08d93a4c");
    int setCount(int count) __asm__("FUN_08d93aa4");
    int setDistanceUnit(int unit) __asm__("FUN_08d93afc");
    int setTimeUnit(int unit) __asm__("FUN_08d93b54");
    int setKind(int kind) __asm__("FUN_08d93bac");
    int setCommand(int command) __asm__("FUN_08d93c04");
    int setOptions(int options) __asm__("FUN_08d93c5c");
    int prepare() __asm__("FUN_081a3b88");
};

class CGNavDevRouteDistanceStatus : public CGNavDevFunction {
public:
    const CGNavDevShortValue &routeHandle() const { return m_routeHandle; }
    const CGNavDevByteValue &segmentId() const { return m_segmentId; }
    const CGNavDevShortValue &number() const { return m_number; }
    const CGNavDevAngleValue &distance() const { return m_distance; }
    const CGNavDevAngleValue &distanceUnit() const { return m_distanceUnit; }
    const CGNavDevAngleValue &time() const { return m_time; }
    const CGNavDevAngleValue &finalDistance() const { return m_finalDistance; }
    const CGNavDevAngleValue &finalDistanceUnit() const { return m_finalDistanceUnit; }
    const CGNavDevAngleValue &finalTime() const { return m_finalTime; }

private:
    int m_0[106];
    CGNavDevShortValue m_routeHandle;
    CGNavDevByteValue m_segmentId;
    CGNavDevShortValue m_number;
    CGNavDevAngleValue m_distance;
    CGNavDevAngleValue m_distanceUnit;
    CGNavDevAngleValue m_time;
    CGNavDevAngleValue m_finalDistance;
    CGNavDevAngleValue m_finalDistanceUnit;
    CGNavDevAngleValue m_finalTime;
};

class CGNavDevIntersectionImage : public CGNavDevFunction {
public:
    int setMessageId(unsigned short messageId) __asm__("FUN_08d95040");
    int setCommand(unsigned char command) __asm__("FUN_08d95098");
    int setType(unsigned char type) __asm__("FUN_08d950f0");
    int setFlags(int flags) __asm__("FUN_08d95148");
    int setLongitude1(int longitude) __asm__("FUN_08d951a0");
    int setLatitude1(int latitude) __asm__("FUN_08d951f8");
    int setLongitude2(int longitude) __asm__("FUN_08d95250");
    int setLatitude2(int latitude) __asm__("FUN_08d952a8");
    int setLongitude3(int longitude) __asm__("FUN_08d95300");
    int setLatitude3(int latitude) __asm__("FUN_08d95358");
    int setLongitude4(int longitude) __asm__("FUN_08d953b0");
    int setLatitude4(int latitude) __asm__("FUN_08d95408");
    int prepare() __asm__("FUN_08199688");
    const CGNavDevShortValue &messageId() const { return m_messageId; }
    const CGNavDevStreamValue &description() const { return m_description; }

private:
    int m_0[108];
    CGNavDevShortValue m_messageId;
    int m_456[66];
    CGNavDevStreamValue m_description;
};

class CGNavDevAnnouncementStatus : public CGNavDevFunction {
public:
    const CGNavDevStreamValue &announcement() const { return m_announcement; }

private:
    int m_0[106];
    CGNavDevStreamValue m_announcement;
};

class CGNavDevManeuverIcon : public CGNavDevFunction {
public:
    const CGNavDevStreamValue &icon() const { return m_icon; }

private:
    int m_0[112];
    CGNavDevStreamValue m_icon;
};

class CGNavDevManeuverPosition : public CGNavDevFunction {
public:
    const CGNavDevShortValue &maneuverId() const { return m_maneuverId; }
    const CGNavDevNumberValue &distance() const { return m_distance; }
    const CGNavDevShortValue &vectorId() const { return m_vectorId; }
    const CGNavDevNumberValue &nextVectorId() const { return m_nextVectorId; }
    const CGNavDevByteValue &carPosition() const { return m_carPosition; }
    const CGNavDevByteValue &carDirection() const { return m_carDirection; }

private:
    int m_0[106];
    CGNavDevShortValue m_maneuverId;
    CGNavDevNumberValue m_distance;
    CGNavDevShortValue m_vectorId;
    CGNavDevNumberValue m_nextVectorId;
    CGNavDevByteValue m_carPosition;
    CGNavDevByteValue m_carDirection;
};

class CGNavDevVoiceAdvice : public CGNavDevFunction {
public:
    int setAdvice(unsigned char advice) __asm__("FUN_08d79fa8");
    int clear() __asm__("FUN_08196898");
    int prepare() __asm__("FUN_081968b0");
};

class CGNavDevGuidanceMode : public CGNavDevFunction {
public:
    int setMode(unsigned char mode) __asm__("FUN_08d79f68");
    int prepare() __asm__("FUN_081940f0");
    int sendWithMode(int mode) __asm__("FUN_08c5ae20");
};

class CGNavDevVoiceOutput : public CGNavDevFunction {
public:
    int setHandle(unsigned short handle) __asm__("FUN_08d7a000");
    int setCommand(unsigned short command) __asm__("FUN_08d7a058");
    int setUtterance(const CHBString &utterance) __asm__("FUN_08d7a0b0");
    int prepare() __asm__("FUN_081a6990");
    const CGNavDevRouteHandleValue &resultHandle() const { return m_resultHandle; }

private:
    int m_0[83];
    CGNavDevFieldMask m_fields;
    int m_198[6];
    CGNavDevShortValue m_handle;
    CGNavDevShortValue m_command;
    CGNavDevTextValue m_utterance;
    int m_200[4];
    CGNavDevRouteHandleValue m_resultHandle;
};

class CGNavDevTriggerCommand : public CGNavDevFunction {
public:
    int setCommand(unsigned short command) __asm__("FUN_08d9c808");
    int setParameter(unsigned short parameter) __asm__("FUN_08d9c860");
    int setText(const CHBString &text) __asm__("FUN_08d9c8b8");
    int prepare() __asm__("FUN_081a65f4");
    const CGNavDevRouteHandleValue &result() const { return m_result; }

private:
    int m_0[83];
    CGNavDevFieldMask m_fields;
    int m_198[6];
    CGNavDevShortValue m_command;
    CGNavDevShortValue m_parameter;
    CGNavDevTextValue m_text;
    int m_200[4];
    CGNavDevRouteHandleValue m_result;
};

class CGNavDevMetricSystem : public CGNavDevFunction {
public:
    const CGNavDevIntValue &metricSystem() const { return m_metricSystem; }

private:
    int m_0[106];
    CGNavDevIntValue m_metricSystem;
};

class CGNavDevNotifiedFunction {
};

class CGNavDevBestMatch : public CGNavDevFunction {
public:
    void removeSession(unsigned short senderHandle) __asm__("FUN_08c68c40");
};

class CGNavDevFunctions {
public:
    virtual void slot0();
    static int deviceId() __asm__("FUN_081a9684");
    const unsigned char &instance() const { return m_instance; }
    CGNavDevNotifiedFunction *find(unsigned short functionId) __asm__("FUN_08d89134");
    CGNavDevWaypointCreation *waypointCreation() __asm__("FUN_081a9144");
    CGNavDevTrackpointClean *trackpointClean() __asm__("FUN_081a915c");
    CGNavDevTrackpointOperatingMode *trackpointOperatingMode() __asm__("FUN_081a9174");
    CGNavDevTrailMemory *trailMemory() __asm__("FUN_081a918c");
    CGNavDevTrackpointModeStatus *trackpointMode() __asm__("FUN_081a9234");
    CGNavDevBaseline *baseline() __asm__("FUN_081a9264");
    CGNavDevWaypointDirection *waypointDirection() __asm__("FUN_081a927c");
    CGNavDevRecording *recording() __asm__("FUN_081a9324");
    CGNavDevFunction *trailStore() __asm__("FUN_081a933c");
    CGNavDevFunction *trailMetaInfo() __asm__("FUN_081a9354");
    CGNavDevFunction *trailVisibility() __asm__("FUN_081a936c");
    CGNavDevFunction *trailDelete() __asm__("FUN_081a9384");
    CGNavDevTriggerCommand *triggerCommand() __asm__("FUN_081a95ac");
    CGNavDevMetricSystem *metricSystem() __asm__("FUN_081a8aec");
    CGNavDevBestMatch *debugCommand() __asm__("FUN_081a93fc");
    CGNavDevBestMatch *bestMatch() __asm__("FUN_081a9054");
    CGNavDevBestMatch *bestMatchPlus() __asm__("FUN_081a906c");
    CGNavDevBestMatch *sections() __asm__("FUN_081a9414");
    CGNavDevRouteCalculation *routeCalculation() __asm__("FUN_081a94ec");
    CGNavDevRouteDistanceStatus *routeDistance() __asm__("FUN_081a9504");
    CGNavDevIntersectionImage *intersectionImage() __asm__("FUN_081a90b4");
    CGNavDevAnnouncementStatus *maneuverAnnouncement() __asm__("FUN_081a9084");
    CGNavDevManeuverPosition *maneuverPosition() __asm__("FUN_081a909c");
    CGNavDevListFile *listFile() __asm__("FUN_081a945c");
    CGNavDevPositionAttributesStatus *positionAttributes() __asm__("FUN_081a951c");
    CGNavDevVoiceAdvice *voiceAdvice() __asm__("FUN_081a8fdc");
    CGNavDevVoiceRequest *voiceRequest() __asm__("FUN_081a8ff4");
    CGNavDevGuidanceMode *guidanceMode() __asm__("FUN_081a8e44");
    CGNavDevVoiceOutput *voiceOutput() __asm__("FUN_081a95c4");
    CGNavDevDatabaseLanguages *databaseLanguages() __asm__("FUN_081a8a88");
    CGNavDevDatabaseLanguage *databaseLanguage() __asm__("FUN_081a8a9c");
    CGNavDevOperability *operability() __asm__("FUN_081a8b50");
    CGNavDevDiskStatus *diskStatus() __asm__("FUN_081a8b14");
    CGNavDevDiskInsertStatus *diskInsertStatus() __asm__("FUN_081a93cc");
    CGNavDevSpeechLanguages *speechLanguages() __asm__("FUN_081a8f7c");
    CGNavDevSpeechLanguage *speechLanguage() __asm__("FUN_081a8f94");
    CGNavDevSpeechSpeaker *speechSpeaker() __asm__("FUN_081a8fc4");
    CGNavDevNewTrip *newTrip() __asm__("FUN_081a8d08");
    CGNavDevKillRoute *killRoute() __asm__("FUN_081a8d30");
    CGNavDevCalculateRoute *calculateRoute() __asm__("FUN_081a8d58");
    CGNavDevStartGuidance *startGuidance() __asm__("FUN_081a8e14");
    CGNavDevStopGuidance *stopGuidance() __asm__("FUN_081a8e2c");
    CGNavDevImportTours *importTours() __asm__("FUN_081a95dc");
    CGNavDevManeuverDistanceStatus *maneuverDistance() __asm__("FUN_081a8e8c");
    CGNavDevTripDestination *tripDestination() __asm__("FUN_081a8dfc");
    CGNavDevTextStatus *currentStreet() __asm__("FUN_081a8ebc");
    CGNavDevTextStatus *turnToStreet() __asm__("FUN_081a8eec");
    CGNavDevTextStatus *nextTurnToStreet() __asm__("FUN_081a8f04");
    CGNavDevTextStatus *rerouteInformation() __asm__("FUN_081a90fc");
    CGNavDevAnnouncementStatus *maneuverList() __asm__("FUN_081a966c");
    CGNavDevManeuverIcon *maneuverIcon() __asm__("FUN_081a8f4c");
    CGNavDevAnnouncementTime *announcementTime() __asm__("FUN_081a8f64");
    CGNavDevDestinationDistance *destinationDistance() __asm__("FUN_081a8d94");
    CGNavDevUnfulfilledOptions *unfulfilledOptions() __asm__("FUN_081a9534");
    CGNavDevRouteSummary *routeSummary() __asm__("FUN_081a8d44");

private:
    int m_4[15];
    unsigned char m_instance;
};

class CGNavDevAvailableLanguage {
public:
    CGNavDevAvailableLanguage();
    ~CGNavDevAvailableLanguage();
    void get(char &first, char &second, unsigned short &variant) const __asm__("FUN_08e3c038");
    void get(char &first, char &second, unsigned short &variant, CHBString &name) const __asm__("FUN_08e3c31c");

private:
    int m_0[2];
};

class CGNavDevAvailableLanguages {
public:
    explicit CGNavDevAvailableLanguages(int capacity);
    ~CGNavDevAvailableLanguages();
    int count() const __asm__("FUN_08e3b7b8");
    const CGNavDevAvailableLanguage &at(int index) const __asm__("FUN_08e3b9d0");

private:
    int m_0[12];
};

class CGNavDevAvailableSpeaker {
public:
    const int &id() const { return m_id; }
    const CHBString &name() const { return m_name; }

private:
    int m_0;
    int m_id;
    int m_8[2];
    CHBString m_name;
};

class CGNavDevAvailableSpeakers {
public:
    explicit CGNavDevAvailableSpeakers(int capacity);
    ~CGNavDevAvailableSpeakers();
    int count() const __asm__("FUN_08e325fc");
    const CGNavDevAvailableSpeaker &at(int index) const __asm__("FUN_08e32d80");

private:
    int m_0[16];
};

class CGNavDevRouteDistance {
public:
    CGNavDevRouteDistance();
    CHBString toString() const __asm__("FUN_08339ee4");

    int m_routeHandle;
    int m_segmentId;
    int m_number;
    int m_distance;
    int m_distanceUnit;
    int m_time;
    int m_finalDistance;
    int m_finalDistanceUnit;
    int m_finalTime;
};

class CGNavDevPositionToManeuver {
public:
    CGNavDevPositionToManeuver();
    CHBString toString() const __asm__("FUN_0833a0c4");

    unsigned short m_maneuverId;
    int m_distance;
    unsigned short m_vectorId;
    int m_nextVectorId;
    unsigned char m_carPosition;
    unsigned char m_carDirection;
};

class CGNavDevPositionAttributes {
public:
    CGNavDevPositionAttributes();
    CHBString toString() const __asm__("FUN_0833c764");
    void setCountry(int country) __asm__("FUN_08d91a94");
    void setRoadClass(int roadClass) __asm__("FUN_08d91aa4");
    void setRoadType(int roadType) __asm__("FUN_08d91ab4");
    void setSpeedLimit(int speedLimit) __asm__("FUN_08d91ac4");
    void setSpeedUnit(int speedUnit) __asm__("FUN_08d91ad4");
    void setDrivingSide(int drivingSide) __asm__("FUN_08d91ae4");
    void setExtension(unsigned char extension) __asm__("FUN_08d91af4");

private:
    int m_0[7];
};

class CGNavDevPositionReport {
public:
    CGNavDevPositionReport();
    ~CGNavDevPositionReport();

    int m_0;
    unsigned short m_radius;
    int m_8;
    int m_longitude;
    int m_latitude;
    unsigned char m_heading;
    short m_speed;
};

class CGNavDevPositionRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void requestDescription();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual int position(CGNavDevPositionReport &report) const;
    virtual int description(CNavTripStart &location) const;

private:
    int m_4[46];
};

class CGNavDevListRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual int tryBestMatch(const unsigned char &id, const CNavTripStart &location);
    virtual int tryBestMatchPlus(int maximumHits, int startIndex, int count, unsigned char options, unsigned char method, int resultOptions, const CNavTripStart &location);
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual int detail(unsigned short handle, CNavTripStart &location, int isComplete) const;
    virtual int bestMatch(int handle, unsigned char &id, CNavTripStart &location, CGNavDevByteList &states, int isComplete) const;
    virtual int bestMatches(int senderHandle, int &maximumHits, int &startIndex, int &endIndex, int &totalCount, unsigned char &resultOptions, CNavTripStarts &locations, int isComplete) const;
    virtual int listInfo(CGNavDevTextList &texts) const;
    virtual int translatedList(CGNavDevTextList &texts) const;
    int valueListStatus(int &requestHandle, int &status, int &available, int &distance, CGNavDevTextList &infos) const __asm__("FUN_08e2f838");

private:
    int m_4[46];
};

class CGNavDevSpeechRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void requestSpeakers(unsigned char first, unsigned char second, unsigned short variant);
    virtual void slot6();
    virtual int languages(CGNavDevAvailableLanguages &languages) const;
    virtual int speakers(CGNavDevAvailableLanguage &language, CGNavDevAvailableSpeakers &speakers) const;

private:
    int m_4[45];
};

class CGNavDevDatabaseRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual int languages(CGNavDevAvailableLanguages &languages) const;
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual int debugAnswer(unsigned short handle, CHBString &answer, int isComplete) const;

private:
    int m_4[45];
};

class CGNavDevTrackpointFilter {
public:
    CGNavDevTrackpointFilter();
    ~CGNavDevTrackpointFilter();

private:
    int m_0[42];
};

class CGNavDevTrailName {
public:
    CGNavDevTrailName();
    ~CGNavDevTrailName();

private:
    int m_0[2];
};

class CGNavDevTrackpoint {
public:
    CGNavDevTrackpoint();
    ~CGNavDevTrackpoint();

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_id;
    int m_20;
    unsigned short m_24;
    int m_28;
};

class CGNavDevTrackpointRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void clean(int first, int last, int options, const CGNavDevTrackpointFilter &filter);
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual int waypoint(CGNavDevTrackpoint &trackpoint) const;
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual int latest(CGNavDevTrackpoint &trackpoint) const;

private:
    int m_4[46];
};

class CGNavDevTrailRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void store(const int &minimumTime, const int &maximumTime, const unsigned short &maximumNumber, const CGNavDevTrackpointFilter &filter, const CGNavDevTrailName &name, const CGSegmentId &segmentId);
    virtual void slot3();
    virtual void slot4();
    virtual void storeMetaInfo(const CGSegmentId &segmentId, const CHBMemoryStream &metaInfo);
    virtual void setVisibility(const CGSegmentId &segmentId, const int &visibility);
    virtual void remove(const CGSegmentId &segmentId);
    virtual int stored(CGSegmentId &segmentId) const;
    virtual int metaInfoStored(CGSegmentId &segmentId) const;
    virtual int visibilityChanged(CGSegmentId &segmentId) const;
    virtual int removed(CGSegmentId &segmentId) const;

private:
    int m_4[45];
};

class CNavSectionInfo;

class CNavSectionInfos {
public:
    CNavSectionInfos();
    ~CNavSectionInfos();
    int count() const __asm__("FUN_08e371b4");
    const CNavSectionInfo &at(int index) const __asm__("FUN_08e37648");

private:
    int m_0[56];
};

void extractSectionInfo(const CNavSectionInfo &info, const CGNavDevByteList &infoIds, CGRouteSegment &segment) __asm__("FUN_08d8c320");

class CNavManeuverElements;
class CNavSignposts;
struct CGNavDevLaneInfos;

class CGNavDevGuidanceRequests {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int signpost(unsigned short &messageId, CNavSignposts &signposts) const;
    virtual int laneDescription(unsigned char &descriptionId, unsigned char &maneuverId, CGNavDevLaneInfos &infos) const;

private:
    int m_4[46];
};

class CGNavDevRequests {
public:
    int nextManeuver(unsigned char &direction, unsigned char &angle, CNavManeuverElements &elements) const __asm__("FUN_08e2c060");
    int nextManeuverEx(unsigned char &direction, unsigned char &angle, CNavManeuverElements &elements) const __asm__("FUN_08e2c110");
    int changedTrip(int request, int &routeHandle, int isComplete) const __asm__("FUN_08e2be84");
    int changedTour(CGSegmentId &segmentId) const __asm__("FUN_08e2bfc4");
    int deletedTours(CGNavDevTextList &paths) const __asm__("FUN_08e2cc08");
    void newTrip(const CNavTripDefinition &definition, int options, const CNavTripStart &start) __asm__("FUN_08e2bc38");
    int routeChange(int &routeHandle, CGSegmentId &segmentId, int &changes) const __asm__("FUN_08e2bef8");
    int testTrip(int &command, CGNavDevTestTrip &trip) const __asm__("FUN_08e2c1c0");
    int unblockAll(unsigned short routeHandle) __asm__("FUN_08e2c4c4");
    int blockAhead(unsigned short routeHandle, int length) __asm__("FUN_08e2c588");
    int blockSegments(unsigned short routeHandle, int isBlocked, int flags, const CGSegmentId &from, const CGSegmentId &to) __asm__("FUN_08e2c360");
    int blockSegment(unsigned short routeHandle, int isBlocked, int flags, const CGSegmentId &segmentId) __asm__("FUN_08e2c468");
    int changeTrip(unsigned short routeHandle, unsigned char destination, const CHBString &node, const CGNavDevByteList &criteria, const CNavTripChange &change) __asm__("FUN_08e2c8bc");
    int deleteTours(const CGNavDevIntList &handles) __asm__("FUN_08e2c7d0");
    int getSections(int startIndex, int count, int detailLevel, const CGNavDevByteList &infoIds, const CGSegmentId &from, int options, const CGSegmentId &to) __asm__("FUN_08e2ca1c");
    int senderHandle(int &handle) const __asm__("FUN_08e2c274");
    int sections(int senderHandle, int &result, int &options, CNavSectionInfos &sections, int isComplete) const __asm__("FUN_08e2bdd0");
    void setTourVisibility(const CGSegmentId &segmentId, const int &visibility) __asm__("FUN_08e2bd08");

private:
    int m_0[47];
};

class CGNavDevCtrl;

class CGNavDevMonitor {
public:
    explicit CGNavDevMonitor(CGNavDevCtrl *controller);
    void start() __asm__("FUN_08da15a4");

private:
    int m_0[5];
};

class CGNavDevDevice {
public:
    CGNavDevDevice(CGNavDevMonitor *monitor, int options);
    CGNavDevFunctions *functions() const { return m_functions; }
    CGNavDevSpeechRequests &speech() { return m_speech; }
    CGNavDevListRequests &lists() { return m_lists; }
    CGNavDevPositionRequests &position() { return m_position; }
    CGNavDevRequests &requests() { return m_requests; }
    CGNavDevGuidanceRequests &guidance() { return m_guidance; }
    CGNavDevDatabaseRequests &database() { return m_database; }
    CGNavDevTrackpointRequests &trackpoints() { return m_trackpoints; }
    CGNavDevTrailRequests &trails() { return m_trails; }

private:
    CGNavDevFunctions *m_functions;
    CGNavDevSpeechRequests m_speech;
    CGNavDevListRequests m_lists;
    CGNavDevPositionRequests m_position;
    CGNavDevRequests m_requests;
    CGNavDevGuidanceRequests m_guidance;
    CGNavDevDatabaseRequests m_database;
    CGNavDevTrackpointRequests m_trackpoints;
    CGNavDevTrailRequests m_trails;
};

#endif
