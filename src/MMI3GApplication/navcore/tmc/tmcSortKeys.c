/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __udivsi3_i4=0x0804a33c */
#include "tmcDataManager.h"
#include "tmcLocations.h"

extern const char s_noStartEnd[] __asm__("s_0942dbb8");
extern const char s_noCoordinates[] __asm__("s_0942dc00");
extern const char s_notSet[] __asm__("s_0942dc24");
extern const char s_noNeed[] __asm__("s_0942dc4c");
extern const char s_noType[] __asm__("s_0942dc70");
extern const char s_noKeys[] __asm__("s_0942dc9c");

enum {
    TMC_KEY_TYPE = 0,
    TMC_KEY_ROAD_NUMBER = 1,
    TMC_KEY_ROAD_LETTERS = 2,
    TMC_KEY_ROAD = 3,
    TMC_KEY_AREA = 7,
    TMC_KEY_FROM = 8,
    TMC_KEY_TO = 9,
    TMC_KEY_FIRST_LINE = 10,
    TMC_KEY_SECOND_LINE = 11
};

enum { TMC_COUNTRY_SPAIN = 0x4553 };

typedef struct TmcWantedKeys {
    int m_road;
    int m_type;
    int m_area;
} TmcWantedKeys;

typedef struct TmcPosition {
    short m_angle;
    int m_x;
    int m_y;
} TmcPosition;

extern const short *tmcCharacterTypes __asm__("d_09a610f0");
extern const short *tmcUpperCase __asm__("d_09a610f8");

int tmcSetSortKey(TmcMessageStorage *storage, TmcStoredMessage *message, int key, unsigned value) __asm__("FUN_08d65320");
int tmcSetCoordinate(TmcMessageStorage *storage, TmcStoredMessage *message, int index, const TmcPosition *position)
    __asm__("FUN_08d65274");
int tmcHasArea(TmcMessageStorage *storage, const TmcStoredMessage *message) __asm__("FUN_080fb080");
void tmcClearPosition(TmcPosition *position) __asm__("FUN_080d4288");
void tmcSetAngle(TmcCoordinates *coordinates, int x, int y) __asm__("FUN_0827c3b8");
void tmcFillPosition(TmcPosition *position, int x, int y, unsigned short angle) __asm__("FUN_0825c3ec");
int tmcNumber(const char *text) __asm__("FUN_08edb75e");
int tmcParseNumber(const char *text, char **end, int base) __asm__("FUN_08049dfc");

void tmcSplitRoadNumber(unsigned text, unsigned countryCode, unsigned tableNumber, unsigned isoCode, int *number,
                        int *letters) __asm__("FUN_0825c8e8");
int tmcSetRoadKeys(TmcMessageStorage *storage, TmcStoredMessage *message, unsigned text, unsigned countryCode,
                   unsigned tableNumber, unsigned isoCode) __asm__("FUN_0825ca38");
int tmcSetNameKeys(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message, unsigned isoCode,
                   TmcWantedKeys *wanted) __asm__("FUN_0825cad0");

void tmcSetPosition(TmcMessageStorage *const storage, const TmcMessage *const source,
                    const TmcAffectedLocationTable *const affected, TmcStoredMessage *const message)
{
    TmcCoordinates first;
    TmcCoordinates second;
    TmcPosition position;
    const unsigned countryCode = source->m_countryCode;
    const unsigned tableNumber = source->m_tableNumber;
    unsigned sum;
    unsigned count;
    unsigned i;
    if (!affected->m_count) {
        tmcTrace(&tmcTraceInfo, s_noStartEnd, tmcStorageIdOf(storage, message));
        return;
    }
    sum = 0;
    count = 0;
    for (i = 0; i < 2; i++) {
        const int end = i != 0;
        int index = 0;
        if (i == 0)
            index = affected->m_count - 1;
        if (tmcReadCoordinates(countryCode, tableNumber, (unsigned short)affected->m_locations[index], &first, &second)) {
            tmcTrace(&tmcTraceInfo, s_noCoordinates, tmcStorageIdOf(storage, message), i);
            tmcClearPosition(&position);
            if (!tmcSetCoordinate(storage, message, end, &position))
                tmcTrace(&tmcTraceInfo, s_notSet, tmcStorageIdOf(storage, message), end);
        } else {
            TmcCoordinates *const coordinates = tmcAffectedCoordinates(affected->m_flags[index], &first, &second);
            if (!coordinates) {
                tmcTrace(&tmcTraceInfo, s_noNeed, tmcStorageIdOf(storage, message), i);
            } else {
                tmcSetAngle(coordinates, coordinates->m_x, coordinates->m_y);
                sum += coordinates->m_angle;
                count++;
                tmcFillPosition(&position, coordinates->m_x, coordinates->m_y, sum / count);
                if (!tmcSetCoordinate(storage, message, end, &position))
                    tmcTrace(&tmcTraceInfo, s_notSet, tmcStorageIdOf(storage, message), end);
            }
        }
    }
}

