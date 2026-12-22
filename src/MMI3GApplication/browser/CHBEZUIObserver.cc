/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserHeadersC1Ev=0x08f6f34c _ZN15CBrowserHeadersD1Ev=0x08f6f324 _ZN15CHBEZUIObserverC1EP13CBrowserFront16CBrowserQueuePtrR21CBrowserEventHandlersP13CHBEZPlusWave=0x083b3c04 _ZN15CHBEZUIObserverD0Ev=0x083b3ab8 _ZN15CHBEZUIObserverD1Ev=0x083b3b60 _ZN16CBrowserLoadDataC1ERKiS1_=0x083a40d4 _ZN16CBrowserLoadDataD1Ev=0x083a40ea _ZN16CBrowserQueuePtrC1ERKS_=0x0839ef20 _ZN16CBrowserQueuePtrD1Ev=0x0839ef38 _ZN16CBrowserTimerMsgC1Eiii=0x083a6428 _ZN16CHBBrFileLoggingD1Ev=0x08f6ef44 _ZN17CBrowserFocusDataC1ERKiS1_=0x083a390c _ZN17CBrowserFocusDataD1Ev=0x083a3922 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV15CHBEZUIObserver=0x094ee424 _ZdlPv=0x0807e414 atoi=0x0804c9d8 getenv=0x08049494 */
#include "CHBEZWorkerThread.h"

extern const char s_open[] __asm__("s_094eea90");
extern const char s_connecting[] __asm__("s_094eeaa0");
extern const char s_sslHandshaking[] __asm__("s_094eeab8");
extern const char s_requesting[] __asm__("s_094eead4");
extern const char s_transferStart[] __asm__("s_094eeaec");
extern const char s_transferring[] __asm__("s_094eeb08");
extern const char s_transferred[] __asm__("s_094eeb24");
extern const char s_readingCache[] __asm__("s_094eeb40");
extern const char s_readingFile[] __asm__("s_094eeb5c");
extern const char s_contentChanged[] __asm__("s_094eec2c");
extern const char s_renovated[] __asm__("s_094eec48");
extern const char s_withoutFrame[] __asm__("s_094eec60");
extern const char s_needSplit[] __asm__("s_094eec7c");
extern const char s_unknownFrame[] __asm__("s_094eec94");
extern const char s_file[] __asm__("s_094eeb78");
extern const char s_noReply[] __asm__("s_094eed48");
extern const char s_replySent[] __asm__("s_094eed20");
extern const char s_minimumTimer[] __asm__("s_094eed70");
extern const char s_settingTimer[] __asm__("s_094eed90");
extern const char s_timeout[] __asm__("s_094eedc4");
extern const char s_true[] __asm__("s_094eedd4");
extern const char s_false[] __asm__("s_094eeddc");
extern const char s_checkFocus[] __asm__("s_094eede4");
extern const char s_focusFound[] __asm__("s_094eee18");
extern const char s_focusFoundSent[] __asm__("s_094eee60");
extern const char s_noFocus[] __asm__("s_094eeeb0");
extern const char s_noFocusSent[] __asm__("s_094eeefc");

extern const CHBTraceInfo traceCallback __asm__("d_09cd99cc");
extern const CHBTraceInfo traceObserver __asm__("d_09cd99e4");
extern const CHBTraceInfo traceTimeout __asm__("d_09cd99fc");
extern const CHBTraceInfo traceWarning __asm__("d_09cd9a08");

class CBrowserLoadData {
public:
    CBrowserLoadData(const int &state, const int &duration);
    ~CBrowserLoadData();

private:
    int m_0[2];
};

class CBrowserFocusData {
public:
    CBrowserFocusData(const int &panel, const int &found);
    ~CBrowserFocusData();

private:
    int m_0[2];
};

void postEvent(const CBrowserLoadData &data) __asm__("FUN_083b0cc8");
void postEvent(const CBrowserFocusData &data) __asm__("FUN_083b40e0");
int findFocus(int panel, int direction, int visible) __asm__("FUN_08a0e91c");
extern "C" {
char *getenv(const char *name);
int atoi(const char *text);
}

const char *CHBEZUIObserver::contentStateName(int state)
{
    if (state == 0)
        return s_open;
    if (state == 1)
        return s_connecting;
    if (state == 2)
        return s_sslHandshaking;
    if (state == 3)
        return s_requesting;
    if (state == 4)
        return s_transferStart;
    if (state == 5)
        return s_transferring;
    if (state == 6)
        return s_transferred;
    if (state == 7)
        return s_readingCache;
    if (state == 8)
        return s_readingFile;
    hbAssertFailed(152, s_file);
    return 0;
}

