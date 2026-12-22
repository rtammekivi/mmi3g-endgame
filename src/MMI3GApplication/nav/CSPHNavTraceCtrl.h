#ifndef CSPHNAVTRACECTRL_H
#define CSPHNAVTRACECTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CSGNavEvents.h"
#include "CSGNavProxies.h"
#include "CSGNavRouteMemoryProxy.h"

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

class CHmiTraceInfo {
public:
    CHmiTraceInfo();

    int m_id;
    CHBString m_name;
};

template <> CHBList<CHmiTraceInfo>::CHBList();
template <> CHBList<CHmiTraceInfo>::~CHBList();
template <> void CHBList<CHmiTraceInfo>::append(const CHmiTraceInfo &value) __asm__("FUN_085921cc");

class CHmiTrailMemoryUtilization {
public:
    CHmiTrailMemoryUtilization();
    CHBString toString() const __asm__("FUN_085cc398");

private:
    int m_data[4];
};

void convertTrailMemoryUtilization(const CNavTrailMemoryUtilization &from, CHmiTrailMemoryUtilization &to) __asm__("FUN_085cceb4");

class CTraceFSM {
public:
    enum { STATE_INIT = 1, STATE_IDLE = 2, STATE_NONE = 11 };

    CTraceFSM(TraceAh *handler);
    virtual ~CTraceFSM();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void start() __asm__("FUN_085aa4e0");
    void responseRestartGuidance() __asm__("FUN_085aa6d0");
    void responseRouteGet() __asm__("FUN_085aaed0");
    void responseResult() __asm__("FUN_085ab028");
    void responseRecording() __asm__("FUN_085ab37c");
    void requestRenameTrace() __asm__("FUN_085aab7c");
    void requestStartGuidance() __asm__("FUN_085aac98");
    void requestStoreTrace() __asm__("FUN_085aadb4");

private:
    TraceAh *m_handler;
    int m_history[12];
    int m_state;
    int m_active;

public:
    int m_resultCode;
    int m_timestamp;
    int m_errorCode;
    int m_76;
    int m_routeResult;
    CHBString m_storeName;
    int m_routeID;
    int m_guidanceTraceID;
    CNavSegmentId m_routeSegmentId;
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