void tmcSplitRoadNumber(const unsigned text, const unsigned countryCode, const unsigned tableNumber,
                        const unsigned isoCode, int *const number, int *const letters)
{
    char buffer[225];
    unsigned short from;
    unsigned short to;
    unsigned char left;
    *letters = -1;
    if (!tmcReadText(countryCode, tableNumber, text, buffer, 224)) {
        buffer[224] = 0;
        for (from = 0, to = 0; buffer[from]; from++) {
            if (tmcCharacterTypes[buffer[from]] & 0x232)
                buffer[to++] = buffer[from];
        }
        buffer[to] = 0;
        if (buffer[0] == 'N' && isoCode == TMC_COUNTRY_SPAIN) {
            const int value = tmcNumber(buffer + 1);
            if (value) {
                *number = value;
                *letters = 'N' << 24;
                return;
            }
        }
        left = 4;
        for (from = 0; buffer[from]; from++) {
            if (tmcCharacterTypes[buffer[from]] & 0x20) {
                const int value = tmcParseNumber(buffer + from, 0, 10);
                if (!value) {
                    *number = -1;
                    return;
                }
                *letters <<= left * 8;
                *number = value;
                return;
            }
            if (left) {
                *letters <<= 8;
                *letters += tmcUpperCase[buffer[from]];
                left--;
            }
        }
    }
    *number = -1;
}

int tmcSetRoadKeys(TmcMessageStorage *const storage, TmcStoredMessage *const message, const unsigned text,
                   const unsigned countryCode, const unsigned tableNumber, const unsigned isoCode)
{
    int failed = 0;
    if (!storage->m_listUsed[3]) {
        if (!tmcSetSortKey(storage, message, TMC_KEY_ROAD, text))
            failed = 1;
    }
    if (!storage->m_listUsed[1]) {
        int number;
        int letters;
        tmcSplitRoadNumber(text, countryCode, tableNumber, isoCode, &number, &letters);
        failed += !tmcSetSortKey(storage, message, TMC_KEY_ROAD_NUMBER, number);
        failed += !tmcSetSortKey(storage, message, TMC_KEY_ROAD_LETTERS, letters);
    }
    return failed;
}

static __inline__ unsigned typeKey(const unsigned short locationClass, const unsigned short locationType,
                                   const unsigned short subtype)
{
    return (((locationClass << 12) + locationType) << 16) + subtype;
}

static __inline__ int isEnd(const TmcLocationName *const name)
{
    return (name->m_flags & 2) != 0;
}

static __inline__ int isReversed(const TmcMessage *const source)
{
    return source->m_bits & 2;
}

