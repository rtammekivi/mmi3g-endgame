/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: memset=0x0804b7cc memmove=0x0804929c */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcRdsMessage {
    int type() const volatile { return m_id; }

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

extern const char textMaximum[] __asm__("s_09431304");
extern const char textReceiveFailed[] __asm__("s_0943132c");
extern const char textValidTime[] __asm__("s_09431350");
extern const char textSettings[] __asm__("s_0943136c");
extern const char textUnknownType[] __asm__("s_09431380");
extern const char textTime[] __asm__("s_0943122c");
extern const char textUnknownGroup[] __asm__("s_09431258");
extern const char textSelection[] __asm__("s_09431290");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memmove(void *destination, const void *source, unsigned size);
int navTraceEnabled(CTmcTraceLevel *level) __asm__("FUN_08e8319c");
int navPending(STmcRdsInput *input) __asm__("FUN_08ea1cee");
int navCapacity(STmcRdsInput *input) __asm__("FUN_08ea1cd8");
int navReceive(STmcRdsInput *input, void *message, int size, int *sender, int wait) __asm__("FUN_08ea1b64");
int tmcTime() __asm__("FUN_08261dd4");
int tmcHasTime() __asm__("FUN_08261e74");
void tmcReloadTables() __asm__("FUN_0825f810");
int tmcTraceGroup(int code, int service, int table, int kind, const char *data) __asm__("FUN_0826eec4");
void tmcGroupTime(const char *data, int *local, int *utc, int *zone) __asm__("FUN_0826d088");
int tmcAddGroup(int code, int table, int service, const char *data, int time, int source, const STmcResolvedKey *key, int kind)
    __asm__("FUN_0826cf10");
int tmcAddTime(int code, int table, int service, const char *data, int time, int source, const STmcResolvedKey *key)
    __asm__("FUN_0826d138");

void CTmcRdsDriver::group(const STmcRdsGroup *group, int time)
{
    int code = group->m_code;
    unsigned service = group->m_service;
    unsigned table = group->m_table;
    int kind = group->m_kind & 127;
    const char *data = group->m_data;
    tmcTraceGroup(code, service, table, kind, data);
    if (isEither(m_resolver == 0, code == 0))
        return;
    if (isEither(service > 63, table > 63))
        return;
    STmcResolvedKey key;
    int local;
    int utc;
    int zone;
    if (navTraceEnabled(&tmcDebug) && kind == 1 && !m_hasTime) {
        tmcGroupTime(data, &local, &utc, &zone);
        navTrace(&tmcDebug, textTime, code, utc, local, zone);
    }
    if (m_resolver->decode(group, time, &key) && m_code != code) {
        switch (kind) {
        case 0:
            tmcAddGroup(code, table, service, data, time, 2, &key, kind);
            note(0);
            break;
        case 1:
            tmcAddTime(code, table, service, data, time, 2, &key);
            break;
        case 2:
            break;
        default:
            navTrace(&tmcError, textUnknownGroup, kind);
            break;
        }
    }
}

void CTmcRdsDriver::selections(const STmcRdsSelections *selections)
{
    int count = selections->m_count;
    if ((unsigned)(count - 1) <= 3) {
        for (int i = 0; i < count; i++) {
            navTrace(&tmcDebug, textSelection, i, selections->m_selections[i].m_x, selections->m_selections[i].m_y, selections->m_selections[i].m_mask, selections->m_selections[i].m_code, selections->m_selections[i].m_service, selections->m_selections[i].m_country,
                     selections->m_selections[i].m_table, selections->m_selections[i].m_variant, selections->m_selections[i].m_10);
            selection(selections->m_selections[i].m_x);
        }
    }
}

int CTmcRdsDriver::control(int command, void *parameter)
{
    int result = -2;
    switch (command) {
    case 0:
        result = tmcConfig->m_locationTableOverlay == 1;
        break;
    case 1: {
        const STmcDriverData *data = (const STmcDriverData *)parameter;
        if (data && data->m_base)
            setData(data);
        result = sizeof(STmcRdsStore);
        break;
    }
    case 2:
        result = 2;
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = -1;
        break;
    }
    return result;
}

void CTmcRdsDriver::forgetRecent(unsigned index)
{
    if (index <= 7)
        memset(&m_recent[index], 0, sizeof(m_recent[index]));
    memmove(&m_recent[1], &m_recent[0], 7 * sizeof(m_recent[0]));
    memset(&m_recent[0], 0, sizeof(m_recent[0]));
}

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
    while (pending > 0) {
        int result = navReceive(messages, &message, sizeof(message), &sender, 0);
        pending--;
        if (result < 0) {
            navTrace(&tmcProblem, textReceiveFailed, result);
            break;
        }
        switch (message.type()) {
        case 5004:
            setSwitch(message.m_isOn);
            break;
        case 5005:
            setTuner(message.m_isOn);
            break;
        case 5003:
            group(&message.m_group, time);
            break;
        case 5002:
            station(&message.m_station);
            break;
        case 5008:
            navTrace(&tmcInfo, textSettings, message.m_setting);
            break;
        case 5007:
            selections(&message.m_selections);
            break;
        case 5006:
            break;
        default:
            navTrace(&tmcError, textUnknownType, message.m_id);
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
