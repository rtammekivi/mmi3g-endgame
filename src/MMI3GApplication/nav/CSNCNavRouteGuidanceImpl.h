#ifndef CSNCNAVROUTEGUIDANCEIMPL_H
#define CSNCNAVROUTEGUIDANCEIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTimer.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"

#pragma interface

enum { MAX_SIGNPOSTS = 8 };

struct SManeuverDistance {
    SManeuverDistance();
    ~SManeuverDistance();

    int m_distance;
    int m_isValid;
    unsigned char m_unit;
};

struct SManeuverDescriptor {
    SManeuverDescriptor();
    ~SManeuverDescriptor();

    unsigned char m_type;
    CNavPayload m_data;
};

struct SManeuverTrigger {
    SManeuverTrigger();
    ~SManeuverTrigger();

    unsigned char m_type;
    unsigned char m_trigger;
};

struct SRouteSummaryTime {
    SRouteSummaryTime();
    ~SRouteSummaryTime();

    unsigned short m_route;
    unsigned short m_time;
    unsigned short m_4;
};

struct SRouteSummary {
    SRouteSummary();
    ~SRouteSummary();

    int m_0;
    int m_isValid;
    unsigned short m_route;
    unsigned short m_distance;
};

struct SSignpostDescription {
    SSignpostDescription();
    ~SSignpostDescription();

    unsigned short m_id;
    CNavPayload m_data;
};

struct SEstimatedTravelTime {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

struct SDistanceTime {
    SDistanceTime();
    ~SDistanceTime();

    short m_distance;
    short m_delay;
    short m_time;
    unsigned char m_unit;
};

struct SDistanceTimeEx {
    SDistanceTimeEx();
    ~SDistanceTimeEx();

    int m_distance;
    int m_delay;
    int m_time;
    unsigned char m_unit;
};

class CNavSignpost {
public:
    CNavSignpost(int capacity);
    ~CNavSignpost();
    int count() const __asm__("FUN_08e33564");
    int append(int type, int icon, int color, const CNavText &text) __asm__("FUN_08e33ae8");
    void clear() __asm__("FUN_08e338c8");

private:
    int m_0[22];
};

class CLaneDirectionList {
public:
    void resize(int count, const unsigned char &direction) __asm__("FUN_08066840");
    void append(const unsigned char &direction) __asm__("FUN_08066ae0");

private:
    int m_0[4];
};

struct CLaneEntry {
    CLaneEntry();
    ~CLaneEntry();

    int m_0;
    int m_type;
    int m_8;
    CLaneDirectionList m_directions;
    int m_marking;
};

class CLaneEntryList {
public:
    void append(const CLaneEntry &entry) __asm__("FUN_081ef9fc");

private:
    int m_0[10];
};

class CLaneListBase {
public:
    virtual ~CLaneListBase();
};

class CLaneList : public CLaneListBase, public CLaneEntryList {
public:
    ~CLaneList();
};

struct SLaneDescription {
    SLaneDescription();
    ~SLaneDescription();

    unsigned char m_type;
    unsigned char m_position;
    void append(const CLaneEntry &entry) { m_lanes.append(entry); }

