/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-memcmp */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memcmp=0x0804b44c __movstrSI12_i4=0x0804d180 */
#include "tmcSourceList.h"
#include "tmcSourceDriver.h"

int memcmp(const void *data, const void *other, unsigned size);

enum { TMC_MAPPING_STALE = 128 };

extern const char s_listFull[] __asm__("s_0942cb3c");
extern const char s_empty[] __asm__("s_0942cb64");
extern const char s_dumpEmpty[] __asm__("s_0942cb68");
extern const char s_dumpStart[] __asm__("s_0942cb80");
extern const char s_dumpEntry[] __asm__("s_0942cb98");
extern const char s_dumpEnd[] __asm__("s_0942cc28");
extern const char s_unknown[] __asm__("s_0942cc58");
extern const char s_removeMapping[] __asm__("s_0942cc60");
extern const char s_addMapping[] __asm__("s_0942cc94");
extern const char s_failed[] __asm__("s_0942ccc8");
extern const char s_changed[] __asm__("s_0942ccd0");
extern const char s_new[] __asm__("s_0942ccd8");
extern const char s_listEmpty[] __asm__("s_0942ccdc");
extern const char s_listIncomplete[] __asm__("s_0942cd08");
extern const char s_installDefault[] __asm__("s_0942cd3c");
extern const char s_defaultEmpty[] __asm__("s_0942cd5c");
extern const char s_initialiseDriver[] __asm__("s_0942cd78");
extern const char s_noChange[] __asm__("s_0942cda0");
extern const TmcSourceEntry onlineSource __asm__("d_0942cdb0");
extern const TmcSourceEntry tunerSource __asm__("d_0942cdcc");
extern const TmcSourceEntry franceSource __asm__("d_0942cde8");
extern const TmcSourceEntry britainSource __asm__("d_0942ce04");
extern TmcReceiver *activeReceiver __asm__("d_09874968");

int tmcSameState(const TmcMappingState *state, const TmcMappingState *other) __asm__("FUN_0825743c");
const char *tmcModeName(int mode) __asm__("FUN_082575bc") __attribute__((const));
void tmcResetSource(TmcSourceEntry *entry) __asm__("FUN_08256a4c");
int tmcInitialiseDriver(int reason) __asm__("FUN_08260568");

static __inline__ int isDifferent(const int value, const int other)
{
    return value != other;
}

static __inline__ int isEqual(const int value, const int other)
{
    return value == other;
}

static __inline__ unsigned flagsOf(const TmcSourceMapping *const mapping)
{
    return *(const unsigned *)mapping;
}

static __inline__ int isStale(const TmcSourceMapping *const mapping)
{
    return mapping->m_stale;
}

static __inline__ int bitOf(const unsigned value, const int bit)
{
    return (value >> bit) & 1;
}

int tmcNextListMapping(TmcSourceList *const list, unsigned *const index, TmcSourceMapping *const mapping)
{
    if (*index < list->m_mappingCount) {
        *mapping = list->m_mappings[*index];
        ++*index;
        return 1;
    }
    return 0;
}

int tmcFindMapping(TmcSourceList *const list, const int country, const int table, const int service, TmcSourceMapping *const mapping)
{
    unsigned pass;
    unsigned i;
    mapping->m_mode = 0;
    for (pass = 0; list->m_mappingCount && pass < 2; pass++) {
        for (i = 0; i < list->m_mappingCount; i++) {
            const TmcSourceMapping *const entry = &list->m_mappings[i];
            int any = 0;
            if (pass && entry->m_sourceService == TMC_ANY)
                any = 1;
            if (entry->m_sourceCountry == country && entry->m_sourceTable == table && (any || entry->m_sourceService == service)) {
                *mapping = *entry;
                if (any) {
                    mapping->m_sourceService = service;
                    mapping->m_service = service;
                }
                return 1;
            }
        }
    }
    return 0;
}

