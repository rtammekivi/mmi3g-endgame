/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
#include "tmcServiceMapping.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textNoFictive[] __asm__("s_0943167c");
extern const char textFictive[] __asm__("s_0943163c");
extern const char textSearch[] __asm__("s_094315a0");
extern const char textFound[] __asm__("s_094315c4");
extern const char textNotFound[] __asm__("s_09431614");
extern const char textMode[] __asm__("s_094316ac");
extern const char textNotEncrypted[] __asm__("s_094316cc");
extern const char textIgnored[] __asm__("s_094316f8");
extern const char textFutureUse[] __asm__("s_09431728");
extern const char textEncrypted[] __asm__("s_09431750");
extern const char textUnknownMode[] __asm__("s_0943177c");
extern const char textMissing[] __asm__("s_09431874");
extern const char textAvailable[] __asm__("s_094318b4");
extern const char textInvalidate[] __asm__("s_09431a84");
extern const char textTrue[] __asm__("s_09431aa8");
extern const char textFalse[] __asm__("s_09431ab0");
extern const char textInvalidated[] __asm__("s_09431ab8");

struct STmcEncryption {
    char m_0;
    unsigned char m_low : 3;
    unsigned char m_mode : 2;
};

int tmcTableCountry(int table) __asm__("FUN_082618c0");

int tmcSearchMapping(int country, int table, int service, STmcServiceMapping *const mapping, int *const toCountry, int *const toTable)
{
    STmcMappingIterator iterator;
    navTrace(&tmcDebug, textSearch, country, table, service);
    for (unsigned pass = 0; pass <= 1; pass++) {
        for (int result = tmcFirstMapping(&iterator, mapping); result > 0; result = tmcNextMapping(&iterator, mapping)) {
            if (mapping->m_kind == 2 && mapping->m_state && ((pass && mapping->m_country == 255) || mapping->m_country == country)
                && mapping->m_service == service) {
                int foundCountry = 0;
                int foundTable = 0;
                if (mapping->m_country != 255) {
                    foundCountry = mapping->m_country;
                } else if (mapping->m_toCountry != 255) {
                    if (mapping->m_toCountry == country)
                        foundCountry = country;
                } else if (pass) {
                    switch (tmcConfig->m_locationTableOverlay) {
                    case 2:
                        foundCountry = tmcTableCountry(table);
                        break;
                    case 1:
                        foundCountry = country;
                        break;
                    }
                }
                if (mapping->m_toTable != 255) {
                    if (mapping->m_toTable == table)
                        foundTable = table;
                } else if (pass) {
                    foundTable = table;
                }
                if (isBoth(foundCountry != 0, foundTable != 0)) {
                    *toCountry = foundCountry;
                    *toTable = foundTable;
                    navTrace(&tmcDebug, textFound, mapping->m_country, mapping->m_table, mapping->m_service, mapping->m_toCountry,
                             mapping->m_toTable, mapping->m_toService, *toCountry, foundTable);
                    return 1;
                }
            }
        }
    }
    navTrace(&tmcDebug, textNotFound);
    return 0;
}

int tmcMapFictiveTable(STmcResolvedKey *const key)
{
    STmcServiceMapping mapping;
    STmcMappingIterator iterator;
    for (int result = tmcFirstMapping(&iterator, &mapping); result > 0; result = tmcNextMapping(&iterator, &mapping)) {
        if (mapping.m_kind != 1)
            continue;
        if (mapping.m_country != key->m_country)
            continue;
        if (mapping.m_table != key->m_table)
            continue;
        if (mapping.m_service != key->m_service)
            continue;
        if (mapping.m_toCountry != mapping.m_country)
            continue;
        if (mapping.m_toService != mapping.m_service)
            continue;
        ((STmcServiceKey *)key)->m_table = mapping.m_toTable;
        navTrace(&tmcDebug, textFictive, key->m_number, mapping.m_toCountry, mapping.m_toTable, mapping.m_toService);
        return 1;
    }
    navTrace(&tmcDebug, textNoFictive);
    return 0;
}

int tmcEncryptionMode(const char *data, int *mode)
{
    navTrace(&tmcDebug, textMode, data);
    *mode = -1;
    switch (((const STmcEncryption *)data)->m_mode) {
    case 0:
        *mode = 0;
        navTrace(&tmcInfo, textNotEncrypted);
        return 1;
    case 1:
        navTrace(&tmcInfo, textIgnored);
        return 0;
    case 2:
        navTrace(&tmcInfo, textFutureUse);
        return 0;
    case 3:
        *mode = data[2] & 31;
        navTrace(&tmcInfo, textEncrypted, *mode);
        return 1;
    default:
        navTrace(&tmcInfo, textUnknownMode);
        return 0;
    }
}

int tmcIsDecodable(const STmcServiceEntry *const entry)
{
    if (entry->m_number < 0 || entry->m_encryption < 0 || !entry->m_country || !entry->m_table || entry->m_service < 0) {
        navTrace(&tmcDebug, textMissing, entry->m_country, entry->m_table, entry->m_service);
        return 0;
    }
    navTrace(&tmcDebug, textAvailable, entry->m_country, entry->m_table, entry->m_service);
    return 1;
}

int tmcInvalidate(STmcServiceEntry *entry)
{
    navTrace(&tmcDebug, textInvalidate, entry->m_country, entry->m_table, entry->m_service);
    int result = entry->revoke();
    STmcServiceMapping mapping;
    int toCountry;
    int toTable;
    if (tmcSearchMapping(entry->m_country, entry->m_table, entry->m_service, &mapping, &toCountry, &toTable)) {
        if ((unsigned)(mapping.m_state - 2) <= 1) {
            mapping.m_state = 1;
            tmcStoreMapping(&mapping);
        }
    }
    navTrace(&tmcDebug, textInvalidated, result ? textTrue : textFalse);
    return result;
}
