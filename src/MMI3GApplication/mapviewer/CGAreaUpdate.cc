/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN12CGAreaUpdate11handleEventEPK17CGAreaUpdateEvent=0x09267c60 _ZThn4_N12CGAreaUpdate11handleEventEPK17CGAreaUpdateEvent=0x09267c54 _ZN12CGAreaUpdate12processEventEPKi=0x09267b70 _ZN12CGAreaBoundsC1Ev=0x09267b1c _ZN12CGAreaBoundsD1Ev=0x09267b44 _ZN17CGAreaUpdateEventC1ERK19CGAreaUpdateMessage=0x09268070 _ZN19CGAreaUpdateMessageC1Ei=0x092687f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI17CGSceneryMapPointEixEi=0x08c84ebc _Znwj=0x0807e738 */
#include "CGLayer.h"

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d83bf8");
extern const CHBTraceInfo traceHandleEvent __asm__("d_09d83bd4");
extern const CHBTraceInfo traceRequestArea __asm__("d_09d83bec");
extern const CHBTraceInfo traceRepeat __asm__("d_09d83be0");
extern const char s_CGAreaUpdate_cpp[] __asm__("s_099fa750");
extern const char s_areaUpdateUnexpectedRequestResult[] __asm__("s_099fa764");
extern const char s_areaUpdateSuccessful[] __asm__("s_099fa798");
extern const char s_areaUpdateInternalEventSuccessful[] __asm__("s_099fa7b8");
extern const char s_areaUpdate[] __asm__("s_099fa7e8");
extern const char s_lCgareaupdate[] __asm__("s_099fa804");
extern const char s_rCgareaupdateSize[] __asm__("s_099fa82c");

enum { Trace_Notice = 8 };
enum { Event_Response = 512, Event_Timeout = 514, Event_Repeat = 512 };
enum { Listener_Area = 0x80000003 };

class CGAreaBounds {
public:
    CGAreaBounds();
    virtual ~CGAreaBounds();
    void extend(const CScreenPoint &point) __asm__("FUN_09267e54");
    int left() const { return m_left; }
    int top() const { return m_top; }
    int right() const { return m_right; }
    int bottom() const { return m_bottom; }
    CScreenSize size() const { return CScreenSize(m_right - m_left, m_bottom - m_top); }

private:
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGAreaUpdateMessage {
    CGAreaUpdateMessage(int id);
    ~CGAreaUpdateMessage() {}

    int m_id;
};

class CGAreaUpdateEvent {
public:
    CGAreaUpdateEvent(const CGAreaUpdateMessage &message);
    virtual ~CGAreaUpdateEvent();
    virtual void *cast(const void *type);
    virtual void send();
    int id() const { return m_message.m_id; }
    void setReceiver(CGAreaUpdateReceiver *receiver) { m_receiver = receiver; }

private:
    CGAreaUpdateReceiver *m_receiver;
    int m_event[3];
    CGAreaUpdateMessage m_message;
};

static inline CGAreaUpdateEvent *createEvent(const CGAreaUpdateMessage &message)
{
    return new CGAreaUpdateEvent(message);
}

static inline const CGSceneryMapPoint &pointAt(const CHBList<CGSceneryMapPoint> &points, int index)
{
    return points[index];
}

void CGAreaUpdate::processEvent(const int *event)
{
    CHBTrace trace(&traceProcessEvent);
    int isSuccessful = 1;
    if (m_isRunning) {
        m_isRunning = 0;
        isSuccessful = 0;
        switch (event[0]) {
        case Event_Response:
        case Event_Timeout:
            if (event[1] == Listener_Area) {
                const CHBList<SGContainerElement> *tiles = m_client->tilesInArea();
                if (!tiles)
                    hbAssertFailed(139, s_CGAreaUpdate_cpp);
                m_layer->setTilesInArea(*tiles);
                isSuccessful = 1;
            } else {
                hbAssertFailed(145, s_CGAreaUpdate_cpp);
            }
            break;
        default:
            trace.warning(s_areaUpdateUnexpectedRequestResult, event[0], event[1]);
            break;
        }
    }
    m_layer->areaUpdateDone(isSuccessful);
    m_layer->release();
    trace.info(s_areaUpdateSuccessful, isSuccessful);
}

void CGAreaUpdate::handleEvent(const CGAreaUpdateEvent *event)
{
    CHBTrace trace(&traceHandleEvent);
    int isSuccessful = 1;
    if (m_isRunning) {
        m_isRunning = 0;
        isSuccessful = 0;
        if (event->id() == Event_Repeat) {
            m_layer->setDummyTilesInArea();
            isSuccessful = 1;
        }
    }
    m_layer->areaUpdateDone(isSuccessful);
    m_layer->release();
    trace.info(s_areaUpdateInternalEventSuccessful, isSuccessful);
}

void CGAreaUpdate::requestArea(const CHBList<CGSceneryMapPoint> &points)
{
    CHBTrace trace(&traceRequestArea);
    if (trace.isEnabled(Trace_Notice)) {
        trace.info(s_areaUpdate, m_layer->dataType(), m_layer->id(), m_layer->description()->minScale(),
                   m_layer->description()->maxScale());
        CGAreaBounds bounds;
        int next = 0;
        int i = points.count();
        while (--i != -1) {
            trace.info(s_lCgareaupdate, pointAt(points, next).m_longitude, pointAt(points, next).m_latitude, pointAt(points, i).m_longitude,
                       pointAt(points, i).m_latitude);
            next = i;
            bounds.extend(CScreenPoint(points[i].m_longitude, points[i].m_latitude));
        }
        trace.info(s_rCgareaupdateSize, bounds.left(), bounds.top(), bounds.right(), bounds.bottom(),
                   bounds.size().width(), bounds.size().height());
    }
    if (!m_isRunning) {
        m_isRunning = 1;
        m_layer->addReference();
        m_client->requestArea(this, m_layer->id(), points);
    }
}

void CGAreaUpdate::repeat()
{
    CHBTrace trace(&traceRepeat);
    if (!m_isRunning) {
        m_isRunning = 1;
        m_layer->addReference();
        CGAreaUpdateEvent *event = createEvent(Event_Repeat);
        event->setReceiver(this);
        event->send();
    }
}