unsigned tmcSelectionOf(TmcSourceList *const list, unsigned selection, unsigned sources, int sourceCountry, int sourceTable,
                        int sourceService, int country, int table, int service)
{
    int i;
    for (i = 0; i < list->m_count; i++) {
        const TmcSourceEntry *const entry = &list->m_entries[i];
        if (sources & entry->m_source) {
            if (!(isEqual(entry->m_sourceCountry, TMC_ANY) || isEqual(entry->m_sourceCountry, sourceCountry)))
                continue;
        } else {
            continue;
        }
        if (entry->m_sourceTable != TMC_ANY && entry->m_sourceTable != sourceTable)
            continue;
        if (entry->m_sourceService != TMC_ANY && entry->m_sourceService != sourceService)
            continue;
        int entryCountry = entry->m_country;
        int entryTable = entry->m_table;
        int entryService = entry->m_service;
        if (entryCountry == TMC_ANY)
            entryCountry = entry->m_sourceCountry;
        if (entryTable == TMC_ANY && entry->m_sourceTable)
            entryTable = entry->m_sourceTable;
        if (entryService == TMC_ANY)
            entryService = entry->m_sourceService;
        if (entryCountry != TMC_ANY && (unsigned char)country != TMC_ANY && entry->m_country != entryCountry)
            continue;
        if (entryTable != TMC_ANY && (unsigned char)table != TMC_ANY && entry->m_table != entryTable)
            continue;
        if (entryService == TMC_ANY || (unsigned char)service == TMC_ANY || entry->m_service == entryService)
            return entry->m_selection & selection;
    }
    return 0;
}

void tmcReleaseMappings(TmcSourceList *const list)
{
    unsigned i;
    for (i = 0; i < list->m_mappingCount; i++) {
        TmcSourceMapping *const mapping = &list->m_mappings[i];
        mapping->m_stale = 0;
        if (mapping->m_mode == 2) {
            const int state = mapping->m_state.m_state;
            if (state == 2 || state == 3)
                mapping->m_state.m_state = 1;
        }
    }
}

int tmcNextListSource(TmcSourceList *const list, TmcSourceCursor *const cursor)
{
    if (tmcCheckSources(list) < 0 || !list->m_count || list->m_state != 2)
        return -1;
    if (cursor->m_version != list->m_version || cursor->m_index < 0 || cursor->m_index >= TMC_MAX_SOURCES - 1 ||
        cursor->m_index >= list->m_count - 1)
        return -1;
    cursor->m_index++;
    cursor->m_entry = list->m_entries[cursor->m_index];
    cursor->m_version = list->m_version;
    return 1;
}

int tmcAddSource(TmcSourceList *const list, const TmcSourceEntry *const entry)
{
    if (tmcCheckSources(list) < 0)
        return -10;
    if (list->m_count >= TMC_MAX_SOURCES) {
        tmcTrace(&tmcTraceInfo, s_listFull, list->m_count);
        return -20;
    }
    list->m_entries[list->m_count] = *entry;
    list->m_entries[list->m_count].m_data = 0;
    return ++list->m_count;
}

int tmcReplaceSource(TmcSourceList *const list, const TmcSourceEntry *const entry)
{
    if (tmcCheckSources(list) < 0)
        return -10;
    if (list->m_updateIndex < 0)
        return -11;
    if (list->m_updateIndex >= list->m_count) {
        list->m_changed = 1;
        list->m_state = -1;
        const int result = tmcAddSource(list, entry);
        list->m_updateIndex = list->m_count;
        return result;
    }
    if (memcmp(entry, &list->m_entries[list->m_updateIndex], sizeof(*entry))) {
        list->m_changed = 1;
        list->m_state = -1;
        list->m_entries[list->m_updateIndex] = *entry;
        list->m_entries[list->m_updateIndex].m_data = 0;
        return ++list->m_updateIndex;
    }
    return ++list->m_updateIndex;
}

void tmcClearSources(TmcSourceList *const list)
{
    unsigned i;
    for (i = 0; i < TMC_MAX_SOURCES; i++)
        tmcResetSource(&list->m_entries[i]);
    list->m_state = -1;
    list->m_count = 0;
    list->m_version = 0;
    list->m_mappingCount = 0;
}

