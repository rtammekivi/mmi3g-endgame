/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset -fno-builtin-memcpy -fno-builtin-memcmp */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memcmp=0x0804b44c */
#pragma interface
#include "CTmcRdsDriver.h"
#include "tmcLogic.h"
#include "tmcSystem.h"

struct STmcIdentifiers {
    short m_region;
    char m_first[4];
    char m_second[4];
    unsigned char m_pad;
    unsigned char m_flags;
};

extern unsigned char tmcNextIdentifiers __asm__("d_09c9a284");
extern STmcIdentifiers tmcIdentifiers[4] __asm__("d_09c9a286");

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memcpy(void *destination, const void *source, unsigned size);
extern "C" int memcmp(const void *left, const void *right, unsigned size);
void *tmcRegions() __asm__("FUN_0825f94c");
int tmcFindRegion(void *regions, int source, int country, int service, int table, const STmcResolvedKey *key) __asm__("FUN_0826ce4c");
int navCountryFlags(short table, short country) __asm__("FUN_08eaae50");
short tmcAddRegion(int source, int country, int table, int service, int region, const STmcResolvedKey *key) __asm__("FUN_08252e44");
short tmcRegionOf(int source, int country, int table, int service, const STmcResolvedKey *key) __asm__("FUN_08252fac");
short tmcAddKnownRegion(int country, int service, int table, int source, const STmcResolvedKey *key, int isChecked) __asm__("FUN_0826ce60");
void tmcAddIdentifiers(const char *data, int region, int isFirst) __asm__("FUN_0826d1e4");
int tmcIsNewCode(int region, int code) __asm__("FUN_0825119c");
int tmcResetRegion(int region) __asm__("FUN_08254120");
void tmcAddMessage(int region, int time, int type, int first, int second) __asm__("FUN_08254780");
void tmcSetRegionTime(int region, int time, int local, int zone) __asm__("FUN_082511d8");
int tmcCompleteIdentifiers(short region, const char *identifiers) __asm__("FUN_082507c0");
void tmcGroupTime(const unsigned char *data, int *local, int *utc, int *zone) __asm__("FUN_0826d088");
int tmcAddGroup(int code, int service, int table, const unsigned char *data, int time, int source, const STmcResolvedKey *key, short region)
    __asm__("FUN_0826cf10");
int tmcAddTime(int code, int service, int table, const unsigned char *data, int time, int source, const STmcResolvedKey *key)
    __asm__("FUN_0826d138");

static inline int isUnknown(int flags)
{
    return !((flags >> 1) & 1);
}

short tmcAddKnownRegion(int country, int service, int table, int source, const STmcResolvedKey *key, int isChecked)
{
    int region = tmcFindRegion(tmcRegions(), source, country, service, table, key);
    if (!region)
        return -32768;
    if (isChecked) {
        if (key) {
            if (isUnknown(navCountryFlags(key->m_table, key->m_country)))
                return -32768;
        } else {
            if (isUnknown(navCountryFlags(service, country)))
                return -32768;
        }
    }
    return tmcAddRegion(source, country, table, service, region, key);
}

int tmcAddGroup(int code, int service, int table, const unsigned char *data, int time, int source, const STmcResolvedKey *key, short region)
{
    int country = ((unsigned)code >> 12) & 15;
    int type = data[0] & 31;
    int first = (data[1] << 8) | data[2];
    int second = (data[3] << 8) | data[4];
    bool isAll = region == -32767;
    if (region <= 0)
        region = tmcRegionOf(source, country, table, service, key);
    switch (type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 0:
        return 0;
    case 7:
        return 0;
    case 16:
        return 0;
    case 17:
    case 18:
        return 3;
    case 19:
        return 2;
    case 20:
        tmcAddIdentifiers((const char *)data + 1, region, 0);
        return 1;
    case 21:
        tmcAddIdentifiers((const char *)data + 1, region, 1);
        return 1;
    case 22:
    case 23:
    case 24:
    case 25:
        return 1;
    case 26:
        return 1;
    case 27:
        return 2;
    case 28:
    case 29:
    case 30:
    case 31:
        return 3;
    default:
        return 0;
    }
    if (!service && (!key || !key->m_table))
        return 0;
    if (region <= 0) {
        region = tmcAddKnownRegion(country, service, table, source, key, !isAll);
        if (region <= 0)
            return 0;
    }
    if (tmcIsNewCode(region, code))
        tmcResetRegion(region);
    tmcAddMessage(region, time, type, first, second);
    return 0;
}

