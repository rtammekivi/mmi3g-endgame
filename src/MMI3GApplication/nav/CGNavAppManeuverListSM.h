#ifndef CGNAVAPPMANEUVERLISTSM_H
#define CGNAVAPPMANEUVERLISTSM_H

#pragma interface
#include "CGNavAppStateMachines.h"
#include "CNavIntersections.h"

class CNavCtrlEvent;

struct SGNavAppListOptions {
    int m_list;
    int m_isEnabled;
    int m_minSegments;
    int m_maxSegments;
    int m_minDistance;
    int m_maxDistance;
    int m_isListShrunk;
};

class CGNavAppListOptionsListener {
public:
    virtual void onListEvent(int event);
};

class CGNavAppManeuverListSM : public CGNavAppStateMachine,
                               public CSGNavAppEventListener,
                               public CGNavAppListOptionsListener {
public:
    enum State { STATE_IDLE, STATE_WAITING_ON_SEGMENTATION, STATE_REQUEST_SEGMENTATION };

    CGNavAppManeuverListSM(CGNavAppImpl *ctrl, const CHBString &name, int level, int minSegments, int maxSegments,
                           int minDistance, int maxDistance, int isListShrunk, int isEnabled);
    virtual ~CGNavAppManeuverListSM();
    virtual void notify() __asm__("FUN_08dabe70");
    virtual void denotify() __asm__("FUN_08dabf48");
    virtual void processEvent(const CNavCtrlEvent &event) __asm__("FUN_08dacc7c");
    virtual void processCtrlEvent(int event) __asm__("FUN_08dac260");
    virtual int findStart(const CNavIntersections &route, CNavIntersection &start) __asm__("FUN_08dacac8");
    virtual void populateList(const CNavIntersections &list, int startIndex);
    virtual void reinit() __asm__("FUN_08dacb9c");
    virtual void requestList(const CNavIntersection &start) __asm__("FUN_08dabfe4");
    virtual void updateList(const CNavIntersections &list, int distanceToDestination, int hasMore) __asm__("FUN_08dac880");
    virtual void processRoute(const CNavIntersections &route) __asm__("FUN_08dac0d8");

private:
    void requestSegmentation(CHBTrace &trace);

    CHBString m_name;
    int m_level;
    int m_minSegments;
    int m_maxSegments;
    int m_minDistance;
    int m_maxDistance;
    int m_distanceOfNextSegment;
    int m_isFrozen;
    int m_guidanceState;
    CNavIntersections m_list;
    int m_distanceToDestination;
    CNavIntersection m_start;
    int m_hasMore;
    int m_isListShrunk;
    int m_isEnabled;
    int m_state;
    int m_request;
};

class CGNavAppPoiOnRouteSM : public CGNavAppManeuverListSM {
public:
    CGNavAppPoiOnRouteSM(CGNavAppImpl *ctrl, int minSegments, int maxSegments, int minDistance, int maxDistance,
                         int isListShrunk, int isEnabled);
    virtual ~CGNavAppPoiOnRouteSM();
    virtual void populateList(const CNavIntersections &list, int startIndex) __asm__("FUN_08dab7d8");
};

class CGNavAppMotorwayExitListSM : public CGNavAppManeuverListSM {
public:
    CGNavAppMotorwayExitListSM(CGNavAppImpl *ctrl, int isEnabled, int minSegments, int maxSegments, int minDistance,
                               int maxDistance, int isListShrunk);
    virtual ~CGNavAppMotorwayExitListSM();
    virtual void populateList(const CNavIntersections &list, int startIndex) __asm__("FUN_08daba6c");
};

class CGNavAppMajorRoadListSM : public CGNavAppManeuverListSM {
public:
    CGNavAppMajorRoadListSM(CGNavAppImpl *ctrl, int isEnabled, int minSegments, int maxSegments, int minDistance,
                            int maxDistance, int isListShrunk);
    virtual ~CGNavAppMajorRoadListSM();
    virtual void populateList(const CNavIntersections &list, int startIndex) __asm__("FUN_08dabd00");
};

#endif