int tmcNextSourceMapping(unsigned *const index, TmcSourceMapping *const mapping)
{
    if (!index || !mapping)
        return -1;
    if (tmcNextListMapping(tmcSourceList(), index, mapping))
        return 1;
    return 0;
}

int tmcFirstSourceMapping(unsigned *const index, TmcSourceMapping *const mapping)
{
    if (!index || !mapping)
        return -1;
    if (tmcFirstListMapping(tmcSourceList(), index, mapping))
        return 1;
    return 0;
}

unsigned tmcSelectionOfSource(const unsigned selection, const unsigned sources, const int country, const int table,
                           const int service, const TmcService *decoder)
{
    int decoderCountry = TMC_ANY;
    int decoderTable = TMC_ANY;
    int decoderService = TMC_ANY;
    if (decoder) {
        decoderCountry = decoder->m_country;
        decoderTable = decoder->m_table;
        decoderService = decoder->m_service;
    }
    return tmcSelectionOf(tmcSourceList(), selection, sources, country, table, service, decoderCountry, decoderTable, decoderService);
}

int tmcSetSourceData(TmcSourceList *const list, const int index, const int data)
{
    if (index < 0 || index > TMC_MAX_SOURCES || index >= list->m_count)
        return -1;
    if (tmcSourceListLocked() || !tmcSourceListValid())
        return -1;
    list->m_entries[index].m_data = data;
    return data;
}

int tmcGetSource(TmcSourceList *const list, const int index, TmcSourceEntry *const entry)
{
    if (!entry || index < 0 || index >= TMC_MAX_SOURCES)
        return -1;
    memset(entry, 0, sizeof(*entry));
    if (!list->m_count)
        return -1;
    *entry = list->m_entries[index];
    const int next = index + 1;
    return next < TMC_MAX_SOURCES && next < list->m_count ? next : 0;
}

void tmcFormatGroups(const TmcSourceEntry *const entry, char *text, unsigned size)
{
    unsigned mask;
    if (!text)
        return;
    for (mask = 8; mask && size > 1; mask >>= 1, size--) {
        if (entry->m_groups & mask) {
            if (entry->m_groupValues & mask)
                *text++ = '1';
            else
                *text++ = '0';
        } else {
            *text++ = '.';
        }
    }
    *text = 0;
}

void tmcDumpSources(TmcSourceList *const list, const char *name)
{
    int i;
    if (tmcCheckSources(list) < 0)
        return;
    if (list->m_state != 2)
        return;
    if (!name)
        name = s_empty;
    if (!list->m_count) {
        tmcTrace(&tmcTraceInfo, s_dumpEmpty, name);
        return;
    }
    if (tmcTraceEnabled(&tmcTraceInfo)) {
        tmcTrace(&tmcTraceInfo, s_dumpStart, name);
        for (i = 0; i < list->m_count;) {
            char groups[8];
            tmcFormatGroups(&list->m_entries[i], groups, 5);
            tmcTrace(&tmcTraceInfo, s_dumpEntry, i, list->m_entries[i].m_selection, list->m_entries[i].m_source, list->m_entries[i].m_unique, list->m_entries[i].m_sourceCountry,
                     list->m_entries[i].m_sourceTable, list->m_entries[i].m_sourceService, list->m_entries[i].m_country, list->m_entries[i].m_table, list->m_entries[i].m_service,
                     list->m_entries[i].m_programme, list->m_entries[i].m_serviceKey, groups, list->m_entries[i].m_data);
            i++;
            if (i >= TMC_MAX_SOURCES)
                break;
        }
        tmcTrace(&tmcTraceInfo, s_dumpEnd);
    }
}

