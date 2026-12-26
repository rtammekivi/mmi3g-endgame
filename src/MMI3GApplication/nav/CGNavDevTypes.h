#ifndef CGNAVDEVTYPES_H
#define CGNAVDEVTYPES_H

#pragma interface

#include "CGRouteSegment.h"
#include "CHBList.h"
#include "CHBTrace.h"
#include "CNavRoute.h"

CHBMemoryStream &operator>>(CHBMemoryStream &stream, CHBString &value) __asm__("FUN_0807809c");

const char *mostFunctionName(int functionId) __asm__("FUN_08d883f8");
const char *navResultName(int result) __asm__("FUN_08d89e18");
const char *navCriterionName(int criterion) __asm__("FUN_08d89d20");
const char *navMetricSystemName(int metricSystem) __asm__("FUN_08d89dc0");
const char *navWaypointErrorName(int error) __asm__("FUN_0833994c");
const char *navTrailVisibilityName(int visibility) __asm__("FUN_083399d8");
const char *navRecordingModeName(int mode) __asm__("FUN_08339998");
const char *navTrackpointModeName(int mode) __asm__("FUN_08339a18");

class CGNavDevSegmentId {
public:
    CGNavDevSegmentId();
    CHBString toString() const __asm__("FUN_08339810");
    void get(int &tile, int &segment, int &level, int &offset) const __asm__("FUN_08339894");

private:
    int m_0[4];
};

class CGNavDevWaypoint {
public:
    CGNavDevWaypoint();
    CHBString toString() const __asm__("FUN_08339344");
    void set(int v0, int v1, int v2, int v3, int v4, int v5, int v6) __asm__("FUN_08339390");

private:
    int m_0[7];
};

class CGNavDevTrackpointMode {
public:
    CGNavDevTrackpointMode(int mode, int parameter1, int parameter2, int parameter3);

private:
    int m_0[4];
};

class CGNavDevTrailMemoryUtilization {
public:
    CGNavDevTrailMemoryUtilization();
    void set(int start, int end, unsigned char usage, unsigned short trackpoints, unsigned short freeTrackpoints, unsigned short maximumTrackpoints) __asm__("FUN_083394ac");
    CHBString toString() const __asm__("FUN_0833944c");

private:
    int m_0[4];
};

class CGNavDevDistanceToBaseline {
public:
    CGNavDevDistanceToBaseline();
    ~CGNavDevDistanceToBaseline();
    CHBString toString() const __asm__("FUN_08339250");

    int m_distance;
    int m_deviation;
    unsigned char m_direction;
};

class CGNavDevDirectionToWaypoint {
public:
    CGNavDevDirectionToWaypoint();
    ~CGNavDevDirectionToWaypoint();
    CHBString toString() const __asm__("FUN_083391a8");

    unsigned char m_direction;
    unsigned char m_quality;
};

class CGNavDevSegments {
public:
    CGNavDevSegments();
    ~CGNavDevSegments();
    const int &count() const { return m_count; }
    CGRouteSegment &at(int index) __asm__("FUN_08162d44");
    const CGRouteSegment &at(int index) const __asm__("FUN_08132548");
    void append(const CGRouteSegment &segment) __asm__("FUN_08164530");
    void clear() __asm__("FUN_081640f4");
    void remove(int first, int last) __asm__("FUN_08d8d85c");

private:
    int m_count;
    int m_4[94];
};

class CGNavDevValue {
public:
    CGNavDevValue();
    ~CGNavDevValue();
    CHBString toString() const __asm__("FUN_0833cb38");
    const int &criterion() const { return m_criterion; }

    CHBString m_name;
    int m_isNavigable;
    int m_hasDetail;
    int m_count;
    int m_distance;
    int m_20;
    int m_criterion;
    int m_hasNumber;
    int m_number;
    CNavGeoPos m_position;
    CHBString m_44;
    CHBString m_town;
    int m_52;
    CHBString m_56;
    CHBString m_street;
    int m_64;
};

class CGNavDevValues {
public:
    CGNavDevValues();
    explicit CGNavDevValues(int capacity);
    ~CGNavDevValues();
    const int &count() const { return m_count; }
    const CGNavDevValue &at(int index) const __asm__("FUN_08132350");
    CGNavDevValue &at(int index) __asm__("FUN_081400d0");
    void clear() __asm__("FUN_085cd564");
    CGNavDevValues &operator=(const CGNavDevValues &other) __asm__("FUN_08101974");
    void append(const CGNavDevValue &value) __asm__("FUN_08140a98");

private:
    int m_count;
    int m_4[19];
};

