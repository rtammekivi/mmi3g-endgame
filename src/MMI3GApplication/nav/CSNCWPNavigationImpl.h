#ifndef CSNCWPNAVIGATIONIMPL_H
#define CSNCWPNAVIGATIONIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTimer.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"

#pragma interface

struct SNavCoreText {
    int m_length;
    int m_count;
    int m_text[32];
};

struct SWPSimplePayload {
    int m_first;
};

struct SWPModePayload {
    int m_first;
    int m_second;
    int m_mode;
};

struct SWPDataPayload {
    int m_first;
    int m_second;
    int m_count;
    SNavCoreText m_trail;
};

struct SWPNavigationDataPayload {
    int m_first;
    int m_second;
    int m_count;
    int m_kind;
    SNavCoreText m_trail;
};

struct SWPRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_client;
    union {
        SWPSimplePayload m_simple;
        SWPModePayload m_mode;
        SWPDataPayload m_data;
        SWPNavigationDataPayload m_navigationData;
        int m_raw[298];
    };
};

struct SWPTrackpoint {
    int m_id;
    int m_longitude;
    int m_latitude;
    int m_altitude;
    int m_time;
    int m_kind;
    int m_flags;
};

struct SWPTrackpointResult : public SNavCoreMessage {
    int m_client;
    SWPTrackpoint m_trackpoint;
};

struct SWPTrackpointListResult : public SNavCoreMessage {
    int m_client;
    int m_state;
    int m_count;
    SWPTrackpoint m_trackpoints[32];
};

class CNavTrackpointText {
public:
    CNavTrackpointText();
    ~CNavTrackpointText();

private:
    int m_0[14];
};

class CNavTrackpoint {
public:
    CNavTrackpoint();
    ~CNavTrackpoint();
    void set(int id, int longitude, int latitude, int altitude, int time, unsigned short kind, int flags) __asm__("FUN_08e31048");
    void convert(CNavTrackpointText &text) const __asm__("FUN_08e313a4");

private:
    int m_0[8];
};

class CNavTrackpointList {
public:
    CNavTrackpointList(int count);
    ~CNavTrackpointList();
    CNavTrackpoint &operator[](int index) __asm__("FUN_08e30858");

private:
    int m_0[277];
};

class SWPTrackpointGuidance {
public:
    SWPTrackpointGuidance();
    ~SWPTrackpointGuidance();

    int m_first;
    int m_second;
    int m_third;
};

class SWPDistance {
public:
    SWPDistance();
    ~SWPDistance();

    int m_distance;
    int m_isValid;
    unsigned char m_unit;
};

class SWPDirection {
public:
    SWPDirection();
    ~SWPDirection();

    unsigned char m_direction;
    unsigned char m_isValid;
};

class SWPWaypointInfo {
public:
    SWPWaypointInfo();
    ~SWPWaypointInfo();

private:
    int m_0[9];
};

class SWPDistanceTime {
public:
    SWPDistanceTime();
    ~SWPDistanceTime();

    unsigned short m_distance;
    unsigned short m_unit;
    unsigned short m_hours;
    unsigned short m_minutes;
    unsigned char m_isValid;
};

class CSNCWPNavigationImpl;

class CWPNavigationObject {
public:
    CWPNavigationObject();
    virtual ~CWPNavigationObject();

private:
    int m_4[4];
};

class CNavRingReader {
public:
    CNavRingReader();
    virtual ~CNavRingReader();
    virtual void readRingSpeicher();
};

struct SWPCapabilitiesPayload {
    int m_kind;
};

struct SWPMMIRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_client;
    union {
        SWPCapabilitiesPayload m_capabilities;
        int m_raw[401];
    };
};

