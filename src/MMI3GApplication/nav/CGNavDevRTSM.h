#ifndef CGNAVDEVRTSM_H
#define CGNAVDEVRTSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"
#include "CGNavRTNode.h"

class CGNavDevSegmentQueue {
public:
    CGNavDevSegmentQueue();
    ~CGNavDevSegmentQueue();
    void append(const CGSegmentId &segmentId) __asm__("FUN_08d70278");
    void clear() __asm__("FUN_08d70734");

private:
    int m_0[8];
};

class CGNavDevRouteTreeOwner;

class CGNavDevRTSM : public CGNavDevMachine {
public:
    CGNavDevRTSM(const CHBString &name, CGNavDevCtrl *controller);
    CGNavDevRTSM(CGNavDevCtrl *controller, CGNavDevRouteTreeOwner *owner);
    virtual void onConnected();
    virtual void processMessage(const CGNavDevMessage &message);
    virtual void processError(const CGNavDevMessage &message);
    virtual CHBString stateText() const;
    virtual ~CGNavDevRTSM();
    virtual int version() const;
    virtual void reset();
    virtual void onDisconnected();
    virtual void getStreetSegmentList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance);
    virtual void getSpecialList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance);
    virtual void getSegmentation(const CGRouteSegment &segment, int type, const int &maximumSegments, const int &maximumDistance, const int &options, const int &requestHandle);
    virtual const char *stateName() const;
    virtual void slot21();
    virtual void slot22();
    virtual void processRouteInfoChange() __asm__("FUN_08d70294");
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void requestSections(int level, CGNavRTNode *node, int isUpward, int count, int startIndex, int distance, int options);
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void refreshList(int nodeType);

private:
    void initializeVariables() __asm__("FUN_08d70770");

    CGNavRTContainer m_root;
    int m_1a0;
    int m_1a4;
    CGNavDevByteList m_infoIds;
    CNavSectionInfos m_sections;
    int m_298;
    CGSegmentId m_29c;
    CGSegmentId m_2b0;
    CGSegmentId m_updatedSegmentId;
    CGSegmentId m_2d8;
    CGNavDevSegmentQueue m_changedSegments;
    int m_30c;
    CGRouteSegment m_310;
    int m_480;
    int m_484;
    CGNavRTContainer m_specialRoot;
    int m_614;
    int m_618;
    CGRouteSegment m_61c;
    int m_78c;
    int m_790;
    int m_794;
    int m_798;
    int m_79c;
    int m_7a0;
    CGNavDevRouteTreeOwner *m_owner;
};

#endif