class CGNavDevIntList {
public:
    CGNavDevIntList();
    ~CGNavDevIntList();
    const int &count() const { return m_count; }
    const int &at(int index) const __asm__("FUN_080d3950");
    int &at(int index) __asm__("FUN_0806baf8");
    int indexOf(const int &value) const __asm__("FUN_08073e94");
    CGNavDevIntList &operator=(const CGNavDevIntList &other) __asm__("FUN_080d6bd4");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevByteList {
public:
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    CGNavDevByteList();
    ~CGNavDevByteList();
    const int &count() const { return m_count; }
    CGNavDevByteList &operator=(const CGNavDevByteList &other) __asm__("FUN_08086194");
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");
    unsigned char &entry(int index) __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevTextList {
public:
    CGNavDevTextList();
    CGNavDevTextList(int capacity);
    ~CGNavDevTextList();
    const int &count() const { return m_count; }
    int size() const { return m_count; }
    void append(const CHBString &text) __asm__("FUN_08064d54");
    CHBString &at(int index) __asm__("FUN_080643b4");
    void remove(int first, int last) __asm__("FUN_080b4860");
    const CHBString &at(int index) const __asm__("FUN_0806c590");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevLane {
public:
    CGNavDevLane();
    CHBString toString() const __asm__("FUN_0833aaa0");

    unsigned char m_type;
    unsigned char m_direction1;
    int m_isRecommended1;
    unsigned char m_direction2;
    int m_isRecommended2;
    unsigned char m_direction3;
    int m_isRecommended3;
    unsigned char m_direction4;
    int m_isRecommended4;
    unsigned char m_direction5;
    int m_isRecommended5;
    unsigned char m_direction6;
    int m_isRecommended6;
    unsigned char m_status;
    unsigned char m_shape;
};

class CGNavDevLanes {
public:
    CGNavDevLanes();
    ~CGNavDevLanes();
    const int &count() const { return m_count; }
    const CGNavDevLane &at(int index) const __asm__("FUN_080c1678");
    void append(const CGNavDevLane &lane) __asm__("FUN_085cdd14");

private:
    int m_count;
    int m_4[15];
};

class CGNavDevLanguageCode {
public:
    CGNavDevLanguageCode();
    CHBString toString() const __asm__("FUN_0833a68c");
    int operator==(const CGNavDevLanguageCode &other) const __asm__("FUN_080fe394");

    char m_first;
    char m_second;
    unsigned short m_variant;
};

class CGNavDevVoice {
public:
    CGNavDevVoice(unsigned char id, const CHBString &name);
    CHBString toString() const __asm__("FUN_0833a7c0");
    const unsigned char &id() const { return m_id; }
    const int &isFemale() const { return m_isFemale; }

private:
    unsigned char m_id;
    CHBString m_name;
    int m_isFemale;
};

class CGNavDevVoices {
public:
    const int &count() const { return m_count; }
    CGNavDevVoice &at(int index) __asm__("FUN_08584e74");
    void append(const CGNavDevVoice &voice) __asm__("FUN_08d77c58");

private:
    int m_count;
    int m_4[5];
};

class CGNavDevSpeaker {
public:
    CGNavDevSpeaker(const CGNavDevLanguageCode &code, const CHBString &name);
    ~CGNavDevSpeaker();
    CHBString toString() const __asm__("FUN_0833a928");
    const CGNavDevLanguageCode &code() const { return m_code; }
    CGNavDevVoices &voices() { return m_voices; }

private:
    CGNavDevLanguageCode m_code;
    CHBString m_name;
    CGNavDevVoices m_voices;
};

class CGNavDevSpeakers {
public:
    CGNavDevSpeakers();
    const int &count() const { return m_count; }
    CGNavDevSpeaker &at(int index) __asm__("FUN_08585058");
    const CGNavDevSpeaker &at(int index) const __asm__("FUN_08584d20");
    void append(const CGNavDevSpeaker &speaker) __asm__("FUN_08d77ddc");
    void clear() __asm__("FUN_08d78598");

private:
    int m_count;
    int m_4[10];
};

class CGNavDevSignpost {
public:
    CGNavDevSignpost();
    ~CGNavDevSignpost();
    CGNavDevSignpost &operator=(const CGNavDevSignpost &other) __asm__("FUN_08341458");
    CHBString toString() const __asm__("FUN_083411ac");

private:
    int m_0[5];

public:
    unsigned short m_messageId;
};

class CGNavDevLocations {
public:
    ~CGNavDevLocations();
    const int &count() const { return m_count; }
    const CNavLocation &at(int index) const __asm__("FUN_083354fc");
    void append(const CNavLocation &location) __asm__("FUN_0814d244");

private:
    int m_count;
    int m_4[10];
};

class CGNavDevBestMatches {
public:
    CGNavDevBestMatches();
    CHBString toString() const __asm__("FUN_08335770");
    CGNavDevLocations &locations() { return m_locations; }
    const CGNavDevLocations &locations() const { return m_locations; }

    int m_senderHandle;
    int m_maximumHits;
    int m_startIndex;
    int m_endIndex;
    int m_totalCount;
    unsigned char m_resultOptions;
    CGNavDevLocations m_locations;
};

class CGNavDevValueListStatus {
public:
    CGNavDevValueListStatus();

    int m_requestHandle;
    int m_status;
    int m_available;
    int m_distance;
    CGNavDevTextList m_infos;
};

class CGNavDevIconStream {
public:
    CGNavDevIconStream();
    ~CGNavDevIconStream();
    const int &size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
    int m_20;
};

class CGNavDevVersionIds {
public:
    CGNavDevVersionIds();

    int m_routeTree;
    int m_routeGuidance;
    int m_audio;
    int m_disk;
    int m_control;
    int m_language;
    int m_roadDistance;
    int m_speechOutput;
    int m_waypoint;
    int m_speech;
    int m_lastDescriptor;
    int m_prepareRoute;
    int m_locationInput;
    int m_onOff;
    int m_intersection;
    int m_zipCode;
};

#endif
