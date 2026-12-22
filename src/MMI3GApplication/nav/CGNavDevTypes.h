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

private:
    int m_count;
    int m_4[94];
};

class CGNavDevValue {
public:
    CHBString toString() const __asm__("FUN_0833cb38");
    const int &criterion() const { return m_criterion; }

    CHBString m_name;
    int m_isNavigable;
    int m_hasDetail;
    int m_12[3];
    int m_criterion;
};

class CGNavDevValues {
public:
    CGNavDevValues();
    ~CGNavDevValues();
    const int &count() const { return m_count; }
    const CGNavDevValue &at(int index) const __asm__("FUN_08132350");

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
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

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
    const CHBString &at(int index) const __asm__("FUN_0806c590");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevLane {
public:
    CHBString toString() const __asm__("FUN_0833aaa0");
};

class CGNavDevLanes {
public:
    CGNavDevLanes();
    ~CGNavDevLanes();
    const int &count() const { return m_count; }
    const CGNavDevLane &at(int index) const __asm__("FUN_080c1678");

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
    CHBString toString() const __asm__("FUN_083411ac");

private:
    int m_0[6];
};

class CGNavDevLocations {
public:
    ~CGNavDevLocations();
    const int &count() const { return m_count; }
    const CNavLocation &at(int index) const __asm__("FUN_083354fc");

private:
    int m_count;
    int m_4[10];
};

class CGNavDevBestMatches {
public:
    CGNavDevBestMatches();
    CHBString toString() const __asm__("FUN_08335770");
    const CGNavDevLocations &locations() const { return m_locations; }

private:
    int m_0[6];
    CGNavDevLocations m_locations;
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
