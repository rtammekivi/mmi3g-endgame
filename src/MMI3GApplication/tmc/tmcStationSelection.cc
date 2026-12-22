/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcSelection.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char namePeek[] __asm__("s_09431410");
extern const char textBest[] __asm__("s_094313e4");
extern const char textWeight[] __asm__("s_094313c4");
extern const char nameSelect[] __asm__("s_09431418");
extern const char textSelectSelection[] __asm__("s_09431420");
extern const char textSelectNull[] __asm__("s_09431458");
extern const char textFinalSelection[] __asm__("s_0943147c");
extern const char textUnknownCommand[] __asm__("s_094314b4");

int tmcHasTime() __asm__("FUN_08261e74");
int tmcTime() __asm__("FUN_08261dd4");
int tmcFreeSelections() __asm__("FUN_08260cf8");
int tmcTableInfo(int table, STmcTableInfo *info) __asm__("FUN_08256ed8");
int tmcAddSelection(const STmcSelection *selection) __asm__("FUN_08260c4c");
short tmcAddRegion(int source, int country, int service, int table, int valid, const STmcResolvedKey *key) __asm__("FUN_08252e44");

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
        if (!m_resolver || !m_resolver->serviceNumber(station->m_code, station->m_service, number))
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
    STmcResolvedKey key;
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
                        key.m_country = selection.m_countryCode;
                        key.m_table = selection.m_locationTable;
                        key.m_service = selection.m_encryption;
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

void CTmcRdsDriver::peek(const STmcServiceFilter *const filter)
{
    if (m_listState <= 0 || !m_stationCount || !m_resolver)
        return;
    if (filter && filter->m_table)
        return;
    int states[30];
    STmcTableInfo info;
    STmcSelection selection;
    short number;
    unsigned i;
    int now = 0;
    int hasNew = 0;
    for (i = 0; i < m_stationCount; i++) {
        states[i] = 0;
        if (m_stations[i].m_service && !m_stations[i].m_table && m_stations[i].m_quality) {
            if (m_stations[i].m_isEncrypted) {
                states[i] = 2;
                if (isBoth(m_used < 0, filter != 0)) {
                    if (tmcTableInfo(filter->m_time, &info) >= 0 && info.m_0[0] && isUsable(&m_stations[i], &info, filter, (STmcServiceKey *)&selection, &number)
                        && number != -1)
                        return;
                }
            } else {
                int key = tmcServiceKey(m_stations[i].m_code, m_stations[i].m_service);
                if (filter) {
                    if (!filter->isFor(&m_stations[i])) {
                        states[i] = 1;
                        continue;
                    }
                    unsigned table = m_resolver->table(key);
                    if (table && table != filter->m_keyTable) {
                        states[i] = 1;
                        continue;
                    }
                }
                int used;
                for (used = m_used; used >= 0; used--) {
                    if (m_entries[used].m_code == m_stations[i].m_code
                        || key == tmcServiceKey(m_entries[used].m_code, (unsigned char)m_entries[used].m_service))
                        break;
                }
                if (used >= 0) {
                    states[i] = 1;
                    continue;
                }
                if (!now) {
                    if (tmcHasTime())
                        now = tmcTime();
                    else
                        now = 1;
                }
                int age = m_resolver->age(key, now);
                if (age < 0) {
                    states[i] = 4;
                    hasNew = 1;
                } else if (age <= 3600) {
                    states[i] = 3;
                } else {
                    states[i] = 5;
                    hasNew = 1;
                }
            }
        }
    }
    if (!hasNew)
        return;
    int free = tmcFreeSelections();
    int best = -1;
    int bestRecent = -1;
    int bestWeight = 0;
    for (i = 0; i < m_stationCount; i++) {
        unsigned recent;
        for (recent = 0; recent < 8; recent++) {
            if (m_recent[recent] == m_stations[i].m_code)
                break;
        }
        if (m_stations[i].m_isEncrypted) {
            if (recent < 8)
                m_recent[recent] = 0;
            continue;
        }
        if (states[i] <= 3)
            continue;
        int key = tmcServiceKey(m_stations[i].m_code, m_stations[i].m_service);
        int isStored = m_resolver->isStored(key);
        if (free <= 0) {
            if (recent <= 1)
                continue;
            if (isStored)
                continue;
        }
        if (m_used < 0) {
            if (recent == 0)
                continue;
            if (isStored)
                continue;
        }
        if (isBoth(filter != 0, recent == 0))
            continue;
        int weight = 30 - i;
        weight += recent * 4;
        if (states[i] == 5)
            weight += 2;
        weight += (unsigned)(isStored == 0);
        navTrace(&tmcDebug, textWeight, i, m_stations[i].m_code, weight);
        if (weight > bestWeight) {
            best = i;
            bestWeight = weight;
            bestRecent = recent > 7 ? -1 : (int)recent;
        }
    }
    if (best >= 0) {
        m_used++;
        navTrace(&tmcDebug, textBest, free, m_used, m_stations[best].m_code, best);
        if (free <= 0)
            m_selection = 3;
        else if (m_used <= 0)
            m_selection = 2;
        else
            m_selection = 1;
        m_code = m_stations[best].m_code;
        m_service = m_stations[best].m_service;
        request(m_used, &m_stations[best], 2, m_stations[best].m_variant, namePeek);
        if (filter) {
            forgetRecent(bestRecent);
            m_recent[0] = m_stations[best].m_code;
        } else {
            forgetRecent(-1);
        }
    }
}