int tmcIsIdentity(TmcSourceList *const list, const int index)
{
    int result = 0;
    const TmcSourceEntry *const entry = &list->m_entries[index];
    if (isEqual(entry->m_sourceCountry, TMC_ANY) && isEqual(entry->m_country, TMC_ANY) && isEqual(entry->m_sourceTable, 0) &&
        isEqual(entry->m_table, TMC_ANY)) {
        if (isEqual(entry->m_sourceService, TMC_ANY))
            result = 0;
        else if (isEqual(entry->m_sourceService, entry->m_service))
            result = 1;
    }
    return result;
}

int tmcIsTranslation(TmcSourceList *const list, const int index)
{
    int result = 0;
    int sourceOpen = 0;
    if (isEqual(list->m_entries[index].m_sourceCountry, TMC_ANY) || isEqual(list->m_entries[index].m_sourceTable, TMC_ANY) ||
        isEqual(list->m_entries[index].m_sourceService, TMC_ANY))
        sourceOpen = 1;
    int open = 0;
    if (isEqual(list->m_entries[index].m_country, TMC_ANY) || isEqual(list->m_entries[index].m_table, TMC_ANY) ||
        isEqual(list->m_entries[index].m_service, TMC_ANY))
        open = 1;
    const int hasCountry = list->m_entries[index].m_sourceCountry != 0;
    const int sameCountry = list->m_entries[index].m_sourceCountry == list->m_entries[index].m_country;
    int differs = 0;
    if (list->m_entries[index].m_sourceTable != list->m_entries[index].m_table ||
        list->m_entries[index].m_sourceService != list->m_entries[index].m_service)
        differs = 1;
    if (!sourceOpen) {
        if (!open) {
            if (hasCountry) {
                if (sameCountry) {
                    if (differs)
                        result = 1;
                }
            }
        }
    }
    return result;
}

int tmcIsTableSearch(TmcSourceList *const list, const int index)
{
    int result = 0;
    int complete = 0;
    if (list->m_entries[index].m_sourceCountry != TMC_ANY && list->m_entries[index].m_sourceService != TMC_ANY)
        complete = 1;
    const int hasCountry = list->m_entries[index].m_sourceCountry != 0;
    const int noTable = list->m_entries[index].m_sourceTable == 0;
    const int hasTable = list->m_entries[index].m_table != 0;
    int sameCountry = 0;
    if (isEqual(list->m_entries[index].m_country, TMC_ANY) ||
        isEqual(list->m_entries[index].m_country, list->m_entries[index].m_sourceCountry))
        sameCountry = 1;
    int sameService = 0;
    if (isEqual(list->m_entries[index].m_service, TMC_ANY) ||
        isEqual(list->m_entries[index].m_service, list->m_entries[index].m_sourceService))
        sameService = 1;
    if (complete) {
        if (hasCountry) {
            if (noTable) {
                if (hasTable) {
                    if (sameCountry) {
                        if (sameService)
                            result = 1;
                    }
                }
            }
        }
    }
    return result;
}

int tmcHasMapping(TmcSourceList *const list, const int index)
{
    int result = 0;
    if (list->m_entries[index].m_selection && list->m_entries[index].m_source &&
        (tmcIsIdentity(list, index) || tmcIsTranslation(list, index) || tmcIsTableSearch(list, index)))
        result = 1;
    if ((list->m_entries[index].m_sourceTable == 0) != (list->m_entries[index].m_serviceKey <= 7))
        result = 0;
    return result;
}

void tmcCreateMapping(TmcSourceList *const list, const int index, TmcSourceMapping *const mapping)
{
    memset(mapping, 0, sizeof(*mapping));
    mapping->m_sourceCountry = list->m_entries[index].m_sourceCountry;
    mapping->m_sourceTable = list->m_entries[index].m_sourceTable;
    mapping->m_sourceService = list->m_entries[index].m_sourceService;
    mapping->m_country = list->m_entries[index].m_country;
    mapping->m_table = list->m_entries[index].m_table;
    mapping->m_service = list->m_entries[index].m_service;
}