    CLaneList m_lanes;
    int m_48;
};

struct SGuidanceHeader : public SNavCoreMessage {
    int m_error;
};

struct SGuidanceResult : public SNavCoreMessage {
    int m_error;
    int m_value;
};

struct SManeuverDescriptorResult : public SNavCoreMessage {
    int m_error;
    int m_available;
    unsigned char m_type;
    int m_count;
    char m_data[1];
};

struct SManeuverDescriptorAudiD3Result : public SNavCoreMessage {
    int m_error;
    int m_type;
    int m_size;
    char m_data[1];
};

struct SRouteSummaryResult : public SNavCoreMessage {
    int m_error;
    unsigned m_summary;
};

struct SEstimatedTravelTimeResult : public SNavCoreMessage {
    int m_error;
    SEstimatedTravelTime m_time;
};

struct SGuidanceTextResult : public SNavCoreMessage {
    int m_error;
    int m_count;
    char m_text[1];
};

struct SSignpostResult : public SNavCoreMessage {
    int m_error;
    int m_remaining;
    int m_type;
    int m_icon;
    int m_color;
    char m_text[1];
};

struct SSignpostDescriptionResult : public SNavCoreMessage {
    int m_error;
    int m_id;
    int m_size;
    char m_data[1];
};

struct SLane {
    unsigned char m_type;
    unsigned char m_marking;
    unsigned char m_directions[6];
};

struct SLaneResult {
    int m_type;
    int m_position;
    int m_count;
    SLane m_lanes[33];
};

struct SLaneDescriptionResult : public SNavCoreMessage {
    int m_error;
    SLaneResult m_result;
};

struct SDistanceTimeResult : public SNavCoreMessage {
    int m_error;
    int m_handle;
    int m_distance;
    int m_delay;
    int m_time;
    int m_unit;
};

struct SDistanceTimeData {
    int m_0;
    int m_distance;
    int m_delay;
    int m_time;
    int m_unit;
};

struct SDistanceTimeToDestinationResult : public SNavCoreMessage {
    int m_error;
    int m_handle;
    int m_kind;
    SDistanceTimeData m_data;
};

struct SDistanceTimePayload {
    int m_address;
    int m_handle;
    int m_kind;
};

struct SDistanceTimeRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    SDistanceTimePayload m_request;
};

class CGuidanceTimerListener;

class CGuidanceTimer : public CHBTimer {
public:
    CGuidanceTimer(CGuidanceTimerListener *listener);
    ~CGuidanceTimer();
};

class CGuidanceObject {
public:
    CGuidanceObject();
    virtual ~CGuidanceObject();

private:
    int m_4[4];
};

class CGuidanceEventReceiver {
public:
    CGuidanceEventReceiver();
    virtual ~CGuidanceEventReceiver();
    virtual void checkRingSpeicher();

private:
    int m_4[3];
};

class CGuidanceTimerListener {
public:
    CGuidanceTimerListener();
    virtual ~CGuidanceTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

class CGuidanceRingReader {
public:
    CGuidanceRingReader();
    virtual ~CGuidanceRingReader();
    virtual void readRingSpeicher();
};

class CSNCNavRouteGuidanceStub {
public:
    CSNCNavRouteGuidanceStub();
    virtual ~CSNCNavRouteGuidanceStub();
    virtual void v2();
    virtual void v3();
    virtual void setDistanceToNextManeuver(const SManeuverDistance &distance) __asm__("FUN_08e51dbc");
    virtual void setCurrentPositionInfo(const CHBString &text) __asm__("FUN_08e51d90");
    virtual void setNextPositionInfo(const CHBString &text) __asm__("FUN_08e51d64");
    virtual void setTurnToInfo(const CHBString &text) __asm__("FUN_08e51d34");
    virtual void setNextTurnToInfo(const CHBString &text) __asm__("FUN_08e51d04");
    virtual void setNextManeuverDescriptor(const CNavDataBuffer &data) __asm__("FUN_08e51cd4");
    virtual void setNextManeuverHeader(const CNavDataBuffer &data) __asm__("FUN_08e51ca4");
    virtual void setNextManeuverDescriptorAudiD3(const SManeuverDescriptor &descriptor) __asm__("FUN_08e51c74");
    virtual void setNextManeuverTrigger(const SManeuverTrigger &trigger) __asm__("FUN_08e51c44");
    virtual void setSignpost(const CNavSignpost &signpost) __asm__("FUN_08e51c14");
    virtual void setLaneDescription(const SLaneDescription &lanes) __asm__("FUN_08e51be4");
    virtual void setGuidedRoute(unsigned short route) __asm__("FUN_08e51ba8");
    virtual void setGuidanceStatus(unsigned char status) __asm__("FUN_08e51b6c");
    virtual void setGuidanceActive(int isActive) __asm__("FUN_08e51b30");
    virtual void setGuidanceMode(unsigned char mode) __asm__("FUN_08e51af4");
    virtual void setRouteSummaryTime(const SRouteSummaryTime &summary) __asm__("FUN_08e51ac4");
    virtual void setRouteSummary(const SRouteSummary &summary) __asm__("FUN_08e51a94");
    virtual void setSignpostDescription(const SSignpostDescription &description) __asm__("FUN_08e51a64");
    virtual void setRerouteInformation(const CHBString &text) __asm__("FUN_08e51a34");
    virtual void setEstimatedTravelTime(const SEstimatedTravelTime &time) __asm__("FUN_08e51a04");
    virtual void setManeuverDescriptionList(const CNavPayload &data) __asm__("FUN_08e519d4");
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void distanceTimeToNextDestinationResult(const CHBMessageAddress &client, const unsigned short &handle,
                                                     const SDistanceTime &time) __asm__("FUN_08e5120c");
    virtual void distanceTimeToFinalDestinationResult(const CHBMessageAddress &client, const unsigned short &handle,
                                                      const SDistanceTime &time) __asm__("FUN_08e5113c");
    virtual void distanceTimeToDestinationResult(const CHBMessageAddress &client, const unsigned short &handle,
                                                 const unsigned char &kind, const SDistanceTime &time) __asm__("FUN_08e51060");
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code,
                           const int &detail) __asm__("FUN_08e50f8c");
    virtual void distanceTimeToNextDestinationExResult(const CHBMessageAddress &client, const unsigned short &handle,
                                                       const SDistanceTimeEx &time) __asm__("FUN_08e50ebc");
    virtual void v34();
    virtual void v35();
    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }
    void notify(unsigned id) __asm__("FUN_08e512dc");

