/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
#include "mmiMostOrder.h"

typedef struct SKdvTarget {
    int m_0[7];
    STmcPosition m_position;
    int m_40[10];
} SKdvTarget;

typedef struct SKdvNameTarget {
    int m_values[75];
} SKdvNameTarget;

typedef struct SMostTripResult {
    int m_id;
    int m_type;
    int m_trip;
} SMostTripResult;

enum { TRIP_AMOUNT = 8, TRIP_RESULT = 130, VIA_KIND = 260, LONGITUDE_KIND = 124, LATITUDE_KIND = 123, INSERT_NOW = 255 };

extern const char s_foundVia[] __asm__("s_09a1fb14");
extern const char s_noVia[] __asm__("s_09a1fb3c");
extern const char s_noViaTrip[] __asm__("s_09a1fb64");
extern const char s_sameTarget[] __asm__("s_09a1fb8c");
extern const char s_copyTarget[] __asm__("s_09a1fbb8");
extern const char s_noEntry[] __asm__("s_09a1fbe8");
extern const char s_noTarget[] __asm__("s_09a1fc30");
extern const char s_noNumbers[] __asm__("s_09a1fc58");
extern const char s_noOldTarget[] __asm__("s_09a1fc80");
extern const char s_noAreas[] __asm__("s_09a1fca4");
extern const char s_notInserted[] __asm__("s_09a1fcc8");
extern const char s_noTrip[] __asm__("s_09a1fd08");
extern const char s_noPoiTrip[] __asm__("s_09a1fd38");
extern const char s_position[] __asm__("s_09a1fd60");
extern const char s_inserted[] __asm__("s_09a1fd8c");
extern const char s_noPoiTarget[] __asm__("s_09a1fd98");

void *memcpy(void *target, const void *source, unsigned size);
int insertSegment(int trip, int position, int target, int viaList, int navOption, short value) __asm__("FUN_08ed1cdc");
int findFreeNumbers(int trip, int *target, int *viaList, int *option) __asm__("FUN_08ed1628");
void setTripValid(unsigned trip, int isValid) __asm__("FUN_08ed1240");
int readNameTarget(int number, SKdvNameTarget *target) __asm__("FUN_08ecbd6c");
int writeNameTarget(int number, const SKdvNameTarget *target) __asm__("FUN_08ecbca8");
int deleteNameTarget(int number) __asm__("FUN_08ecbf08");
int readTarget(int number, SKdvTarget *target) __asm__("FUN_08ecb728");
int writeTarget(int number, const SKdvTarget *target) __asm__("FUN_08ecb604");
int deleteTarget(int number) __asm__("FUN_08ecb8b0");
void clearTarget(SKdvTarget *target) __asm__("FUN_08ecb83c");
int mostReadGuidance(const SMostTarget *target, SMostGuidance *guidance) __asm__("FUN_08ef5b7c");
int mostSetRouteOptions(const SMostGuidance *options, int number) __asm__("FUN_0939383c");
int mostSetVias(const SMostAreas *areas, int list) __asm__("FUN_09393c00");

int mostChangeTrip(SMostOwner *owner) __asm__("FUN_0939407c");

static inline int canInsert(const SMostTrip *trip, const SMostLocation *location)
{
    int kind;
    int isFound = 0;
    mostLastEntry(location, &kind, 0, 0);
    if (kind == VIA_KIND) {
        isFound = 1;
    } else {
        for (int i = 0; i < trip->m_amount; i++) {
            if (mostIsSameLocation(location, &trip->m_entries[i].m_target.m_location) == 1) {
                navTrace(&mostInfo, s_foundVia);
                isFound = 1;
                break;
            }
        }
    }
    if (!isFound)
        navTrace(&mostNotice, s_noVia);
    return isFound;
}

static inline void enableTrip(unsigned char number)
{
    mostGlobals.m_memory->m_tripStates[number - 1] = 1;
    setTripValid(number - 1, 1);
}

