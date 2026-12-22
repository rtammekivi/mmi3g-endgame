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

extern const char textTime[] __asm__("s_0943122c");
extern const char textUnknownGroup[] __asm__("s_09431258");
extern const char textSelection[] __asm__("s_09431290");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memmove(void *destination, const void *source, unsigned size);
int navTraceEnabled(CTmcTraceLevel *level) __asm__("FUN_08e8319c");
int tmcTraceGroup(int code, int table, int service, int kind, const char *data) __asm__("FUN_0826eec4");
void tmcGroupTime(const char *data, int *local, int *utc, int *zone) __asm__("FUN_0826d088");
int tmcAddGroup(int code, int service, int table, const char *data, int time, int source, const STmcRdsTime *decoded, int kind)
    __asm__("FUN_0826cf10");
int tmcAddTime(int code, int service, int table, const char *data, int time, int source, const STmcRdsTime *decoded)
    __asm__("FUN_0826d138");

void CTmcRdsDriver::group(const STmcRdsGroup *group, int time)
{
    int code = group->m_code;
    unsigned table = group->m_table;
    unsigned service = group->m_service;
    int kind = group->m_kind & 127;
    const char *data = group->m_data;
    tmcTraceGroup(code, table, service, kind, data);
    if (isEither(m_resolver == 0, code == 0))
        return;
    if (isEither(table > 63, service > 63))
        return;
    STmcRdsTime decoded;
    int local;
    int utc;
    int zone;
    if (navTraceEnabled(&tmcDebug) && kind == 1 && !m_hasTime) {
        tmcGroupTime(data, &local, &utc, &zone);
        navTrace(&tmcDebug, textTime, code, utc, local, zone);
    }
    if (m_resolver->decode(group, time, &decoded) && m_code != code) {
        switch (kind) {
        case 0:
            tmcAddGroup(code, service, table, data, time, 2, &decoded, kind);
            note(0);
            break;
        case 1:
            tmcAddTime(code, service, table, data, time, 2, &decoded);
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