class CWPNavigationFromMMI : public CNavRingReader {
public:
    CWPNavigationFromMMI(CSNCWPNavigationImpl *impl);
    virtual ~CWPNavigationFromMMI();
    virtual void readRingSpeicher() __asm__("FUN_081f8688");
    void requestCapabilities(const CHBMessageAddress &client, const unsigned short &kind) __asm__("FUN_081f88b0");

private:
    int storeDataInRingspeicher(const void *data, unsigned size) __asm__("FUN_081f83bc");
    void forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                        unsigned request, const CHBString &name) __asm__("FUN_081f87e4");
    void readRing() __asm__("FUN_081f8560");
    void readWPDistanceTimeToWaypoint(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f84bc");
    void readWPCapabilities(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f8448");

    CSNCWPNavigationImpl *m_impl;
    CNavOrderVector m_auftragVector;
    int m_ringSize;
};

struct SWPDistanceTimePayload {
    int m_distance;
    int m_unit;
    int m_hours;
    int m_minutes;
    int m_isValid;
};

struct SWPDistanceTimeResult : public SNavCoreMessage {
    int m_client;
    SWPDistanceTimePayload m_payload;
};

class CWPNavigationTimerListener;

class CNavGuidanceTimer : public CHBTimer {
public:
    CNavGuidanceTimer(CWPNavigationTimerListener *listener);
    ~CNavGuidanceTimer();
};

class CWPNavigationReceiver {
public:
    CWPNavigationReceiver();
    virtual ~CWPNavigationReceiver();
    virtual void checkRingSpeicher() __asm__("FUN_081f7c4c");

private:
    int m_4[3];
};

class CWPNavigationTimerListener {
public:
    CWPNavigationTimerListener();
    virtual ~CWPNavigationTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

class CWPNavigationFromRGWP : public CWPNavigationReceiver, public CWPNavigationTimerListener {
public:
    CWPNavigationFromRGWP(CSNCWPNavigationImpl *impl);
    virtual ~CWPNavigationFromRGWP();
    virtual void onTimer(const CNavTimerEvent &event) __asm__("FUN_081f7c8c");

private:
    void traceEnter() __asm__("FUN_081f770c");
    void traceLeave() __asm__("FUN_081f7728");
    static void startNotification() __asm__("FUN_081f7c60");
    void checkMessages() __asm__("FUN_081f7b60");
    void readRing() __asm__("FUN_081f79b4");
    void readDistanceToNextWaypoint(const SNavCoreMessage *message) __asm__("FUN_081f7744");
    void readDistanceToBaseline(const SNavCoreMessage *message) __asm__("FUN_081f7798");
    void readDirectionToWaypoint(const SNavCoreMessage *message) __asm__("FUN_081f77ec");
    void readWaypointInfo(const SNavCoreMessage *message) __asm__("FUN_081f7838");
    void readNextWaypointInfo(const SNavCoreMessage *message) __asm__("FUN_081f7870");
    void readDistanceTimeToNextWaypoint(const SNavCoreMessage *message) __asm__("FUN_081f78a8");
    void readDistanceTimeToFinalWaypoint(const SNavCoreMessage *message) __asm__("FUN_081f7908");
    void readTrackpointGuidanceInfo(const SNavCoreMessage *message) __asm__("FUN_081f7968");

    CNavGuidanceTimer m_timer;
    CSNCWPNavigationImpl *m_impl;
};

class CSNCWPNavigationStub {
public:
    CSNCWPNavigationStub();
    virtual ~CSNCWPNavigationStub();
    virtual void v2();
    virtual void v3();
    virtual void setTrackpointGuidance(const SWPTrackpointGuidance &guidance);
    virtual void v5();
    virtual void setTrackpointLatest(const CNavTrackpointText &trackpoint);
    virtual void v7();
    virtual void v8();
    virtual void setDistanceToNextWaypoint(const SWPDistance &distance);
    virtual void setDistanceToBaseline(const SWPDistance &distance);
    virtual void setDirectionToWaypoint(const SWPDirection &direction);
    virtual void setWaypointInfo(const SWPWaypointInfo &info);
    virtual void setNextWaypointInfo(const SWPWaypointInfo &info);
    virtual void setDistanceTimeToNextWaypoint(const SWPDistanceTime &distanceTime);
    virtual void setDistanceTimeToFinalWaypoint(const SWPDistanceTime &distanceTime);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void trackpointDataGetResult(const CHBMessageAddress &client, const unsigned char &state, const CNavTrackpointList &trackpoints);
    virtual void wayPointCreateResult(const CHBMessageAddress &client, const CNavTrackpointText &trackpoint);
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void trackpointNavigationDataGetResult(const CHBMessageAddress &client, const int &state, const CNavTrackpointList &trackpoints);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail);
    virtual void v41();
    virtual void v42();

    void updateDistance(const unsigned short &distance)
    {
        m_distanceToNextWaypoint.m_distance = distance;
        setDistanceTimeToNextWaypoint(m_distanceToNextWaypoint);
    }
    void updateFinalDistance(const unsigned short &distance)
    {
        m_distanceToFinalWaypoint.m_distance = distance;
        setDistanceTimeToFinalWaypoint(m_distanceToFinalWaypoint);
    }
    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }

protected:
    int m_4[78];
    SWPDistanceTime m_distanceToNextWaypoint;
    SWPDistanceTime m_distanceToFinalWaypoint;
    int m_150[12];
};

