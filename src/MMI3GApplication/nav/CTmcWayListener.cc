/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CWayWalkC1Ev=0x08eccb5c */
#include "rgTrace.h"

class CWayWalk {
public:
    void init() __asm__("FUN_08ecdb84");
    int open(int way) __asm__("FUN_08ecccf4");
    void calculate() __asm__("FUN_08ecd430");
    int length() const __asm__("FUN_08ecf5e4");
    int travelTime() const __asm__("FUN_08ecf98c");
    int delay() const __asm__("FUN_08ecf958");
    int messageCount() const __asm__("FUN_08ecf7fc");
    int position() const __asm__("FUN_08ecd5c4");

    char m_0[888];
};

struct SWayKey {
    int m_travelTime;
    int m_length;
    int m_messageCount;
};

class CWayResult {
public:
    void clear() __asm__("FUN_082e6d48");
    void trace() const __asm__("FUN_082e6d78");

    int m_length;
    int m_travelTime;
    int m_delay;
    int m_messageCount;
    int m_offset;
    int m_time;
    int m_second;
};

class CWayMeasure {
public:
    int isValid() const __asm__("FUN_082bbc6c");
    int isUnchanged() const __asm__("FUN_082bbba8");

    void clear() __asm__("FUN_082bbb82");

    int m_lengthChange;
    int m_timeChange;
    int m_messageChange;
    int m_hasMessages;
    int m_isLonger;
    int m_gain;
    int m_isNewTime;
    int m_isNewSecond;
    int m_isValid;
    int m_result;
};

class CTmcWayListener {
public:
    int hasWay() const __asm__("FUN_082bbee8");
    void measure(int way) __asm__("FUN_082bbf18");
    int compare(int isForced) const __asm__("FUN_082bbff8");
    void evaluate(int isForced) __asm__("FUN_082bc0bc");

    char m_0[92];
    SWayKey m_known;
    CWayWalk m_walk;
    SWayKey m_next;
    void *m_way;
    CWayResult m_result;
    CWayMeasure m_measure;
};

struct SWayInfo {
    int m_length;
    char m_4[124];
    unsigned short m_messageCount;
    char m_130[78];
};

struct SGuidanceOptions {
    int value(int option) const __asm__("FUN_0829ac84");
};

extern const char s_notValid[] __asm__("s_09466a08");

SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
void *routeWay(int kind) __asm__("FUN_08ecfe04");
int readWayInfo(void *way, SWayInfo *info) __asm__("FUN_08ecd8e0");
int wayTime(void *way) __asm__("FUN_08ecd834");
int readClock(int *time, int *second) __asm__("FUN_082629ac");

void CTmcWayListener::measure(int way)
{
    m_result.clear();
    m_walk.init();
    m_walk.open(way);
    m_walk.calculate();
    if (hasWay()) {
        m_result.m_length = m_walk.length();
        m_result.m_travelTime = m_walk.travelTime();
        m_result.m_delay = m_walk.delay();
        m_result.m_messageCount = m_walk.messageCount();
        m_result.m_offset = m_walk.position() - way;
        readClock(&m_result.m_time, &m_result.m_second);
    }
}

int CTmcWayListener::compare(int isForced) const
{
    int result = 5;
    if (m_measure.isValid()) {
        if (m_measure.isUnchanged()) {
            result = 0;
        } else {
            const SWayKey &known = m_known;
            if (m_next.m_length < known.m_length) {
                result = 1;
            } else if (m_next.m_length > known.m_length) {
                result = 2;
            } else if (m_measure.m_gain <= currentOptions()->value(8) * -1000) {
                if (m_measure.m_isLonger || m_measure.m_hasMessages)
                    result = 3;
                else if (isForced)
                    result = 4;
            }
        }
    } else {
        rgTrace(&traceInfo, s_notValid);
    }
    return result;
}

static inline int messagesSince(const SWayKey &next, const SWayKey &known)
{
    return next.m_messageCount - known.m_messageCount;
}

static inline int timeSince(const SWayKey &next, const SWayKey &known)
{
    return next.m_travelTime - known.m_travelTime;
}

static inline int totalTime(const SWayKey &key, int time)
{
    return time + key.m_travelTime;
}

void CTmcWayListener::evaluate(int isForced)
{
    SWayInfo info;
    int time;
    int second;
    m_way = routeWay(0);
    readWayInfo(m_way, &info);
    int travelTime = wayTime(m_way);
    m_measure.clear();
    m_measure.m_isValid = 1;
    m_measure.m_messageChange = info.m_messageCount - m_result.m_offset;
    m_measure.m_lengthChange = info.m_length - m_result.m_travelTime;
    m_measure.m_timeChange = travelTime - m_result.m_delay;
    m_measure.m_hasMessages = messagesSince(m_next, m_known);
    m_measure.m_isLonger = timeSince(m_next, m_known);
    m_measure.m_gain = totalTime(m_next, travelTime) - totalTime(m_known, m_result.m_delay);
    readClock(&time, &second);
    m_measure.m_isNewTime = time != m_result.m_time;
    m_measure.m_isNewSecond = second != m_result.m_second;
    m_result.trace();
    m_measure.m_result = compare(isForced);
}
