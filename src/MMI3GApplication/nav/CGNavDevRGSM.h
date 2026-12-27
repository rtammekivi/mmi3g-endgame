#ifndef CGNAVDEVRGSM_H
#define CGNAVDEVRGSM_H

#pragma interface

#include "CGNavDevCommand.h"
#include "CGNavDevStateMachines.h"

class CGNavDevCommandListener {
public:
    virtual void onDetailGet() = 0;
    virtual void onDetailGetError() = 0;
    virtual void onDetailGetDone() = 0;
};

class CGNavDevDetailGet : public CGNavDevCommand {
public:
    CGNavDevDetailGet();
    explicit CGNavDevDetailGet(CGNavDevCommandListener *listener);
    CGNavDevDetailGet &operator=(const CGNavDevDetailGet &other) __asm__("FUN_08d98288");
    virtual void execute(CGNavDevMachine *machine) __asm__("FUN_08d8e39c");
    virtual int processMessage(const CGNavDevMessage &message) __asm__("FUN_08d8e484");
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle) __asm__("FUN_08d8e38a");
    virtual void abort();
    virtual CHBString toString() const __asm__("FUN_08d8e32c");
    virtual ~CGNavDevDetailGet();
    virtual void setLocation(const CNavLocation &location) __asm__("FUN_08d8e354");
    virtual CNavLocation location() const __asm__("FUN_08d8e6d0");
    virtual void notify();

private:
    CGNavDevMachine *m_machine;
    CGNavDevCommandListener *m_listener;
    CNavLocation m_location;
    CNavLocation m_result;
    int m_requestHandle;

public:
    int m_isActive;
};

class CGNavDevLaneDirections {
public:
    int count() const { return m_count; }
    const signed char &at(int index) const __asm__("FUN_08085ec0");
    unsigned char &at(int index) __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_4[3];
};

struct CGNavDevLaneInfo {
    int m_0;
    int m_type;
    int m_8;
    CGNavDevLaneDirections m_directions;
    unsigned m_flags;
};

class CGNavDevLaneInfoList {
public:
    int count() const { return m_count; }
    const CGNavDevLaneInfo &at(int index) const __asm__("FUN_08d76488");
    CGNavDevLaneInfo &at(int index) __asm__("FUN_08d74858");

private:
    int m_count;
    int m_4[10];
};

struct CGNavDevLaneInfos {
    CGNavDevLaneInfos();
    ~CGNavDevLaneInfos();

    int m_0;
    CGNavDevLaneInfoList m_lanes;
};

class CGNavDevRGSM : public CGNavDevMachine, public CGNavDevCommandListener {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_STOPPING_ROUTE,
        STATE_KILLING_ROUTE,
        STATE_GETTING_START_DETAILS,
        STATE_CREATING_TRIP,
        STATE_STARTING_GUIDANCE,
        STATE_GUIDANCE_RUNNING,
        STATE_STOPPING_GUIDANCE,
        STATE_GUIDANCE_STOPPED,
        STATE_CALCULATING
    };
    enum GuidanceState {
        GUIDANCE_INACTIVE,
        GUIDANCE_CALCULATING,
        GUIDANCE_ACTIVE,
        GUIDANCE_STOPPED,
        GUIDANCE_PLANNING,
        GUIDANCE_PLANNED,
        GUIDANCE_FAILED,
        GUIDANCE_PLANNING_FAILED
    };

    explicit CGNavDevRGSM(CGNavDevCtrl *controller);
    CGNavDevRGSM(const CHBString &name, CGNavDevCtrl *controller);
    virtual void onConnected();
    virtual void processEvent(const CGNavDevEvent &event) __asm__("FUN_08d7325c");
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d74b48");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d74050");
    virtual CHBString stateText() const __asm__("FUN_08d73f6c");
    virtual ~CGNavDevRGSM();
    virtual void reset() __asm__("FUN_08d73134");
    virtual void startGuidance(const CNavRoute &route) __asm__("FUN_08d72784");
    virtual void stopGuidance() __asm__("FUN_08d728a8");
    virtual void restartGuidance(const int &routeHandle) __asm__("FUN_08d72a5c");
    virtual void restartGuidanceAfterReboot(const CNavRoute &route, const int &routeHandle) __asm__("FUN_08d72930");
    virtual void setStartPosition(const CNavLocation &location) __asm__("FUN_08d72ae8");
    virtual void clearStartPosition();
    virtual void calculate(const CNavRoute &route, const int &isExclusive, const unsigned short &options);
    virtual void startCalculatedGuidance(const int &routeHandle);
    virtual void removeWay(const int &routeHandle);
    virtual void removeAllWays(const int &routeHandle);
    virtual void setBlock(int length) __asm__("FUN_08d72bcc");
    virtual void setBlock(const CGSegmentId &from, const CGSegmentId &to, const int &flags) __asm__("FUN_08d72c3c");
    virtual void clearBlock() __asm__("FUN_08d72d18");
    virtual void clearBlock(const CGSegmentId &segmentId) __asm__("FUN_08d72d80");
    virtual void clearRoute();
    virtual void deleteTours(const CGNavDevIntList &handles) __asm__("FUN_08d72e40");
    virtual void setTourVisibility(const CGNavDevSegmentId &segmentId, const unsigned &visibility) __asm__("FUN_08d72ecc");
    virtual void importTours() __asm__("FUN_08d72fb0");
    virtual void changeRouteOptions(const int &routeHandle, const unsigned char &destination, const CHBString &node, const CNavRouteOption &options) __asm__("FUN_08d764c0");
    virtual void onDetailGet() __asm__("FUN_08d743c8");
    virtual void onDetailGetError() __asm__("FUN_08d732e0");
    virtual void onDetailGetDone();
    virtual void onRouteGuidanceStopped() __asm__("FUN_08d74890");
    virtual void requestNewTrip(const CNavRoute &route) __asm__("FUN_08d77000");
    virtual void requestStartGuidance() __asm__("FUN_08d73458");
    virtual void requestStopGuidance() __asm__("FUN_08d73524");
    virtual void requestKillRoute() __asm__("FUN_08d735d8");
    virtual void requestDetails() __asm__("FUN_08d73698");
    virtual void requestBlock(int length) __asm__("FUN_08d73758");
    virtual void requestBlock(const CGSegmentId &from, const CGSegmentId &to, const int &flags) __asm__("FUN_08d7386c");
    virtual void requestUnblock(const CGSegmentId &segmentId, const int &flags) __asm__("FUN_08d73998");
    virtual void updateLanes(const CGNavDevLaneInfos &infos) __asm__("FUN_08d76664");
    virtual void setRoadDistanceActive(int isActive);
    virtual void continueStartGuidance() __asm__("FUN_08d73394");
    virtual void setGuidanceState(int state) __asm__("FUN_08d73b4c");
    virtual const char *stateName() const __asm__("FUN_08d73ec8");

protected:
    int m_isRouteValid;
    unsigned short m_routeHandle;
    int m_hasStartPosition;
    CNavLocation m_startPosition;
    CGNavDevDetailGet m_detailGet;
    int m_isBlockActive;
    int m_distance;
    short m_time;
    unsigned char m_direction;
    int m_isRoadDistanceActive;
    int m_isRoadDistanceCancelled;
    int m_isRestartedAfterReboot;
    int m_isBlocked;
    int m_isGuidanceActive;
    unsigned short m_activeRouteHandle;
    int m_changeRequest;
    int m_isStopPending;
    CNavRoute m_route;
    CNavRoute m_pendingRoute;
    int m_guidanceState;
    int m_destinationId;
    int m_isDestinationReached;
};

#endif