class CSNCWPNavigationImpl : public CWPNavigationObject, public CSNCWPNavigationStub, public CNavRingReader {
public:
    CSNCWPNavigationImpl();
    virtual ~CSNCWPNavigationImpl();
    virtual void requestTrackpointDataGet(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count, const CHBString &trail) __asm__("FUN_081f71a0");
    virtual void requestWayPointCreate(const CHBMessageAddress &client) __asm__("FUN_081f70dc");
    virtual void requestTrackpointDataClean(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count, const CHBString &trail) __asm__("FUN_081f6fec");
    virtual void requestTrackpointSetOperatingMode(const CHBMessageAddress &client, const int &first, const int &second, const int &mode) __asm__("FUN_081f6f14");
    virtual void requestTrackpointMemoryUtilization(const CHBMessageAddress &client, const int &first) __asm__("FUN_081f6e4c");
    virtual void requestWayPointCleanAttribute(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &attribute) __asm__("FUN_081f6d70");
    virtual void requestTrackpointNavigationDataGet(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count, const int &kind, const CHBString &trail) __asm__("FUN_081f6c78");
    virtual void requestNextDistance(const unsigned short &distance) __asm__("FUN_081f5be8");
    virtual void requestFinalDistance(const unsigned short &distance) __asm__("FUN_081f5c1c");
    virtual void v11() __asm__("FUN_081f5c50");
    virtual void v12() __asm__("FUN_081f5c78");
    virtual void requestAddWaypoint(const CHBMessageAddress &client) __asm__("FUN_081f5ca0");
    virtual void requestKillTripSegment(const CHBMessageAddress &client) __asm__("FUN_081f5d2c");
    virtual void readRingSpeicher() __asm__("FUN_081f68d4");

private:
    int storeDataInRingspeicher(const void *data, unsigned size) __asm__("FUN_081f5dc4");
    void copyText(SNavCoreText *text, const CHBString &source) __asm__("FUN_081f5dac");
    void forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                        unsigned request, const CHBString &name) __asm__("FUN_081f6b90");
    void readNext(int isRestarted) __asm__("FUN_081f6960");
    void readRing() __asm__("FUN_081f6600");
    void readWPError(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5fc8");
    void readWPTrackpointDataGet(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f6248");
    void readWPTrackpointNavigationDataGet(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f613c");
    void readWPWayPointCreate(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f6400");
    void readWPTrackpointDataClean(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5e54");
    void readWPTrackpointSetOperatingMode(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5ea8");
    void readWPTrackpointMemoryUtilization(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5efc");
    void readWPWayPointCleanAttribute(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5f80");
    void readWPTrackpointUpdate(const SNavCoreMessage *message) __asm__("FUN_081f64b8");
    void readWPTrackInfo(const SNavCoreMessage *message) __asm__("FUN_081f6528");
    void readWPTrackpointLatest(const SNavCoreMessage *message) __asm__("FUN_081f6350");
    void readWPTrackpointMode(const SNavCoreMessage *message) __asm__("FUN_081f6590");

    CNavOrderVector m_auftragVector;
    int m_ringSize;
    CWPNavigationFromMMI m_fromMMI;
    CWPNavigationFromRGWP m_fromRGWP;
};

extern CNavCoreRingSpeicher ringSpeicher __asm__("d_09a76b78");
extern CNavCoreRingSpeicher ringSpeicherRGWP __asm__("d_09a76ca0");
extern CNavCoreRingSpeicher ringSpeicherMMI __asm__("d_09a76cc8");

#endif