static inline int changeVia(SMostOwner *owner)
{
    SMostTarget *target = (SMostTarget *)owner->m_context->m_order->m_data;
    int freeNumber = 1;
    int i;
    for (i = 0; i < TRIP_AMOUNT; i++) {
        if (!mostGlobals.m_memory->m_tripStates[i]) {
            freeNumber = (unsigned char)(i + 1);
            break;
        }
    }
    if (freeNumber) {
        int current = (mostGlobals.m_memory->m_state & 0xff) - 1;
        int number = (unsigned char)freeNumber;
        SMostTrip *trip = &mostGlobals.m_memory->m_trips[current];
        if (!canInsert(trip, &target->m_location))
            return 0;
        SMostTripResult *result = (SMostTripResult *)mostOpenResult(owner);
        result->m_id = owner->m_context->m_order->m_id;
        result->m_type = TRIP_RESULT;
        if (mostAddDestination(&mostGlobals.m_memory->m_trips[number - 1], target, freeNumber)) {
            navTrace(&mostWarning, s_noViaTrip);
            result->m_trip = 0;
            mostSendResult(owner);
        } else {
            result->m_trip = freeNumber;
        }
        if (target->m_guidance.m_serial == INSERT_NOW) {
            int next = number - 1;
            for (i = 0; i < mostGlobals.m_memory->m_trips[next].m_amount; i++) {
                SMostGuidance options;
                SKdvNameTarget nameTarget;
                SKdvTarget linkTarget;
                int targetNumber;
                int viaList;
                int option;
                int isMissing;
                SMostAreas *areas = &mostGlobals.m_memory->m_trips[next].m_entries[i].m_areas;
                int isCopied = 0;
                for (int j = 0; j < mostGlobals.m_memory->m_trips[current].m_amount; j++) {
                    if (mostIsSameLocation(&mostGlobals.m_memory->m_trips[next].m_entries[i].m_target.m_location,
                            &mostGlobals.m_memory->m_trips[current].m_entries[j].m_target.m_location) != 1)
                        continue;
                    if (mostCleanTrips(&mostGlobals.m_memory->m_trips[next], &targetNumber)) {
                        navTrace(&mostWarning, s_noTarget);
                        return 0;
                    }
                    if (areas->m_amount > 0) {
                        isMissing = findFreeNumbers(next, 0, &viaList, &option);
                    } else {
                        viaList = -1;
                        isMissing = findFreeNumbers(next, 0, 0, &option);
                    }
                    if (isMissing) {
                        navTrace(&mostWarning, s_noNumbers);
                        return 0;
                    }
                    int oldNumber = mostGlobals.m_memory->m_trips[current].m_entries[j].m_destination;
                    if (oldNumber < 0) {
                        navTrace(&mostWarning, s_noOldTarget);
                        return 0;
                    }
                    if (oldNumber == targetNumber) {
                        navTrace(&mostNotice, s_sameTarget, oldNumber);
                    } else {
                        navTrace(&mostInfo, s_copyTarget, oldNumber, targetNumber);
                        readNameTarget(oldNumber, &nameTarget);
                        writeNameTarget(targetNumber, &nameTarget);
                        readTarget(oldNumber, &linkTarget);
                        writeTarget(targetNumber, &linkTarget);
                        mostReadGuidance(&mostGlobals.m_memory->m_trips[next].m_entries[i].m_target, &options);
                        mostSetRouteOptions(&options, option);
                        if (viaList != -1 && mostSetVias(areas, viaList)) {
                            navTrace(&mostWarning, s_noAreas);
                            return 0;
                        }
                    }
                    if (insertSegment(next, i, targetNumber, viaList, option, 0)) {
                        navTrace(&mostWarning, s_notInserted, next);
                        return 0;
                    }
                    mostGlobals.m_memory->m_trips[next].m_entries[i].m_destination = targetNumber;
                    isCopied = 1;
                    break;
                }
                if (!isCopied) {
                    navTrace(&mostWarning, s_noEntry);
                    return 0;
                }
            }
            enableTrip(freeNumber);
        }
        mostSendResult(owner);
        return 1;
    }
    return 0;
}

