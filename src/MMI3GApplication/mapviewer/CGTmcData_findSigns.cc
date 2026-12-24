/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGTmcMessageCodesC1Ev=0x0806244c _ZN17CGTmcMessageCodesC1Ei=0x0806b5d4 _ZN17CGTmcMessageCodesD1Ev=0x080624a4 _ZN17CGTmcMessageRulesC1Ev=0x08074368 _ZN17CGTmcMessageRulesD1Ev=0x08052f5c _ZN12CGTmcMessageC1Ev=0x09349b18 _ZN12CGTmcMessageC1ERK15CGTmcEventPointPKtiij=0x09349b4c _ZN18CGTmcMessageRatingC1Ev=0x0934cf5c _ZN18CGTmcMessageRatingD1Ev=0x0934cf74 _ZN17CGTmcRatedMessageC1ERKhRK12CGTmcMessage=0x09349d80 _ZN17CGTmcRatedMessageD1Ev=0x09349dcc */
#include "CGTmcData.h"
#include "CHBTrace.h"

extern "C" int pthread_mutex_lock(CHBMutex *mutex);
extern "C" int pthread_mutex_unlock(CHBMutex *mutex);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CGTmcEventArea intersected(const CGTmcEventArea &first, const CGTmcEventArea &second) __asm__("FUN_08cfd3e4");

extern const CHBTraceInfo traceFindSigns __asm__("d_09d8ad70");
extern const char tmcDataSource[] __asm__("s_09a137d0");
extern const char s_findSigns[] __asm__("s_09a13b00");
extern const char s_beforeSort[] __asm__("s_09a13b2c");
extern const char s_onRoute[] __asm__("s_09a138fc");
extern const char s_offRoute[] __asm__("s_09a13904");
extern const char s_sign[] __asm__("s_09a13b48");
extern const char s_eventCode[] __asm__("s_09a13b74");
extern const char s_afterSort[] __asm__("s_09a13b88");

class CGTmcEventStyles {
public:
    int findStyle(unsigned short code) const __asm__("FUN_0926dcd4");
    unsigned priority(unsigned short code) const __asm__("FUN_0926e0d4");

    char m_0[1536];
    int m_showsAllPoints;
};

struct CGTmcMessageCodes : CGTmcEventCodeList {
    CGTmcMessageCodes();
    CGTmcMessageCodes(int capacity);
    ~CGTmcMessageCodes();
    CGTmcMessageCodes &operator=(const CGTmcMessageCodes &other) __asm__("FUN_0808ab5c");
    const unsigned short &code(int index) const __asm__("FUN_0806b67c");
};

struct CGTmcMessage {
    CGTmcMessage();
    CGTmcMessage(const CGTmcEventPoint &position, const unsigned short *codes, int count, int isOnRoute, unsigned id);
    CGTmcMessage &operator=(const CGTmcMessage &other)
    {
        m_position.m_x = other.m_position.m_x;
        m_position.m_y = other.m_position.m_y;
        m_code = other.m_code;
        m_codes = other.m_codes;
        m_isOnRoute = other.m_isOnRoute;
        m_id = other.m_id;
        return *this;
    }

    CGTmcEventPoint m_position;
    unsigned short m_code;
    CGTmcMessageCodes m_codes;
    int m_isOnRoute;
    unsigned m_id;
};

struct CGTmcMessageList {
    CGTmcMessage &at(int index) __asm__("FUN_09313a40");
    void insert(int index, int n, const CGTmcMessage *messages) __asm__("FUN_0934b698");
    void resize(int n, const CGTmcMessage &fill) __asm__("FUN_0934b904");
    void append(const CGTmcMessage &message) { insert(m_count, 1, &message); }
    int count() const { return m_count; }

    int m_count;
};

struct CGTmcRatedMessage {
    CGTmcRatedMessage(const unsigned char &priority, const CGTmcMessage &message);
    ~CGTmcRatedMessage();

    unsigned char m_priority;
    CGTmcMessage m_message;
};