const char *CHBEZUIObserver::frameStateName(int state)
{
    if (state == 0)
        return s_contentChanged;
    if (state == 1)
        return s_renovated;
    if (state == 2)
        return s_withoutFrame;
    if (state == 3)
        return s_needSplit;
    return s_unknownFrame;
}

void CHBEZUIObserver::postReply()
{
    if (!m_front)
        hbAssertFailed(2264, s_file);
    else if (m_replyKind != -1) {
        CHBTrace trace(&traceObserver);
        m_front->reply(&m_request, &m_reply);
        m_replyKind = -1;
        trace.info(s_replySent);
    } else {
        CHBTrace trace(&traceWarning);
        trace.warning(s_noReply);
    }
}

CHBEZUIObserver::CHBEZUIObserver(CBrowserFront *front, CBrowserQueuePtr queue, CBrowserEventHandlers &handlers,
                                 CHBEZPlusWave *engine)
    : m_front(front), m_engine(engine), m_inputPanel(0), m_replyKind(-1), m_queue(queue), m_handlers(&handlers),
      m_loaded(0), m_buttonCount(0), m_httpStatus(0), m_titlePending(0), m_askLeaveSecure(0), m_isSecure(0),
      m_locationRequested(0), m_focusPending(0), m_locationSent(0), m_sourceLog(0), m_focusSent(0), m_focusEnabled(0),
      m_horizontalPosition(0), m_344(0), m_horizontalExtent(0), m_verticalPosition(0), m_356(0), m_verticalExtent(0),
      m_verticalBar(0), m_horizontalBar(0), m_scrollbars(2), m_scrollRange(0), m_verticalHidden(1),
      m_horizontalHidden(1), m_hideVertical(0), m_hideHorizontal(0), m_horizontalSize(0), m_verticalSize(0),
      m_horizontalLocation(3), m_verticalLocation(0), m_horizontalHighlight(1), m_verticalHighlight(1),
      m_panelHeight(0), m_panelWidth(0), m_left(0), m_top(0), m_width(0), m_height(0), m_resizePanel(0),
      m_focusPanel(0), m_minimumTimer(100)
{
    m_focus.m_element = 0;
    m_focus.m_pending = 0;
    m_focus.m_direction = 0;
    m_inputDefault = (const char *)0;
    const char *text = getenv(s_minimumTimer);
    if (text) {
        CHBTrace trace(&traceWarning);
        m_minimumTimer = atoi(text);
        trace.info(s_settingTimer, m_minimumTimer);
    }
}

CHBEZUIObserver::~CHBEZUIObserver()
{
    delete m_sourceLog;
    if (m_verticalBar) {
        delete m_verticalBar;
        m_verticalBar = 0;
    }
    if (m_horizontalBar) {
        delete m_horizontalBar;
        m_horizontalBar = 0;
    }
}

void CHBEZUIObserver::processTimeout(unsigned duration)
{
    CHBTrace trace(&traceTimeout);
    trace.info(s_timeout, duration);
    if (!m_queue.get())
        hbAssertFailed(1718, s_file);
    else if (!m_queue->hasTimerMsg()) {
        int time = duration;
        if (duration < m_minimumTimer) {
            CBrowserTimerMsg *timer = new CBrowserTimerMsg(15, 0, 1);
            m_queue->post(0, timer);
        } else
            postEvent(CBrowserLoadData(0, time));
    }
}

void CHBEZUIObserver::checkFocus(int panel, int send)
{
    int element = findFocus(panel, 0, 1);
    {
        CHBTrace trace(&traceObserver);
        trace.info(s_checkFocus, send ? s_true : s_false);
    }
    if (element) {
        if (m_focusSent != 1) {
            CHBTrace trace(&traceWarning);
            trace.info(s_focusFound);
            m_focusSent = 1;
            postEvent(CBrowserFocusData(panel, 1));
        } else {
            CHBTrace trace(&traceCallback);
            trace.info(s_focusFoundSent);
        }
    } else if (send) {
        if (m_focusSent != 2) {
            CHBTrace trace(&traceWarning);
            trace.info(s_noFocus);
            m_focusSent = 2;
            postEvent(CBrowserFocusData(panel, 0));
        } else {
            CHBTrace trace(&traceCallback);
            trace.info(s_noFocusSent);
        }
    }
}
