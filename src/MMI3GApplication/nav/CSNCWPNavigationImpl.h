#ifndef CSNCWPNAVIGATIONIMPL_H
#define CSNCWPNAVIGATIONIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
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

class CSNCWPNavigationImpl;

class CWPNavigationFromMMI {
public:
    CWPNavigationFromMMI(CSNCWPNavigationImpl *impl);

private:
    int m_0[11];
};

class CWPNavigationFromRGWP {
public:
    CWPNavigationFromRGWP(CSNCWPNavigationImpl *impl);

private:
    int m_0[17];
};

class CWPNavigationObject {
public:
    CWPNavigationObject();
    virtual ~CWPNavigationObject();

private:
    int m_4[4];
};

class CSNCWPNavigationStub {
public:
    CSNCWPNavigationStub();
    virtual ~CSNCWPNavigationStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void setTrackpointLatest(const CNavTrackpointText &trackpoint);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void setDistance(const unsigned short &value);
    virtual void setMode(const unsigned short &value);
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
        m_distance = distance;
        setDistance(m_distance);
    }
    void updateMode(const unsigned short &mode)
    {
        m_mode = mode;
        setMode(m_mode);
    }
    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }

protected:
    int m_4[78];
    unsigned short m_distance;
    unsigned short m_13e[4];
    unsigned short m_mode;
    int m_148[14];
};

class CNavRingReader {
public:
    CNavRingReader();
    virtual ~CNavRingReader();
    virtual void readRingSpeicher();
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
    virtual void requestDistance(const unsigned short &distance) __asm__("FUN_081f5be8");
    virtual void requestMode(const unsigned short &mode) __asm__("FUN_081f5c1c");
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

#endif
