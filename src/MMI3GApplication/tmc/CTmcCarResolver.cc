/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memcpy -fno-builtin-memcmp -fno-builtin-labs */
/* asmtree-syms: memcpy=0x08049910 memcmp=0x0804b44c labs=0x08049574 */
#pragma interface
#include "tmcServiceMapping.h"
#include "tmcTrace.h"

extern const char textDecode[] __asm__("s_094314e8");
extern const char textTable[] __asm__("s_09431560");
extern const char textStoredTable[] __asm__("s_09431574");
extern const char textEncode[] __asm__("s_094317e8");
extern const char textCannotEncode[] __asm__("s_09431804");
extern const char textNoMatch[] __asm__("s_09431824");
extern const char textUpdating[] __asm__("s_0943184c");
extern const char textResolve[] __asm__("s_094318f8");
extern const char textResolved[] __asm__("s_09431914");
extern const char textResolveTime[] __asm__("s_09431944");
extern const char textResolvedTime[] __asm__("s_09431960");
extern const char textMap[] __asm__("s_09431990");
extern const char textMapped[] __asm__("s_094319a4");
extern const char textNotMapped[] __asm__("s_094319cc");
extern const char textNumber[] __asm__("s_094319ec");
extern const char textFoundNumber[] __asm__("s_09431a08");
extern const char textAge[] __asm__("s_09431a24");
extern const char textFoundAge[] __asm__("s_09431a40");
extern const char textMappedTable[] __asm__("s_09431a5c");
extern const char textFoundTable[] __asm__("s_09431a70");
extern const char textVerify[] __asm__("s_09431b9c");

extern "C" void *memcpy(void *destination, const void *source, unsigned size);
extern "C" int memcmp(const void *left, const void *right, unsigned size);
extern "C" long labs(long value);
int tmcServiceKey(unsigned short code, int service) __asm__("FUN_0826d368");
int tmcHasSource(int kind, int country, int table) __asm__("FUN_082560f0");
int tmcDecryptGroup(int number, const char *data) __asm__("FUN_0825f3d4");
void tmcGroupTime(const char *data, int *local, int *utc, int *zone) __asm__("FUN_0826d088");

static inline void setKey(STmcServiceKey *key, const STmcRdsGroup *group)
{
    key->m_country = (group->m_code >> 12) & 15;
    key->m_table = group->m_table;
    key->m_service = group->m_service;
}

int CTmcCarResolver::decode(const STmcRdsGroup *const group, int time, STmcResolvedKey *const result)
{
    setKey((STmcServiceKey *)result, group);
    result->m_number = 0xffff;
    navTrace(&tmcDebug, textDecode, result->m_country, result->m_table, result->m_service, time);
    if (group->m_table) {
        tmcMapFictiveTable(result);
        return 1;
    }
    unsigned key = tmcServiceKey(group->m_code, group->m_service);
    int kind = group->m_kind & 127;
    if (kind == 0) {
        if (!(group->m_data[0] & 63))
            return encode(key, group->m_data, time, result);
        return resolve(key, group->m_data, time, result);
    }
    if (kind == 1)
        return resolveTime(key, group->m_data, time, result);
    return 0;
}

int CTmcCarResolver::isStored(int key)
{
    for (unsigned i = 0; i <= 15; i++) {
        if (!m_recent[i].m_code)
            break;
        if (tmcServiceKey(m_recent[i].m_code, m_recent[i].m_service) == key)
            return 1;
    }
    return 0;
}

unsigned CTmcCarResolver::table(int key)
{
    navTrace(&tmcDebug, textTable, key);
    for (unsigned i = 0; i <= 15; i++) {
        if (!m_recent[i].m_code)
            break;
        if (tmcServiceKey(m_recent[i].m_code, m_recent[i].m_service) == key && !(m_recent[i].m_data[0] & 31)
            && (m_recent[i].m_data[1] & -32)) {
            unsigned table = (unsigned char)m_recent[i].m_data[3] >> 2;
            navTrace(&tmcDebug, textStoredTable, key, table);
            return table;
        }
    }
    return mappedTable(key);
}

int CTmcCarResolver::encode(unsigned key, const char *data, int time, STmcResolvedKey *const result)
{
    navTrace(&tmcDebug, textEncode, key, data, time);
    if (!data)
        return 0;
    if (!key)
        return 0;
    if (data[0] & 31)
        return 0;
    int table = (unsigned char)data[3] >> 2;
    int mode = -1;
    int toCountry = 0;
    int toTable = 0;
    unsigned index = find(key);
    if (!index) {
        if (!tmcEncryptionMode(data, &mode))
            return 0;
        index = allocate(key);
        if (!index)
            return 0;
    }
    STmcServiceEntry *const found = entry(index);
    if (!found)
        return 0;
    if (memcmp(found->m_data, data, 5)) {
        if (tmcEncryptionMode(data, &mode)) {
            clearEntry(index);
            memcpy(found->m_data, data, 5);
        } else {
            remove(index);
            return 0;
        }
    }
    found->m_time = time;
    STmcServiceMapping mapping;
    if (tmcSearchMapping(result->m_country, table, result->m_service, &mapping, &toCountry, &toTable) && mapping.m_kind == 2) {
        if (found->m_number != (unsigned char)(mapping.m_number >> 5)) {
            found->m_number = mapping.m_number >> 5;
            found->m_encryption = -1;
        }
    } else {
        mapping.m_kind = 0;
        found->m_number = -1;
    }
    if (!tmcEncryptionMode(data, &mode)) {
        remove(index);
        navTrace(&tmcInfo, textCannotEncode);
        return 0;
    }
    found->m_encryption = mode;
    found->m_country = toCountry;
    found->m_table = toTable;
    found->m_service = tmcServiceIdentifier(data);
    int kind = mapping.m_kind;
    if (kind != 2) {
        navTrace(&tmcDebug, textNoMatch);
        return 0;
    }
    if ((mapping.m_number & 31) != mode || mapping.m_state == 1) {
        navTrace(&tmcDebug, textUpdating);
        if (mode == 0)
            mapping.m_state = 3;
        else
            mapping.m_state = kind;
        mapping.m_number = (unsigned char)(mapping.m_number & -32) | mode;
        tmcStoreMapping(&mapping);
    }
    result->m_country = found->m_country;
    result->m_table = found->m_table;
    result->m_service = found->m_service;
    if (found->m_encryption)
        result->m_number = found->m_number * 32 + found->m_encryption;
    else
        result->m_number = 0;
    return 0;
}

