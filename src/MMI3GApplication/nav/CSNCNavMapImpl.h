#ifndef CSNCNAVMAPIMPL_H
#define CSNCNAVMAPIMPL_H

#include "CHBMessageAddress.h"
#include "CHBTimer.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"

#pragma interface

enum { NO_THREAD = 32767 };

typedef int (*NavMapCallback)(int auftragsnummer, unsigned short id, int size, const void *data);

struct SMapCallbackPayload {
    int m_mask;
    int m_first;
    int m_second;
    NavMapCallback m_isiz;
    NavMapCallback m_iz;
};

struct SMapDistancePayload {
    int m_id;
};

struct SMapIntersectionPayload {
    int m_auftragsnummer;
    int m_id;
    int m_width;
    int m_height;
    int m_scale;
    int m_corners[8];
};

struct SMapRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SMapCallbackPayload m_callback;
        SMapDistancePayload m_distance;
        SMapIntersectionPayload m_intersection;
        int m_raw[258];
    };
};

struct SMapManeuver {
    int m_id;
    int m_values[10];
    int m_first;
    int m_second;
    int m_distance;
    int m_time;
};

struct SMapManeuverResult : public SNavCoreMessage {
    int m_error;
    int m_count;
    SMapManeuver m_maneuvers[1];
};

struct SMapIntersectionMessage {
    SMapIntersectionMessage();
    SMapIntersectionMessage(const SMapIntersectionMessage &other);
    ~SMapIntersectionMessage();

    int m_sequence;
    unsigned short m_funcId;
    int m_auftragsnummer;
    unsigned short m_id;
    CNavPayload m_data;
};

struct CNavMapEvent {
    int m_0[5];
    SMapIntersectionMessage m_message;
};

class CNavMapPoint {
public:
    virtual ~CNavMapPoint();

    int m_longitude;
    int m_latitude;
};

struct SNavMapCorners {
    CNavMapPoint m_points[4];
};

class CNavMapObject {
public:
    CNavMapObject();
    virtual ~CNavMapObject();

private:
    int m_4[4];
};

class CSNCNavMapStub {
public:
    CSNCNavMapStub();
    virtual ~CSNCNavMapStub();
    virtual void v2();
    virtual void v3();
    virtual void setManeuverAnnouncements(const CNavDataBuffer &data);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void distanceToManeuverResult(const CHBMessageAddress &client, const unsigned short &id, const int &first,
                                          const int &second, const int &third);
    virtual void intersectionZoomResult(const CHBMessageAddress &client, const unsigned short &id, const CNavPayload &data);
    virtual void intersectionResult(const CHBMessageAddress &client, const unsigned short &id, const CNavPayload &data);
    virtual void v12();
    virtual void v13();

private:
    int m_4[39];
};

class CNavMapRingReceiver {
public:
    CNavMapRingReceiver();
    virtual ~CNavMapRingReceiver();
    virtual void readRingSpeicher();

private:
    int m_4[3];
};

class CNavMapEventReceiver {
public:
    CNavMapEventReceiver();
    virtual ~CNavMapEventReceiver();
    virtual void processEvent(const CNavMapEvent &event);

private:
    int m_4[3];
};

class CNavMapTimerListener {
public:
    CNavMapTimerListener();
    virtual ~CNavMapTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

class CNavMapTimer : public CHBTimer {
public:
    CNavMapTimer(CNavMapTimerListener *listener);
    ~CNavMapTimer();
};

class CSNCNavMapImpl : public CNavMapObject,
                       public CSNCNavMapStub,
                       public CNavMapRingReceiver,
                       public CNavMapEventReceiver,
                       public CNavMapTimerListener {
public:
    CSNCNavMapImpl();
    virtual ~CSNCNavMapImpl();
    virtual void requestIZDistanceToManeuverId(const CHBMessageAddress &client, const unsigned short &id) __asm__("FUN_081e5250");
    virtual void requestIntersectionMap(const CHBMessageAddress &client, const unsigned short &id, const unsigned char &width,
                                        const unsigned char &height, const int &scale, const SNavMapCorners &corners) __asm__("FUN_081e5218");
    virtual void requestIntersectionZoom(const CHBMessageAddress &client, const unsigned short &id, const unsigned char &width,
                                         const unsigned char &height, const int &scale, const SNavMapCorners &corners) __asm__("FUN_081e51e0");
    virtual void readRingSpeicher() __asm__("FUN_081e4a68");
    virtual void processEvent(const CNavMapEvent &event) __asm__("FUN_081e4a8c");
    virtual void onTimer(const CNavTimerEvent &event) __asm__("FUN_081e4b50");

private:
    void sendIsMapCallBackFunctions() __asm__("FUN_081e45cc");
    static void registerNotification() __asm__("FUN_081e4b20");
    void requestIntersectionDescription(const CHBMessageAddress &client, const unsigned short &id, const unsigned char &width,
                                        const unsigned char &height, const int &scale, const SNavMapCorners &corners,
                                        int isZoom) __asm__("FUN_081e5004");
    void readRing() __asm__("FUN_081e4830");
    void readDistanceToManeuver(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e46a0");
    void readManeuverAnnouncements(const SNavCoreMessage *message) __asm__("FUN_081e46e0");
    void readPositionToManeuver(const SNavCoreMessage *message) __asm__("FUN_081e47d0");
    void readIntersectionZoomDescription(const CHBMessageAddress &client, const SMapIntersectionMessage &message) __asm__("FUN_081e4990");

    CNavMapTimer m_timer;
    int m_isRegistered;
    int m_maneuverId;
    CNavOrderVector m_auftragVector;
    CNavDataBuffer m_maneuverData;
};

extern CNavCoreRingSpeicher mapRingSpeicher __asm__("d_09a764c0");
extern unsigned short mapThreadId __asm__("d_09a32970");

void registerRingReceiver(CNavMapRingReceiver *receiver) __asm__("FUN_081e455c");
void unregisterRingReceiver(CNavMapRingReceiver *receiver) __asm__("FUN_081e4594");
void registerEventReceiver(CNavMapEventReceiver *receiver) __asm__("FUN_081e4578");
void unregisterEventReceiver(CNavMapEventReceiver *receiver) __asm__("FUN_081e45b0");
int hbThreadId() __asm__("FUN_08083014");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