struct CGTmcMessageRating {
    CGTmcMessageRating();
    ~CGTmcMessageRating();
    int insert(const CGTmcRatedMessage &message) __asm__("FUN_0934dd48");
    int add(const unsigned char &priority, const CGTmcMessage &message) { return insert(CGTmcRatedMessage(priority, message)); }
    const CGTmcRatedMessage &at(int index) const __asm__("FUN_0934b9ac");
    int count() const { return m_count; }

    int m_count;
    int m_4[14];
};

struct CGTmcMessageRules {
    CGTmcMessageRules();
    ~CGTmcMessageRules();

    int m_0[7];
};

struct CGTmcDataLock {
    CGTmcDataLock(CHBMutex &mutex) : m_mutex(&mutex) { pthread_mutex_lock(m_mutex); }
    ~CGTmcDataLock() { pthread_mutex_unlock(m_mutex); }

    CHBMutex *m_mutex;
};

static inline bool isEmpty(const CGTmcEventArea &area)
{
    return area.size().width() == 0 || area.size().height() == 0;
}

static inline void traceSign(CHBTrace &trace, const CGTmcMessage &sign, unsigned short code, const char *route, int x, int y)
{
    trace.info(s_sign, sign.m_id, code, route, x, y);
}

void CGTmcData::findSigns(const CGTmcEventArea &area, const CGTmcEventStyles *styles, CGTmcMessageList &signs)
{
    CHBTrace trace(&traceFindSigns);
    int showsAllPoints = 1;
    CGTmcMessageRules rules;
    if (styles)
        showsAllPoints = styles->m_showsAllPoints;
    trace.info(s_findSigns, area.left(), area.top(), area.right(), area.bottom());
    signs.resize(0, CGTmcMessage());
    CGTmcDataLock lock(m_mutex);
    for (int i = 0; i < m_events.count(); i++) {
        const CGTmcEvent *event = m_events.at(i).m_event;
        unsigned id = m_events.at(i).m_id;
        if (isSelected(id) && event) {
            CGTmcEventArea visible = intersected(event->m_area, area);
            if (isEmpty(visible) < 1) {
                int isOnRoute = event->m_isOnRoute;
                const CGTmcEventPointList &points = event->m_points;
                CGTmcMessageCodes codes(event->m_codes.count());
                for (int j = 0; j < event->m_codes.count(); j++) {
                    unsigned short code = event->m_codes.at(j);
                    if (styles && styles->findStyle(code) >= 0)
                        codes.append(code);
                }
                if (codes.count() != 0) {
                    for (int j = 0; j < points.count(); j++) {
                        const CGTmcEventPoint &position = points.at(j);
                        const unsigned short *values = &codes.code(0);
                        signs.append(CGTmcMessage(position, values, codes.count(), isOnRoute, id));
                        if (!showsAllPoints) {
                            if (!event->m_isBothDirections)
                                break;
                            if (j < points.count() - 2)
                                j = points.count() - 2;
                        }
                    }
                }
            }
        }
    }
    trace.info(s_beforeSort, signs.count());
    CGTmcMessageRating rating;
    for (int i = 0; i < signs.count(); i++) {
        unsigned char priority = 255;
        const CGTmcMessageCodes &codes = signs.at(i).m_codes;
        for (int j = 0; j < codes.count(); j++) {
            unsigned next = styles->priority(codes.at(j));
            int isKnown = next != 0;
            int isBetter = next < priority;
            if (isKnown & isBetter) {
                priority = next;
                signs.at(i).m_code = codes.at(j);
            }
        }
        rating.add(priority, signs.at(i));
    }
    if (signs.count() != rating.count()) {
        hbAssertFailed(804, tmcDataSource);
        signs.resize(rating.count(), CGTmcMessage());
    }
    for (int i = 0; i < rating.count(); i++) {
        signs.at(i) = rating.at(i).m_message;
        traceSign(trace, signs.at(i), signs.at(i).m_code, signs.at(i).m_isOnRoute ? s_onRoute : s_offRoute,
                  signs.at(i).m_position.m_x, signs.at(i).m_position.m_y);
        if (trace.isEnabled(8)) {
            for (int j = 0; j < signs.at(i).m_codes.count(); j++)
                trace.info(s_eventCode, signs.at(i).m_codes.code(j));
        }
    }
    trace.info(s_afterSort, signs.count());
}