static inline void setKey(STmcServiceKey *key, const STmcServiceEntry *entry)
{
    key->m_country = entry->m_country;
    key->m_table = entry->m_table;
    key->m_service = entry->m_service;
}

int CTmcCarResolver::resolve(unsigned key, const char *data, int time, STmcResolvedKey *const result)
{
    navTrace(&tmcDebug, textResolve, key, data, time);
    if (!data)
        return 0;
    if (!key)
        return 0;
    if (!(data[0] & 31))
        return 0;
    unsigned index = find(key);
    if (!index)
        return 0;
    STmcServiceEntry *const found = entry(index);
    if (!found)
        return 0;
    if (!tmcIsDecodable(found))
        return 0;
    int number = found->m_number * 32 + found->m_encryption;
    tmcDecryptGroup(number, data);
    setKey((STmcServiceKey *)result, found);
    result->m_number = number;
    navTrace(&tmcDebug, textResolved, key, data, time, result->m_country, result->m_table, result->m_service, result->m_number);
    return 1;
}

int CTmcCarResolver::resolveTime(unsigned key, const char *data, int time, STmcResolvedKey *const result)
{
    navTrace(&tmcDebug, textResolveTime, key, data, time);
    if (!data)
        return 0;
    unsigned index = find(key);
    if (!index)
        return 0;
    STmcServiceEntry *const found = entry(index);
    if (!found)
        return 0;
    if (!tmcIsDecodable(found))
        return 0;
    int local;
    int utc;
    int zone;
    tmcGroupTime(data, &local, &utc, &zone);
    int difference = local - time;
    if (zone != 0 || labs(difference) > 44098) {
        found->m_zone = zone;
    } else {
        if (difference < 0)
            difference -= 449;
        else
            difference += 449;
        int halfHours = difference / 1800;
        found->m_zone = halfHours;
    }
    result->m_country = found->m_country;
    result->m_table = found->m_table;
    result->m_service = found->m_service;
    result->m_number = found->m_number * 32 + found->m_encryption;
    navTrace(&tmcDebug, textResolvedTime, key, data, time, result->m_country, result->m_table, result->m_service, result->m_number);
    return 1;
}

int CTmcCarResolver::map(unsigned key, STmcResolvedKey *const result)
{
    int isMapped = 1;
    navTrace(&tmcDebug, textMap, key);
    if (!result->m_table) {
        unsigned index = find(key);
        if (index) {
            STmcServiceEntry *const found = entry(index);
            if (!found || !tmcIsDecodable(found)) {
                isMapped = 0;
            } else {
                result->m_country = found->m_country;
                result->m_table = found->m_table;
                result->m_service = found->m_service;
                result->m_number = found->m_number * 32 + found->m_encryption;
            }
        } else {
            isMapped = 0;
        }
    } else {
        tmcMapFictiveTable(result);
        if (tmcHasSource(32, result->m_country, result->m_table) <= 0)
            isMapped = 0;
    }
    if (isMapped)
        navTrace(&tmcDebug, textMapped, key, result->m_country, result->m_table, result->m_service, result->m_number);
    else
        navTrace(&tmcDebug, textNotMapped);
    return isMapped;
}

int CTmcCarResolver::number(unsigned key, short *const number)
{
    navTrace(&tmcDebug, textNumber, key);
    if (!key)
        return 0;
    unsigned index = find(key);
    if (!index)
        return 0;
    STmcServiceEntry *const found = entry(index);
    if (!found)
        return 0;
    if (!tmcIsDecodable(found))
        return 0;
    *number = found->m_number * 32 + found->m_encryption;
    navTrace(&tmcDebug, textFoundNumber, (unsigned short)*number);
    return 1;
}

int CTmcCarResolver::age(unsigned key, int time)
{
    navTrace(&tmcDebug, textAge, key, time);
    if (!key)
        return -1;
    unsigned index = find(key);
    if (!index)
        return -1;
    STmcServiceEntry *const found = entry(index);
    if (!found)
        return -1;
    int age = time - found->m_time;
    if (age < 0)
        age = 0;
    navTrace(&tmcDebug, textFoundAge, age);
    return age;
}

unsigned CTmcCarResolver::mappedTable(unsigned key)
{
    navTrace(&tmcDebug, textMappedTable, key);
    if (!key)
        return 0;
    unsigned index = find(key);
    if (!index)
        return 0;
    STmcServiceEntry *const found = entry(index);
    if (!found)
        return 0;
    unsigned table = found->m_data[3] >> 2;
    navTrace(&tmcDebug, textFoundTable, table);
    return table;
}

void CTmcCarResolver::restore()
{
    navTrace(&tmcDebug, textVerify);
    for (unsigned i = 1; i <= 63; i++) {
        STmcServiceEntry *const found = entry(i);
        if (found && found->isUsed() && found->m_encryption >= 0)
            tmcInvalidate(found);
    }
}
