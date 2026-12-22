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

class CTraceFSM {
public:
    CTraceFSM(TraceAh *handler);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void start() __asm__("FUN_085aa4e0");
    void requestRenameTrace() __asm__("FUN_085aab7c");
    void requestStartGuidance() __asm__("FUN_085aac98");
    void requestStoreTrace() __asm__("FUN_085aadb4");

    char m_pad0[84];
    CHBString m_storeName;
    int m_88;
    int m_guidanceTraceID;
    char m_pad96[16];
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