int tmcReadMappingState(TmcSourceList *const list, const int index, int *const programme, int *const state)
{
    TmcSourceMapping mapping;
    const int found = tmcFindMapping(list, list->m_entries[index].m_sourceCountry, list->m_entries[index].m_sourceTable,
                                  list->m_entries[index].m_sourceService, &mapping);
    if (found) {
        if (mapping.m_state.m_state > 1) {
            const int key = (unsigned char)(mapping.m_state.m_programme >> 5);
            if (key == list->m_entries[index].m_serviceKey) {
                *programme = mapping.m_state.m_programme & 31;
                *state = mapping.m_state.m_state;
            }
        }
    }
    return found;
}

void tmcMarkMappings(TmcSourceList *const list)
{
    unsigned i;
    for (i = 0; i < list->m_mappingCount; i++)
        list->m_mappings[i].m_stale = 1;
}

int tmcStoreMapping(TmcSourceList *const list, const TmcSourceMapping *const mapping, const int add)
{
    unsigned i;
    for (i = 0; i < list->m_mappingCount; i++) {
        TmcSourceMapping *const entry = &list->m_mappings[i];
        if (isEqual(entry->m_sourceCountry, mapping->m_sourceCountry) && isEqual(entry->m_sourceTable, mapping->m_sourceTable) &&
            isEqual(entry->m_sourceService, mapping->m_sourceService) && isEqual(entry->m_country, mapping->m_country) &&
            isEqual(entry->m_table, mapping->m_table) && isEqual(entry->m_service, mapping->m_service)) {
            int result;
            if (tmcSameState(&entry->m_state, &mapping->m_state)) {
                result = 1;
            } else {
                *entry = *mapping;
                result = 2;
            }
            entry->m_stale = 0;
            return result;
        }
    }
    if (add) {
        if (list->m_mappingCount < TMC_MAX_SOURCES) {
            TmcSourceMapping *const entry = &list->m_mappings[list->m_mappingCount++];
            *entry = *mapping;
            entry->m_stale = 0;
            return 3;
        }
    }
    return 0;
}

int tmcChangeSourceMapping(const TmcSourceMapping *const mapping)
{
    if (!mapping)
        return -1;
    if (tmcChangeMapping(tmcSourceList(), mapping))
        return 1;
    return 0;
}

void tmcRemoveMappings(TmcSourceList *const list, const int all)
{
    unsigned i = list->m_mappingCount;
    unsigned count;
    int remove;
    while (i-- && isStale(&list->m_mappings[i])) {
        list->m_mappingCount = i;
        if (!all)
            return;
    }
    remove = 1;
    count = 0;
    for (i = 0; i < list->m_mappingCount; i++) {
        const TmcSourceMapping *const mapping = &list->m_mappings[i];
        (void)&remove;
        if ((flagsOf(mapping) & TMC_MAPPING_STALE) && remove) {
            tmcTrace(&tmcTraceRoute, s_removeMapping, mapping->m_sourceCountry, mapping->m_sourceTable, mapping->m_sourceService, mapping->m_country,
                         mapping->m_table, mapping->m_service, tmcModeName(mapping->m_mode), mapping->m_mode);
            remove = all;
        } else {
            if (count != i)
                list->m_mappings[count] = *mapping;
            count++;
        }
    }
    list->m_mappingCount = count;
}

int tmcSetMapping(TmcSourceList *const list, const TmcSourceMapping *const mapping)
{
    const char *text = s_unknown;
    int result = tmcStoreMapping(list, mapping, 1);
    if (!result) {
        tmcRemoveMappings(list, 0);
        result = tmcStoreMapping(list, mapping, 1);
    }
    switch (result) {
    case 0:
        tmcTrace(&tmcTraceWarning, s_addMapping, s_failed, mapping->m_sourceCountry, mapping->m_sourceTable,
                 mapping->m_sourceService, mapping->m_country, mapping->m_table, mapping->m_service,
                 tmcModeName(mapping->m_mode), mapping->m_mode);
        return 0;
    case 1:
        return 1;
    case 2:
        text = s_changed;
        break;
    case 3:
        text = s_new;
        break;
    }
    tmcTrace(&tmcTraceRoute, s_addMapping, text, mapping->m_sourceCountry, mapping->m_sourceTable, mapping->m_sourceService,
             mapping->m_country, mapping->m_table, mapping->m_service, tmcModeName(mapping->m_mode), mapping->m_mode);
    return 1;
}

