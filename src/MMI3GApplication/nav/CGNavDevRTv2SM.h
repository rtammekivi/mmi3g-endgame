#ifndef CGNAVDEVRTV2SM_H
#define CGNAVDEVRTV2SM_H

#pragma interface

#include "CGNavDevRTSM_lists.h"

class CGNavDevDetailGetListener;
class CGNavDevUpdateNodeListener;

class CGNavDevCommand {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual CHBString toString() const;
    virtual ~CGNavDevCommand();
    virtual void v36();
    virtual void segment(CGRouteSegment &segment) const;
};

class CGNavDevUpdateNodeCommand : public CGNavDevCommand {
public:
    CGNavDevUpdateNodeCommand(CGNavDevUpdateNodeListener *listener);
    ~CGNavDevUpdateNodeCommand();
    void setTarget(const CGSegmentId &id, const CGRouteAttributeList &attributes, int isUrgent) __asm__("FUN_08d8e24c");
    void id(CGSegmentId &id) const __asm__("FUN_08d8dd9c");

    int m_4[105];
    int m_isPending;
    int m_isUrgent;
};

class CGNavDevDetailGetCommand : public CGNavDevCommand {
public:
    CGNavDevDetailGetCommand();
    CGNavDevDetailGetCommand(CGNavDevDetailGetListener *listener);
    ~CGNavDevDetailGetCommand();
    CGNavDevDetailGetCommand &operator=(const CGNavDevDetailGetCommand &other) __asm__("FUN_08d69d10");
    void id(CGSegmentId &id) const __asm__("FUN_08d8d400");
    int kind() const __asm__("FUN_08d8d430");
    int handle() const __asm__("FUN_08d8d41c");
    void setHandle(int handle) __asm__("FUN_08d8d442");
    void setMaximum(int size, int distance) __asm__("FUN_08d8d3d8");
    void setTarget(int detail, const CGSegmentId &id, const CGRouteAttributeList &attributes, int kind) __asm__("FUN_08d8d9e4");

    int m_4[17];
    CGNavAppAttributeK m_segments;
    int m_452;
    int m_isPending;
};

typedef CHBList<CGNavDevDetailGetCommand> CGNavDevDetailGetCommandList;

template <> CGNavDevDetailGetCommand &CHBList<CGNavDevDetailGetCommand>::operator[](int i);
template <> void CHBList<CGNavDevDetailGetCommand>::append(const CGNavDevDetailGetCommand &command);

class CGRouteJob {
public:
    CGRouteJob();

    CGSegmentId m_id;
    int m_kind;
    int m_isUrgent;
};

typedef CHBList<CGRouteJob> CGRouteJobList;

template <> CGRouteJob &CHBList<CGRouteJob>::operator[](int i);
template <> void CHBList<CGRouteJob>::append(const CGRouteJob &job);
template <> void CHBList<CGRouteJob>::remove(int first, int last);

class CGNavDevUpdateNodeListener {
public:
    virtual void onUpdateNode(CGNavDevCommand &command);
    virtual void v4();
    virtual void v8();
};

class CGNavDevDetailGetListener {
public:
    virtual void onGetChilds(CGNavDevDetailGetCommand &command);
};

enum CGRouteJobKind { JOB_SUBTREE = 8, JOB_DELETE = 16, JOB_NODE = 32 };

class CGNavDevRTv2SM : public CGNavDevRTSM,
                       public CGNavDevUpdateNodeListener,
                       public CGNavDevDetailGetListener {
public:
    CGNavDevRTv2SM(CGNavDevApplication *application, int options);
    virtual ~CGNavDevRTv2SM();
    virtual void onStatus(const CGNavDevEvent &event) __asm__("FUN_08d689fc");
    virtual void getSpecialSegments() __asm__("FUN_08d698e8");
    virtual void requestSegmentation(const CGRouteSegment &segment, int detail, const int &maximumSize, const int &maximumDistance,
                                     const int &kind, const int &handle) __asm__("FUN_08d6aec0");
    virtual void onRouteSectionChanged() __asm__("FUN_08d69124");
    virtual void initVariables() __asm__("FUN_08d68934");
    virtual void processUpdateNode(CGNavDevCommand &command) __asm__("FUN_08d68bd0");
    virtual void v184();
    virtual void v188();
    virtual void processGetChilds(CGNavDevDetailGetCommand &command) __asm__("FUN_08d68e78");
    virtual void processGetChildsError(CGNavDevDetailGetCommand &command) __asm__("FUN_08d69004");
    virtual void v200();
    virtual void selectAttributes(int detail, int nodeType, int isRequested) __asm__("FUN_08d6a9c0");
    virtual void addChildren(CGNavAppAttributeK &segments, CGRouteTreeNode *node) __asm__("FUN_08d69f14");
    virtual void handleNextJob() __asm__("FUN_08d6a51c");
    virtual void addJob(CGSegmentId id, int kind, int isUrgent) __asm__("FUN_08d6b288");
    virtual void handleNextUserRequest() __asm__("FUN_08d69e08");
    virtual void refreshLists(int nodeType, int routeType) __asm__("FUN_08d6955c");
    virtual void informNewRouteCalculated(const CGRouteSegment &segment) __asm__("FUN_08d69380");

private:
    int hasOption(int option) const { return (m_options & option) > 0; }

    CGRouteTreeNode m_tree;
    CGNavDevUpdateNodeCommand m_updateCommand;
    CGNavDevDetailGetCommand m_subtreeCommand;
    CGNavDevDetailGetCommand m_detailCommand;
    CGNavDevDetailGetCommandList m_requests;
    CGRouteJobList m_jobs;
    int m_options;
};

#endif