protected:
    SManeuverDescriptor &descriptor() { return m_descriptor; }
    SEstimatedTravelTime &estimatedTravelTime() { return m_estimatedTravelTime; }

    int m_4[45];
    SManeuverDescriptor m_descriptor;
    int m_212[36];
    unsigned short m_guidedRoute;
    int m_360[14];
    SEstimatedTravelTime m_estimatedTravelTime;
    int m_432[27];
};

class CSNCNavRouteGuidanceImpl;

class CNavRouteGuidanceDTIInfo : public CGuidanceRingReader {
public:
    CNavRouteGuidanceDTIInfo(CSNCNavRouteGuidanceImpl *impl);
    virtual ~CNavRouteGuidanceDTIInfo();
    virtual void readRingSpeicher();

    void setNotification(int isStopped) __asm__("FUN_081f0300");
    void readRing() __asm__("FUN_081f0180");
    int encodeDistance(int value) __asm__("FUN_081eff94");
    void readDTI_DistanceTimeToNextDestinationEx(const SNavCoreMessage *message) __asm__("FUN_081efeac");
    void readDTI_DistanceTimeToDestination(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081effd8");
    void readDTI_DistanceTimeToFinalDestination(const SNavCoreMessage *message) __asm__("FUN_081f0070");
    void readDTI_DistanceTimeToNextDestination(const SNavCoreMessage *message) __asm__("FUN_081f00f8");

    CSNCNavRouteGuidanceImpl *m_impl;
    int m_channel;
    unsigned short m_nextHandle;
    SDistanceTimeEx m_nextEx;
    SDistanceTime m_next;
    unsigned short m_finalHandle;
    SDistanceTime m_final;
    CHBMessageAddress m_client;
    unsigned short m_handle;
};

class CNavRouteGuidanceTextInfo : public CGuidanceRingReader {
public:
    CNavRouteGuidanceTextInfo(CSNCNavRouteGuidanceImpl *impl);
    virtual ~CNavRouteGuidanceTextInfo();
    virtual void readRingSpeicher();

private:
    void readRing() __asm__("FUN_081efb18");
    const char *RG_StrToMOST(int count, const char *text) __asm__("FUN_081ef274");
    void readRG_NextPositionInfo(const SNavCoreMessage *message) __asm__("FUN_081ef330");
    void readRG_NextTurnToInfo(const SNavCoreMessage *message) __asm__("FUN_081ef3c0");
    void readRG_TurnToInfo(const SNavCoreMessage *message) __asm__("FUN_081ef450");
    void readRG_CurrentPositionInfo(const SNavCoreMessage *message) __asm__("FUN_081ef4e0");
    void readRG_Signpost(const SNavCoreMessage *message) __asm__("FUN_081ef570");
    void readRG_SignpostDescription(const SNavCoreMessage *message) __asm__("FUN_081ef618");
    void readRG_RerouteInformation(const SNavCoreMessage *message) __asm__("FUN_081ef2e8");
    void readLR_LaneDescription(const SNavCoreMessage *message) __asm__("FUN_081efa18");
    void readRG_ManeuverDescriptionList(const SNavCoreMessage *message) __asm__("FUN_081ef690");