void tmcUpdateMappings(TmcSourceList *const list)
{
    int i;
    if (tmcCheckSources(list) < 0)
        return;
    if (!list->m_count) {
        tmcTrace(&tmcTraceInfo, s_listEmpty);
        return;
    }
    if (list->m_state != 2) {
        tmcTrace(&tmcTraceInfo, s_listIncomplete);
        return;
    }
    tmcMarkMappings(list);
    for (i = 0; i < list->m_count; i++) {
        if (tmcHasMapping(list, i)) {
            TmcSourceMapping mapping;
            tmcCreateMapping(list, i, &mapping);
            if (!list->m_entries[i].m_sourceTable) {
                int programme = 0;
                int state = 1;
                tmcReadMappingState(list, i, &programme, &state);
                mapping.m_mode = 2;
                mapping.m_state.m_state = state;
                mapping.m_state.m_programme = (list->m_entries[i].m_serviceKey << 5) | programme;
            } else if (isDifferent(list->m_entries[i].m_sourceTable, list->m_entries[i].m_table)) {
                mapping.m_mode = 1;
            }
            tmcSetMapping(list, &mapping);
        }
    }
    tmcRemoveMappings(list, 1);
}

void tmcInstallDefaultSources(TmcSourceList *const list, const int keep)
{
    if (keep)
        return;
    tmcClearSources(list);
    tmcTrace(&tmcTraceInfo, s_installDefault);
    unsigned services = activeReceiver->m_services;
    if (!services)
        services = TMC_SERVICE_TUNER | TMC_SERVICE_PAY | TMC_SERVICE_SATELLITE | TMC_SERVICE_ONLINE;
    if (bitOf(services, 6)) {
        if (activeReceiver->m_state == 2)
            tmcAddSource(list, &onlineSource);
    }
    if (activeReceiver->m_state == 1) {
        if (bitOf(services, 1))
            tmcAddSource(list, &tunerSource);
    }
    if (activeReceiver->m_state == 1) {
        if (bitOf(services, 1)) {
            tmcAddSource(list, &franceSource);
            tmcAddSource(list, &britainSource);
        }
    }
    if (!list->m_count)
        tmcTrace(&tmcTraceInfo, s_defaultEmpty);
    tmcCompleteSources(list);
}

int tmcEndSourceUpdate(TmcSourceList *const list)
{
    int result;
    if (list->m_updateIndex <= 0) {
        tmcClearSources(list);
    } else if (list->m_updateIndex != list->m_count) {
        list->m_count = list->m_updateIndex;
        list->m_changed = 1;
    }
    if (list->m_state != 2 || list->m_changed) {
        tmcCompleteSources(list);
        tmcTrace(&tmcTraceInfo, s_initialiseDriver);
        tmcInitialiseDriver(1);
        result = 1;
    } else {
        if (tmcTraceEnabled(&tmcTraceDebug))
            tmcDumpSources(list, s_noChange);
        result = 0;
    }
    list->m_updateIndex = -1;
    return result;
}

int tmcParseGroups(TmcSourceEntry *const entry, const char *text)
{
    entry->m_groups = 0;
    entry->m_groupValues = 0;
    if (!text)
        return 0;
    unsigned groups = 0;
    unsigned values = 0;
    while (*text) {
        const char bit = *text++;

        switch (bit) {
        case '1': groups = (groups << 1) | 1; values = (values << 1) | 1; break;
        case '0': groups = (groups << 1) | 1; values <<= 1; break;
        default: groups <<= 1; values <<= 1; break;
        }
    }
    entry->m_groups = groups & 15;
    entry->m_groupValues = values & entry->m_groups;
    return 1;
}