static inline int isPosition(const SMostTarget *target)
{
    if (!target->m_guidance.m_serial || (target->m_guidance.m_136 & 0xff))
        return 0;
    return target->m_location.m_entries[0].m_kind == LONGITUDE_KIND && (!target->m_location.m_entries[1].m_kind || target->m_location.m_entries[1].m_kind == LATITUDE_KIND);
}

static inline int changePoi(SMostOwner *owner)
{
    SMostTarget *target = (SMostTarget *)owner->m_context->m_order->m_data;
    int type = 0;
    int freeNumber = 0;
    int next;
    int i;
    int amount;
    if (isPosition(target)) {
        for (int i = 0; i < TRIP_AMOUNT; i++) {
            if (!mostGlobals.m_memory->m_tripStates[i]) {
                freeNumber = (unsigned char)(i + 1);
                break;
            }
        }
        SMostTripResult *result = (SMostTripResult *)mostOpenResult(owner);
        result->m_id = owner->m_context->m_order->m_id;
        result->m_type = TRIP_RESULT;
        result->m_trip = freeNumber;
        if (!freeNumber) {
            navTrace(&mostWarning, s_noTrip);
            mostSendResult(owner);
            return 1;
        }
        if (mostAddDestination(&mostGlobals.m_memory->m_trips[(unsigned char)freeNumber - 1], target, freeNumber)) {
            navTrace(&mostWarning, s_noPoiTrip);
            result->m_trip = 0;
            mostSendResult(owner);
            return 1;
        }
        if (target->m_guidance.m_serial == INSERT_NOW) {
            next = (unsigned char)freeNumber - 1;
            amount = mostGlobals.m_memory->m_trips[next].m_amount;
            for (i = 0; i < amount; i++) {
                STmcPosition position;
                SMostGuidance options;
                SKdvTarget linkTarget;
                SMostAreas areas;
                int targetNumber;
                int viaList;
                int option;
                if (mostCleanTrips(&mostGlobals.m_memory->m_trips[next], &targetNumber)) {
                    navTrace(&mostWarning, s_noPoiTarget);
                    result->m_trip = 0;
                    mostSendResult(owner);
                    return 0;
                }
                if (targetNumber == -1) {
                    navTrace(&mostWarning, s_noPoiTarget);
                    result->m_trip = 0;
                    mostSendResult(owner);
                    return 0;
                }
                deleteNameTarget(targetNumber);
                deleteTarget(targetNumber);
                mostReadGeoPosition(&position, &mostGlobals.m_memory->m_trips[next].m_entries[i].m_target.m_location);
                navTrace(&mostInfo, s_position, position.m_x, position.m_y);
                clearTarget(&linkTarget);
                memcpy(&linkTarget.m_position, &position, sizeof(STmcPosition));
                writeTarget(targetNumber, &linkTarget);
                mostReadGuidance(&mostGlobals.m_memory->m_trips[next].m_entries[i].m_target, &options);
                findFreeNumbers(next, 0, &viaList, &option);
                mostSetRouteOptions(&options, option);
                memcpy(&areas, &mostGlobals.m_memory->m_trips[next].m_entries[i].m_areas, sizeof(SMostAreas));
                mostSetVias(&areas, viaList);
                insertSegment(next, i, targetNumber, viaList, option, type);
                mostGlobals.m_memory->m_trips[next].m_entries[i].m_destination = targetNumber;
                navTrace(&mostNotice, s_inserted);
            }
            enableTrip(freeNumber);
        }
        mostSendResult(owner);
        return 1;
    }
    return 0;
}

int mostChangeTrip(SMostOwner *owner)
{
    if (changeVia(owner))
        return 1;
    return changePoi(owner);
}