    CSNCNavRouteGuidanceImpl *m_impl;
    int m_channel;
    CHBString m_text;
    CNavSignpost m_signpost;
};

class CSNCNavRouteGuidanceImpl : public CGuidanceObject,
                                 public CSNCNavRouteGuidanceStub,
                                 public CGuidanceEventReceiver,
                                 public CGuidanceTimerListener,
                                 public CGuidanceRingReader {
public:
    CSNCNavRouteGuidanceImpl();
    virtual ~CSNCNavRouteGuidanceImpl();
    virtual void requestDTI_DistanceTimeToNextDestination(const CHBMessageAddress &client,
                                                          const unsigned short &handle) __asm__("FUN_081edef8");
    virtual void requestDTI_DistanceTimeToFinalDestination(const CHBMessageAddress &client,
                                                           const unsigned short &handle) __asm__("FUN_081edf60");
    virtual void requestDTI_DistanceTimeToDestination(const CHBMessageAddress &client, const unsigned short &handle,
                                                      const unsigned char &kind) __asm__("FUN_081eedbc");
    virtual void requestDTI_DistanceTimeToNextDestinationEx(const CHBMessageAddress &client,
                                                            const unsigned short &handle) __asm__("FUN_081ede90");
    virtual void checkRingSpeicher() __asm__("FUN_081ee68c");
    virtual void onTimer(const CNavTimerEvent &event) __asm__("FUN_081ee6b0");
    virtual void readRingSpeicher() __asm__("FUN_081ee6f4");
    int takeOrder(CHBMessageAddress &client, int auftragsnummer) { return m_auftragVector.take(client, auftragsnummer); }

private:
    static void startNotification() __asm__("FUN_081ee6c4");
    void checkMessages() __asm__("FUN_081ee570");
    void readRing() __asm__("FUN_081ee384");
    void readRG_GuidanceActive(const SNavCoreMessage *message) __asm__("FUN_081edfbc");
    void readRG_GuidanceMode(const SNavCoreMessage *message) __asm__("FUN_081ee014");
    void readRG_GuidedRoute(const SNavCoreMessage *message) __asm__("FUN_081ee030");
    void readRG_GuidanceStatus(const SNavCoreMessage *message) __asm__("FUN_081ee04a");
    void readRG_DistanceToNextManeuver(const SNavCoreMessage *message) __asm__("FUN_081ee068");
    void readRG_NextManeuverTrigger(const SNavCoreMessage *message) __asm__("FUN_081ee0bc");
    void readRG_EstimatedTravelTime(const SNavCoreMessage *message) __asm__("FUN_081ee110");
    void readRG_NextManeuverDescriptor(const SNavCoreMessage *message) __asm__("FUN_081ee144");
    void readRG_NextManeuverDescriptorAudiD3(const SNavCoreMessage *message) __asm__("FUN_081ee26c");
    void readRoute_RouteSummary(const SNavCoreMessage *message) __asm__("FUN_081ee2d4");

    CGuidanceTimer m_timer;
    CNavOrderVector m_auftragVector;
    CNavDataBuffer m_data;
    CNavRouteGuidanceDTIInfo m_dti;
    CNavRouteGuidanceTextInfo m_textInfo;
    int m_isTriggerPending;
};

extern CNavCoreRingSpeicher guidanceRingSpeicher __asm__("d_09a76858");
extern CNavCoreRingSpeicher guidanceTextRingSpeicher __asm__("d_09a7688c");
extern CNavCoreRingSpeicher guidanceDTIRingSpeicher __asm__("d_09a768f0");
extern unsigned short guidanceThreadId __asm__("d_09a3298a");

void registerGuidanceReceiver(CGuidanceEventReceiver *receiver) __asm__("FUN_081ede4c");
void unregisterGuidanceReceiver(CGuidanceEventReceiver *receiver) __asm__("FUN_081ede68");
int hbThreadId() __asm__("FUN_08083014");

#endif
