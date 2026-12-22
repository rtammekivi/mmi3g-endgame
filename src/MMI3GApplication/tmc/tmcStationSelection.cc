/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcSelection.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcRegionKey {
    STmcServiceKey m_key;
    short m_number;
    short m_6;
};

extern const char nameSelect[] __asm__("s_09431418");
extern const char textSelectSelection[] __asm__("s_09431420");
extern const char textSelectNull[] __asm__("s_09431458");
extern const char textFinalSelection[] __asm__("s_0943147c");
extern const char textUnknownCommand[] __asm__("s_094314b4");

int tmcTableInfo(int table, STmcTableInfo *info) __asm__("FUN_08256ed8");
int tmcAddSelection(const STmcSelection *selection) __asm__("FUN_08260c4c");
short tmcAddRegion(int source, int country, int service, int table, int valid, const STmcRegionKey *key) __asm__("FUN_08252e44");

int CTmcRdsDriver::isUsable(const STmcRdsStation *const station, const STmcTableInfo *const info, const STmcServiceFilter *const filter,
                            STmcServiceKey *const keys, short *const number)
{
    if (!station->m_isEncrypted)
        return 0;
    if (info->m_code && info->m_code != station->m_code)
        return 0;
    if (info->m_mask && info->m_match != (station->m_flags & info->m_mask))
        return 0;
    if (filter->match(&keys[0], &keys[1], station) <= 0)
        return 0;
    *number = -1;
    if (!station->m_table) {
        if (!m_resolver || !m_resolver->number(station->m_code, station->m_service, number))
            return 0;
    }
    if (keys[0].m_table && !filter->isPreferred(&keys[1]))
        return 0;
    return 1;
}

int CTmcRdsDriver::choose(const STmcServiceFilter *const filter)
{
    STmcSelection selection;
    STmcTableInfo info;
    short number;
    STmcRegionKey key;
    if (m_stationCount && m_listState > 0) {
        if (tmcTableInfo(filter->m_time, &info) < 0)
            return -1;
        if (!info.m_0[0])
            return -1;
        for (unsigned i = 0; isBoth(i < m_stationCount, i < 30); i++) {
            if (m_stations[i].m_isEncrypted) {
                number = -1;
                if (isUsable(&m_stations[i], &info, filter, (STmcServiceKey *)&selection, &number) && m_used < m_level) {
                    selection.m_table = filter->m_time;
                    selection.m_events = 2;
                    int result = tmcAddSelection(&selection);
                    if (result > 0) {
                        m_used++;
                        int mode = 4;
                        if (info.m_code || filter->m_country == 255
                            || tmcCodeCountry(m_stations[i].m_code) != m_stations[i].m_key.m_country
                            || tmcConfig->m_locationTableOverlay == 2)
                            mode = 2;
                        request(m_used, &m_stations[i], mode, m_stations[i].m_variant, nameSelect);
                        if (m_used >= m_level)
                            m_listState = 0;
                        key.m_key.m_country = selection.m_countryCode;
                        key.m_key.m_table = selection.m_locationTable;
                        key.m_key.m_service = selection.m_encryption;
                        key.m_number = number;
                        tmcAddRegion(2, selection.m_country, selection.m_service, selection.m_extendedCountry, info.m_0[0], &key);
                        return result;
                    }
                }
            }
        }
    }
    return -1;
}

int CTmcRdsDriver::select(int command, void *parameter)
{
    int result = -1;
    const STmcServiceFilter *filter = (const STmcServiceFilter *)parameter;
    switch (command) {
    case 0:
        if (requestList(1) > 0 && m_listState > 1)
            m_listState = 1;
        result = 0;
        break;
    case 1:
        result = m_listState > 1;
        break;
    case 2:
        m_used = -1;
        m_selection = -1;
        result = 0;
        break;
    case 3:
        if (filter) {
            navTrace(&tmcDebug, textSelectSelection, m_selection);
            if (m_selection < 0 && m_used < m_level)
                peek(filter);
            if (m_used < m_level)
                result = choose(filter);
        } else {
            navTrace(&tmcProblem, textSelectNull);
        }
        break;
    case 4:
        navTrace(&tmcDebug, textFinalSelection, m_selection);
        if (m_selection <= 0 && m_used < m_level)
            peek(0);
        while (m_used < m_level) {
            m_used++;
            request(m_used, 0, 1, 0, 0);
        }
        if (m_selection <= 0) {
            m_code = 0;
            m_service = 0;
            forgetRecent(-1);
        }
        if (m_selection > 1)
            result = 4500;
        else
            result = m_isStarting ? 1500 : 12000;
        sendRequests(1);
        requestSwitch(m_used >= 0);
        break;
    default:
        navTrace(&tmcProblem, textUnknownCommand, command);
        break;
    }
    return result;
}