int tmcSetNameKeys(TmcMessageStorage *const storage, const TmcMessage *const source, TmcStoredMessage *const message,
                   const unsigned isoCode, TmcWantedKeys *const wanted)
{
    TmcLocationName names[16];
    int first;
    int second;
    int failed;
    int i;
    const int count = tmcLocationNames(source, names, 16);
    if (count <= 0)
        return 0;
    first = 1;
    second = 1;
    failed = 0;
    for (i = count; i; i--) {
        const TmcLocationName *const name = &names[i - 1];
        if (!(name->m_flags & 3)) {
            if (wanted->m_area && name->m_class == 3 && name->m_name) {
                wanted->m_area = 0;
                tmcSetSortKey(storage, message, TMC_KEY_AREA, name->m_name);
            }
            if (name->m_class == 2) {
                if (wanted->m_type) {
                    wanted->m_type = 0;
                    failed += !tmcSetSortKey(storage, message, TMC_KEY_TYPE,
                                             typeKey(name->m_class, name->m_type, name->m_subtype));
                }
                if (name->m_name) {
                    if (isReversed(source))
                        tmcSetSortKey(storage, message, TMC_KEY_FROM, name->m_name);
                    else
                        tmcSetSortKey(storage, message, TMC_KEY_FROM, name->m_secondName);
                }
                if (name->m_secondName) {
                    if (isReversed(source))
                        tmcSetSortKey(storage, message, TMC_KEY_TO, name->m_secondName);
                    else
                        tmcSetSortKey(storage, message, TMC_KEY_TO, name->m_name);
                }
            }
            if (wanted->m_road && name->m_roadNumber) {
                wanted->m_road = 0;
                failed += tmcSetRoadKeys(storage, message, name->m_roadNumber, source->m_countryCode,
                                         source->m_tableNumber, isoCode);
            }
        }
        if (isEnd(name)) {
            if (name->m_class == 1) {
                if (first) {
                    if (name->m_name) {
                        first = 0;
                        tmcSetSortKey(storage, message, TMC_KEY_FIRST_LINE, name->m_name);
                    }
                }
            }
        }
        if ((name->m_flags & 1) && name->m_class == 1 && name->m_name) {
            if (first) {
                first = 0;
                second = 0;
                tmcSetSortKey(storage, message, TMC_KEY_FIRST_LINE, name->m_name);
            } else if (second) {
                second = 0;
                tmcSetSortKey(storage, message, TMC_KEY_SECOND_LINE, name->m_name);
            }
        }
    }
    return failed == 0;
}

void tmcSetSortKeys(TmcMessageStorage *const storage, const TmcMessage *const source, TmcStoredMessage *const message,
                    const unsigned isoCode)
{
    TmcWantedKeys wanted;
    TmcLocation location;
    unsigned short locationClass;
    unsigned short locationType;
    unsigned short subtype;
    int failed = 0;
    const unsigned countryCode = source->m_countryCode;
    const unsigned tableNumber = source->m_tableNumber;
    wanted.m_road = storage->m_shortEntries;
    wanted.m_type = !storage->m_listUsed[0];
    wanted.m_area = tmcHasArea(storage, message) && !storage->m_listUsed[7];
    if (storage->m_singleLists) {
        if (!tmcSetNameKeys(storage, source, message, isoCode, &wanted))
            failed = 1;
    }
    if (wanted.m_area) {
        location.m_area = source->m_location;
        while (location.m_area) {
            if (tmcReadLocation(countryCode, tableNumber, location.m_area, &location))
                break;
            if (location.m_name && tmcIsRoad(location.m_type)) {
                wanted.m_area = 0;
                tmcSetSortKey(storage, message, TMC_KEY_AREA, location.m_name);
            }
        }
    }
    if (wanted.m_road || wanted.m_type) {
        unsigned road;
        int type;
        road = 0;
        location.m_line = source->m_location;
        type = 0;
        while (location.m_line) {
            if (tmcReadLocation(countryCode, tableNumber, location.m_line, &location)) {
                tmcTrace(&tmcTraceInfo, s_noType, tmcStorageIdOf(storage, message));
                return;
            }
            if (location.m_roadNumber)
                road = location.m_roadNumber;
            if (location.m_type)
                type = location.m_type;
        }
        if (wanted.m_road) {
            if (road)
                failed += tmcSetRoadKeys(storage, message, road, countryCode, tableNumber, isoCode);
        }
        if (wanted.m_type) {
            if (!tmcSplitType(type, &locationClass, &locationType, &subtype)) {
                if (!tmcSetSortKey(storage, message, TMC_KEY_TYPE, typeKey(locationClass, locationType, subtype)))
                    failed++;
            } else {
                failed++;
            }
        }
    }
    if (failed)
        tmcTrace(&tmcTraceInfo, s_noKeys, tmcStorageIdOf(storage, message), failed);
}
