/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: memset=0x0804b7cc memmove=0x0804929c */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcRdsMessage {
    int m_0;
    int m_id;
    union {
        STmcRdsGroup m_group;
        STmcRdsStationMessage m_station;
        STmcRdsSelections m_selections;
        unsigned char m_isOn;
        unsigned short m_setting;
    };
};

extern const char textStationsStart[] __asm__("s_0943127c");
extern const char textStationsDone[] __asm__("s_09431134");
extern const char textTime[] __asm__("s_0943122c");
extern const char textUnknownGroup[] __asm__("s_09431258");
extern const char textSelection[] __asm__("s_09431290");
extern const char textMaximum[] __asm__("s_09431304");
extern const char textReceiveFailed[] __asm__("s_0943132c");
extern const char textValidTime[] __asm__("s_09431350");
extern const char textSettings[] __asm__("s_0943136c");
extern const char textUnknownType[] __asm__("s_09431380");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memmove(void *destination, const void *source, unsigned size);
int navTraceEnabled(CTmcTraceLevel *level) __asm__("FUN_08e8319c");
int navPending(STmcRdsInput *input) __asm__("FUN_08ea1cee");
int navCapacity(STmcRdsInput *input) __asm__("FUN_08ea1cd8");
int navReceive(STmcRdsInput *input, void *message, int size, int *sender, int wait) __asm__("FUN_08ea1b64");
int tmcTime() __asm__("FUN_08261dd4");
int tmcHasTime() __asm__("FUN_08261e74");
void tmcReloadTables() __asm__("FUN_0825f810");
int tmcHasSource(int kind, int country, int table) __asm__("FUN_082560f0");
char tmcVariant(int variant) __asm__("FUN_0826b0ea");
int tmcTraceGroup(int code, int table, int service, int kind, const char *data) __asm__("FUN_0826eec4");
void tmcGroupTime(const char *data, int *local, int *utc, int *zone) __asm__("FUN_0826d088");

static inline int isElapsed(int now, int since, int period)
{
    return since == -1 || now - since >= period;
}

int CTmcRdsDriver::work(int events)
{
    CTmcRdsQueue *queue = output();
    STmcRdsInput *messages = input();
    if (navTime() > m_startTime)
        m_isStarting = 0;
    events &= ~0x300;
    int pending;
    if (messages) {
        pending = navPending(messages);
        if (pending > m_maximum) {
            m_maximum = pending;
            navTrace(&tmcInfo, textMaximum, pending);
        }
    } else {
        pending = 0;
    }
    int time = tmcTime();
    if (!m_hasTime && tmcHasTime()) {
        navTrace(&tmcInfo, textValidTime, navTime(), time);
        m_hasTime = 1;
    }
    STmcRdsMessage message;
    int sender;
    const STmcRdsMessage *const received = &message;
    while (pending > 0) {
        int result = navReceive(messages, (void *)received, sizeof(message), &sender, 0);
        pending--;
        if (result < 0) {
            navTrace(&tmcProblem, textReceiveFailed, result);
            break;
        }
        switch (received->m_id) {
        case 5004:
            setSwitch(received->m_isOn);
            break;
        case 5005:
            setTuner(received->m_isOn);
            break;
        case 5003:
            group(&received->m_group, time);
            break;
        case 5002:
            station(&received->m_station);
            break;
        case 5008:
            navTrace(&tmcInfo, textSettings, received->m_setting);
            break;
        case 5007:
            selections(&received->m_selections);
            break;
        default:
            navTrace(&tmcError, textUnknownType, received->m_id);
            break;
        }
        if ((events & 0x2aaaa) && pending < navCapacity(messages) / 2)
            break;
    }
    int now = navTime();
    if (now == -1)
        now = 0;
    if (queue->errors() > 1 && isElapsed(now, m_statusTime, 6000) && requestStatus() >= 0)
        m_statusTime = now;
    if (m_listTime && now - m_listTime > 100)
        requestList(0);
    if (m_resolver && m_code && m_service) {
        int key = tmcServiceKey(m_code, m_service);
        if (m_resolver->find(key) || m_resolver->isStored(key)) {
            tmcReloadTables();
            m_service = 0;
        }
    }
    sendRequests(0);
    report();
    return 0;
}