void tmcGroupTime(const unsigned char *data, int *local, int *utc, int *zone)
{
    int seconds = 0;
    int offset = 0;
    if (data) {
        int head = data[0];
        unsigned second = (data[1] << 8) | data[2];
        unsigned third = (data[3] << 8) | data[4];
        int day = ((head & 3) << 15) | (second >> 1);
        int hour = ((second & 1) << 4) | ((third >> 12) & 15);
        int minute = (third >> 6) & 63;
        seconds = ((day * 24 + hour) * 60 + minute - 58445280) * 60;
        offset = third & 31;
        if ((third >> 5) & 1)
            offset = -offset;
    }
    if (utc)
        *utc = seconds;
    if (zone)
        *zone = offset;
    if (local)
        *local = seconds + offset * 1800;
}

int tmcAddTime(int code, int service, int table, const unsigned char *data, int time, int source, const STmcResolvedKey *key)
{
    if (data) {
        int region = tmcRegionOf(source, ((unsigned)code >> 12) & 15, table, service, key);
        if (region > 0) {
            int utc;
            int zone;
            tmcGroupTime(data, 0, &utc, &zone);
            zone *= 1800;
            tmcSetRegionTime(region, time, utc, zone);
        }
    }
    return 0;
}

void tmcAddIdentifiers(const char *data, int region, int isFirst)
{
    if (!data)
        return;
    if (region <= 0)
        return;
    STmcIdentifiers *identifiers = 0;
    unsigned i;
    for (i = 0; i < 4; i++) {
        if (tmcIdentifiers[i].m_region == region) {
            identifiers = &tmcIdentifiers[i];
            break;
        }
    }
    int isKnown = 0;
    if (isBoth(identifiers != 0, isFirst != 0) && ((identifiers->m_flags >> 1) & 1)) {
        if (!memcmp(identifiers->m_second, data, 4)) {
            isKnown = 1;
        } else {
            memset(identifiers, 0, sizeof(*identifiers));
            identifiers = 0;
        }
    }
    if (isBoth(identifiers != 0, isFirst == 0) && (identifiers->m_flags & 1)) {
        if (!memcmp(identifiers->m_first, data, 4)) {
            isKnown = 1;
        } else {
            memset(identifiers, 0, sizeof(*identifiers));
            identifiers = 0;
        }
    }
    if (isEither(identifiers == 0, !isKnown)) {
        if (!identifiers) {
            identifiers = &tmcIdentifiers[tmcNextIdentifiers];
            tmcNextIdentifiers++;
            if (tmcNextIdentifiers > 3)
                tmcNextIdentifiers = 0;
            memset(identifiers, 0, sizeof(*identifiers));
            identifiers->m_region = region;
        }
        if (isFirst) {
            memcpy(identifiers->m_second, data, 4);
            identifiers->m_flags |= 2;
        } else {
            memcpy(identifiers->m_first, data, 4);
            identifiers->m_flags |= 1;
        }
    }
    for (i = 0; i < 4; i++) {
        STmcIdentifiers *entry = &tmcIdentifiers[i];
        if (entry->m_flags == 3 && tmcCompleteIdentifiers(entry->m_region, entry->m_first) > 0)
            entry->m_flags |= 4;
    }
}

int tmcServiceKey(unsigned short code, int service)
{
    if (tmcConfig->m_locationTableOverlay == 1) {
        int country = ((unsigned)code >> 12) & 15;
        if (isEither(country == 0, service == 0))
            return 0;
        return service * 16 + country;
    }
    return code;
}
