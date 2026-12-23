/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_098349e0");
extern const CHBTraceInfo traceListener __asm__("d_09d0ecc8");
extern const char s_visibleRoutes[] __asm__("s_09835614");
extern const char s_text[] __asm__("s_0983511c");
extern const char s_dataInvalid[] __asm__("s_09835624");
extern const char s_noProxy[] __asm__("s_09835638");
extern const char s_eventNotHandled[] __asm__("s_09835644");
extern const char s_eventInvalid[] __asm__("s_0983565c");
extern int isListenerRemoved __asm__("d_09a5b014");

enum { TRACE_NOTICE = 32, TRACE_DEBUG = 64, STATE_VALID = 2, EVENT_NOTIFY = 512, EVENT_NOTIFY_INITIAL = 514 };
enum { ATTRIBUTE_VISIBLE_ROUTES = 0xc000000a };

class CGSegmentId {
public:
    CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");

private:
    int m_0[5];
};

class CGSegmentIds {
public:
    int count() const { return m_count; }
    const CGSegmentId &operator[](int index) const __asm__("FUN_08d46908");

private:
    int m_count;
    int m_4[7];
};

class CGMapVisibleRoutesListener;

class CGMapVisibleRoutesProxy {
public:
    void removeListener(unsigned attribute, CGMapVisibleRoutesListener *listener) __asm__("FUN_08d2ae78");
    const CGSegmentIds &routes() const { return m_routes; }
    int state() const { return m_state; }

private:
    int m_0[77];
    CGSegmentIds m_routes;
    int m_154[63];
    int m_state;
};

struct CGMapVisibleRoutesEvent {
    int m_0[6];
    int m_type;
    unsigned m_attribute;
};

class CGMapVisibleRoutesListener {
public:
    virtual ~CGMapVisibleRoutesListener();
    void onEvent(const CGMapVisibleRoutesEvent &event) __asm__("FUN_08d46a3c");

private:
    void printVisibleRoutes() __asm__("FUN_08d46940");

    int m_4[3];
    CGMapVisibleRoutesProxy *m_proxy;
};

void CGMapVisibleRoutesListener::printVisibleRoutes()
{
    CHBTrace trace(&traceListener);
    if (!m_proxy)
        hbAssertFailed(2855, s_file);
    const CGSegmentIds &routes = m_proxy->routes();
    int state = m_proxy->state();
    if (state == STATE_VALID) {
        trace.info(s_visibleRoutes);
        for (int i = 0; i < routes.count(); i++) {
            CHBString text;
            routes[i].toString(text);
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_text, text.c_str());
        }
    } else if (trace.isEnabled(TRACE_NOTICE)) {
        trace.notice(s_dataInvalid, state);
    }
}

void CGMapVisibleRoutesListener::onEvent(const CGMapVisibleRoutesEvent &event)
{
    CHBTrace trace(&traceListener);
    if (!m_proxy) {
        trace.error(s_noProxy);
        return;
    }
    switch (event.m_type) {
    case EVENT_NOTIFY:
    case EVENT_NOTIFY_INITIAL:
        if (event.m_attribute == ATTRIBUTE_VISIBLE_ROUTES)
            printVisibleRoutes();
        else if (trace.isEnabled(TRACE_NOTICE))
            trace.notice(s_eventNotHandled, event.m_attribute);
        break;
    default:
        trace.error(s_eventInvalid, event.m_attribute, event.m_type);
        break;
    }
    if (isListenerRemoved) {
        m_proxy->removeListener(ATTRIBUTE_VISIBLE_ROUTES, this);
        delete this;
    }
}
