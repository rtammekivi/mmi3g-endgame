/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#include "tmcSelection.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textInvalid[] __asm__("s_0942f38c");
extern const char textWildcards[] __asm__("s_0942f3b0");
extern const char textOutOfBounds[] __asm__("s_0942f3e4");
extern const char textFull[] __asm__("s_0942f418");
extern const char textUnification[] __asm__("s_0942f438");
extern const char textLocationTable[] __asm__("s_09431d44");
extern const char textAlternativeLocationTable[] __asm__("s_09431d10");

int tmcTableCount() __asm__("FUN_08256df8");
int tmcNextTableInfo(int table, STmcTableInfo *info) __asm__("FUN_08256ed8");
int tmcCheckTable(int table, int complete) __asm__("FUN_08256da8");

int tmcSelectedEvents()
{
    int events = 0;
    STmcSelection selection;
    int index;
    for (int result = tmcFirstSelection(&selection, &index); result >= 0; result = tmcNextSelection(&selection, &index))
        events |= selection.m_events;
    return events;
}

int CTmcSelectionList::add(const STmcSelection *selection)
{
    if (!selection || selection->m_events <= 0 || selection->m_table < 0 || selection->m_table > tmcTableCount()) {
        navTrace(&tmcProblem, textInvalid);
        return 0;
    }
    if (selection->m_country == 0xff || selection->m_extendedCountry == 0xff || selection->m_service == 0xff ||
        selection->m_countryCode == 0xff || selection->m_locationTable == 0xff || selection->m_encryption == 0xff) {
        navTrace(&tmcProblem, textWildcards);
        return 0;
    }
    if ((unsigned)m_count > 32) {
        navTrace(&tmcProblem, textOutOfBounds, m_count);
        return 0;
    }
    if (m_count == 32) {
        navTrace(&tmcInfo, textFull, 32);
        return 0;
    }
    for (int i = 0; (i < m_count) & (i < 32); i++) {
        int table = 0;
        for (;;) {
            STmcTableInfo info;
            int next = tmcNextTableInfo(table, &info);
            if (next < 0)
                break;
            if (info.m_valid) {
                unsigned flags = info.m_flags;
                if ((flags >> 5 & 1) && m_entries[i].countryCode() == selection->countryCode() &&
                    m_entries[i].locationTable() == selection->locationTable())
                    return 0;
                if ((flags >> 6 & 1) && m_entries[i].countryCode() == selection->countryCode() &&
                    m_entries[i].locationTable() == selection->locationTable() &&
                    (m_entries[i].encryption() == selection->encryption() || !m_matchEncryption))
                    return 0;
                if ((flags >> 7 & 1) && m_entries[i].m_table == selection->m_table)
                    return 0;
                if (flags >> 4 & 1)
                    navTrace(&tmcInfo, textUnification);
            }
            if (!next)
                break;
            table = next;
        }
    }
    if (tmcCheckTable(selection->m_table, 1) >= 0) {
        m_entries[m_count] = *selection;
        m_count++;
        return 1;
    }
    return 0;
}

const char *tmcLocationTableOverlay(int index) __asm__("FUN_08261030");

const char *tmcLocationTableOverlay(int index)
{
    if (tmcConfig->m_locationTableOverlay == 1) {
        if (index == 0)
            return textLocationTable;
        if (index == 1)
            return textAlternativeLocationTable;
    }
    return 0;
}
