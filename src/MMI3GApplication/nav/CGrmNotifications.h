#ifndef CGRMNOTIFICATIONS_H
#define CGRMNOTIFICATIONS_H

#include "CNavSemaphore.h"

struct SGrmNewWay {
    int m_priority;
    int m_4;
    int m_wayId;
    int m_12[2];
};

struct SGrmDestinationInfo {
    int m_info[4];
};

class CHRITemporaryNode;

class CGrmNotifications {
public:
    int routeGuidanceNewWaySet(const SGrmNewWay *way) __asm__("FUN_08203c3c");
    int routeGuidanceNewWayGet(SGrmNewWay *way) __asm__("FUN_08203ce0");
    void routeGuidanceDestinationInfoSet(const SGrmDestinationInfo *info) __asm__("FUN_08203da0");
    int routeGuidanceDestinationInfoGet(SGrmDestinationInfo *info) __asm__("FUN_08203e18");
    void requestUpdate() __asm__("FUN_08203e98");
    int fetchUpdate() __asm__("FUN_08203ecc");
    void setNewNode(const SGrmNewWay *way, const CHRITemporaryNode &node) __asm__("FUN_08204068");
    void setLeftSegment(int isGuided, int isLeft) __asm__("FUN_082040a4");
    void setSegments(int first, int last) __asm__("FUN_08203f08");
    int fetchTourChanges(int *hriChange, int *mrdChange) __asm__("FUN_08203f54");

private:
    void traceNewWay(const char *text, int state) __asm__("FUN_08203bfc");
    void traceDestinationInfo(const char *text, int state) __asm__("FUN_08203d5c");

    CNavSemaphore m_semaphore;
    SGrmNewWay m_newWay;
    int m_newWaySet;
    SGrmDestinationInfo m_destinationInfo;
    int m_destinationInfoSet;
    int m_updateRequested;
    int m_68[75];
    int m_lastSegment;
    int m_firstSegment;
};

#endif
