#ifndef CSPHNAVTRACECTRL_H
#define CSPHNAVTRACECTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CSGNavProxies.h"
#include "CSGNavRouteMemoryProxy.h"

class CSGNavAppNotificationEvent;

class CSGNavAppEventListener {
public:
    CSGNavAppEventListener();
    virtual ~CSGNavAppEventListener();
    virtual void processEvent(const CSGNavAppNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSegmentId {
public:
    CSegmentId();
    CHBString toString() const __asm__("FUN_08339810");

private:
    int m_data[2];
};

class CHmiRouteOption {
public:
    void convert(CNavRouteOption &option) const __asm__("FUN_085cee14");
};

class TraceAh {
public:
    TraceAh(CSPHNavTraceCtrl *listener, CSPHNavPresCtrl *ctrl);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void requestRG_RestartRouteGuidanceAfterReboot() __asm__("FUN_0859d614");
    void requestRG_StartRouteGuidance(const CSegmentId &segmentId, const CHmiRouteOption &option) __asm__("FUN_0859dc5c");

private:
    int m_0;
    CSPHNavTraceCtrl *m_listener;
    CSPHNavPresCtrl *m_ctrl;
};

class CTraceVehiclePosition {
public:
    CTraceVehiclePosition();

private:
    int m_data[4];
};

class CTraceFSM {
public:
    enum { STATE_INIT = 1, STATE_IDLE = 2, STATE_NONE = 11 };

    CTraceFSM(TraceAh *handler);
    virtual ~CTraceFSM();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void start() __asm__("FUN_085aa4e0");
    void requestRenameTrace() __asm__("FUN_085aab7c");
    void requestStartGuidance() __asm__("FUN_085aac98");
    void requestStoreTrace() __asm__("FUN_085aadb4");

private:
    TraceAh *m_handler;
    int m_history[12];
    int m_state;
    int m_active;
    int m_64;
    int m_68;
    int m_72[2];
    int m_80;

public:
    CHBString m_storeName;
    int m_88;
    int m_guidanceTraceID;
    CTraceVehiclePosition m_position;
    int m_renameTraceID;
    CHBString m_renameName;
    int m_120;
    CSegmentId m_segmentId;
};

class CSPHNavTraceCtrl : public CSGNavAppEventListener, public CSGNavRouteMemoryListener {
public:
    CSPHNavTraceCtrl(CSPHNavPresCtrl *ctrl);
    virtual ~CSPHNavTraceCtrl();
    virtual void processEvent(const CSGNavAppNotificationEvent &event);
    virtual void processEvent(const CSGNavRouteMemoryNotificationEvent &event);
    void requestTrStoreTrace(const CHBString &name) __asm__("FUN_08591c10");
    void requestTrRenameTrace(const int &traceID, const CHBString &name) __asm__("FUN_08591ca8");
    void requestTrStartGuidance(const int &traceID, const CSegmentId &segmentId) __asm__("FUN_08591e68");

private:
    CSGNavRouteMemoryProxy *m_proxy;
    CSPHNavPresCtrl *m_ctrl;
    TraceAh *m_handler;
    CTraceFSM *m_fsm;
    int m_operable;
};

#endif
