/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memmove=0x0804929c strncpy=0x0804b1ac strcmp=0x0804bcd4 atol=0x080493ec */
#include "mmiMost.h"

void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
void *memmove(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
int strcmp(const char *first, const char *second);
long atol(const char *text);

extern const char s_file[] __asm__("s_09918a18");
extern const char s_name[] __asm__("d_09918a90");
extern const char s_tripText[] __asm__("s_09918a98");
extern const char s_fileName[] __asm__("s_09918aa4");
extern const char s_tripText2[] __asm__("s_09918b00");

int assertFailed(const char *text, const char *file, const char *function, int line) __asm__("FUN_08e787bc");
int collectDestinations(int *destinations, int size, int first) __asm__("FUN_08ed6424");
int currentDestination() __asm__("FUN_08ed5fd8");
int currentTripIndex() __asm__("FUN_08ed1008");
int currentTable() __asm__("FUN_08ed0ae4");
int getTableMask(int *mask) __asm__("FUN_08ed09ac");
int getTableHeader(int table, int *header) __asm__("FUN_08ed08fc");

void mostResetTrip(SMostTrip *trip, int hasEntries)
{
    if (!trip) {
        navTrace(&mostError, s_file, 81, 0);
        return;
    }
    if (hasEntries) {
        for (int i = 0; i < 30; i++)
            trip->m_entries[i].m_destination = -1;
    }
    trip->m_id = 0;
    trip->m_serial = 0;
    trip->m_54320 = 0;
    trip->m_amount = 0;
    trip->m_areas.m_amount = 0;
}

int mostIsSameLocation(const SMostLocation *first, const SMostLocation *second)
{
    if (!first || !second) {
        navTrace(&mostError, s_file, 102, 0);
        return 0;
    }
    for (int i = 0; i < 8; i++) {
        if (first->m_entries[i].m_kind == 0 && second->m_entries[i].m_kind == 0)
            return 1;
        if (first->m_entries[i].m_kind != second->m_entries[i].m_kind)
            return 0;
        if (strcmp(first->m_entries[i].m_text, second->m_entries[i].m_text))
            return 0;
    }
    return 1;
}

static inline int readArea(SMostArea *area, const SMostTarget *target)
{
    const char *name = 0;
    area->m_kind = 0;
    int kind = target->m_guidance.m_type;
    switch (kind) {
    case 130:
    case 131:
        if (!mostReadGeoPosition(&area->m_first, &target->m_location)) {
            if (kind == 131) {
                memcpy(area->m_name, s_name, 5);
            } else {
                name = mostFindEntry(&target->m_location, 260, 0, 0);
                if (name) {
                    strncpy(area->m_name, name, sizeof(area->m_name));
                    area->m_name[31] = 0;
                }
            }
            const char *radius = mostFindEntry(&target->m_location, 259, 0, 0);
            if (radius && *radius)
                area->m_radius = atol(radius);
            else
                area->m_radius = -1;
            if (area->m_radius > 255)
                area->m_radius = -1;
            area->m_kind = 5;
        }
        break;
    case 2:
        name = mostFindEntry(&target->m_location, 260, 0, 0);
        if (!name && !mostReadGeoPosition(&area->m_first, &target->m_location)) {
            area->m_radius = 50;
            const char *radius = mostFindEntry(&target->m_location, 123, 0, 0);
            if (radius && *radius)
                area->m_radius = atol(radius) * 10;
            area->m_kind = 3;
            break;
        }
    case 0:
        area->m_radius = 0;
        if (!name)
            name = mostFindEntry(&target->m_location, 260, 0, 0);
        if (name) {
            strncpy(area->m_name, name, sizeof(area->m_name));
            area->m_name[31] = 0;
            int corners;
            if (mostReadCorners(&target->m_location, &corners, &area->m_first, &area->m_second) == 2 && corners == 3) {
                area->m_kind = 2;
                break;
            }
        }
    case 1:
    case 128:
    case 129:
        area->m_kind = 1;
        break;
    }
    return area->m_kind;
}

int mostAddDestination(SMostTrip *trip, const SMostTarget *target, int id)
{
    if (!trip) {
        navTrace(&mostError, s_file, 230, 0);
        return -1;
    }
    if (!target) {
        navTrace(&mostError, s_file, 231, 1);
        return -2;
    }
    if (trip->m_amount > 29) {
        navTrace(&mostError, s_file, 232, trip->m_amount);
        return -2;
    }
    if (trip->m_amount < 0) {
        navTrace(&mostError, s_file, 233, trip->m_amount);
        trip->m_amount = 0;
    }
    trip->m_id = id ? id : 1;
    SMostArea area;
    memset(&area, 0, sizeof(area));
    int areaKind = readArea(&area, target);
    trip->m_serial++;
    if (areaKind > 1) {
        if (trip->m_areas.m_amount > 7) {
            navTrace(&mostError, s_file, 243, 2);
            return -3;
        }
        memcpy(&trip->m_areas.m_areas[trip->m_areas.m_amount], &area, sizeof(area));
        trip->m_areas.m_areas[trip->m_areas.m_amount++].m_id = trip->m_serial;
        return 0;
    }
    int i;
    for (i = 0; i < 30; i++) {
        if (trip->m_entries[i].m_destination != -1 && mostIsSameLocation(&target->m_location, &trip->m_entries[i].m_target.m_location)
            && trip->m_entries[i].m_areas.m_amount <= 0)
            break;
    }
    if (i < 30) {
        if (i != trip->m_amount) {
            int destination = trip->m_entries[i].m_destination;
            if (i < trip->m_amount)
                memmove(&trip->m_entries[trip->m_amount + 1], &trip->m_entries[trip->m_amount],
                    (29 - trip->m_amount) * sizeof(SMostTripEntry));
            else
                memmove(&trip->m_entries[trip->m_amount + 1], &trip->m_entries[trip->m_amount],
                    (i - trip->m_amount) * sizeof(SMostTripEntry));
            trip->m_entries[trip->m_amount].m_destination = destination;
        }
    } else {
        memmove(&trip->m_entries[trip->m_amount + 1], &trip->m_entries[trip->m_amount],
            (29 - trip->m_amount) * sizeof(SMostTripEntry));
        trip->m_entries[trip->m_amount].m_destination = -1;
    }
    memcpy(&trip->m_entries[trip->m_amount].m_target, target, sizeof(*target));
    memcpy(&trip->m_entries[trip->m_amount].m_areas, &trip->m_areas, sizeof(trip->m_areas));
    trip->m_entries[trip->m_amount++].m_target.m_guidance.m_serial = trip->m_serial;
    trip->m_areas.m_amount = 0;
    return 0;
}

int mostIsTripComplete(const SMostTrip *trip)
{
    if (!trip)
        assertFailed(s_tripText, s_fileName, 0, 309);
    for (int i = 0; i < trip->m_amount; i++) {
        if (trip->m_entries[i].m_destination == -1)
            return 0;
    }
    return 1;
}

int mostCleanTrips(SMostTrip *trip, int *unused)
{
    char used[60];
    int destinations[60];
    int usedAmount = 0;
    int amount = 0;
    int j;
    if (!trip) {
        navTrace(&mostError, s_file, 366, 0);
        return -1;
    }
    if (!unused) {
        navTrace(&mostError, s_file, 367, 0);
        return -1;
    }
    memset(used, 0, sizeof(used));
    SMostTrip *trips = mostGlobals.m_memory->m_trips;
    int tripAmount = 8;
    for (int i = 0; i < tripAmount; i++, trips++) {
        for (j = 0; j < 30; j++) {
            if ((unsigned)(trips->m_entries[j].m_destination) <= 59) {
                amount++;
                if (!used[trips->m_entries[j].m_destination]) {
                    usedAmount++;
                    if (usedAmount > 59)
                        trips->m_entries[j].m_destination = -1;
                    else
                        used[trips->m_entries[j].m_destination] = 1;
                } else if (amount > 59) {
                    trips->m_entries[j].m_destination = -1;
                }
            }
        }
    }
    if (unused) {
        int known = collectDestinations(destinations, 60, 0);
        *unused = -1;
        for (j = 0; j < known; j++) {
            if (!used[destinations[j]]) {
                *unused = destinations[j];
                break;
            }
        }
    }
    return 0;
}

int mostGetProgress(SMostTrip *trip, int *serial, int *areaSerial)
{
    if (!trip)
        assertFailed(s_tripText2, s_fileName, 0, 436);
    if ((mostGlobals.m_memory->m_state & 255) - 1 < 0)
        return -1;
    int destination = currentDestination();
    if (serial)
        *serial = 0;
    if (areaSerial)
        *areaSerial = 0;
    if (destination == -1)
        return 0;
    int index = currentTripIndex();
    if (index >= 0) {
        if (index >= trip->m_amount)
            return 0;
        if (destination == trip->m_entries[index].m_destination) {
            int table = currentTable();
            if (serial)
                *serial = trip->m_entries[index].m_target.m_guidance.m_serial;
            if (table == -1)
                return 0;
            int mask;
            int header;
            if (getTableMask(&mask)) {
                navTrace(&mostError, s_file, 470, -1);
                mask = 0;
            }
            if (getTableHeader(table, &header)) {
                navTrace(&mostError, s_file, 471, -2);
                header = 0;
            }
            int open = mask & ~header;
            for (int i = 0; i < trip->m_entries[index].m_areas.m_amount; i++) {
                int bit = 1 << i;
                if (open & bit) {
                    if (areaSerial)
                        *areaSerial = trip->m_entries[index].m_areas.m_areas[i].m_id;
                    break;
                }
            }
        } else {
            navTrace(&mostError, s_file, 489, 0);
        }
    }
    return 0;
}

int mostCountEntries(const SMostLocation *location)
{
    int amount;
    for (amount = 0; amount < 8 && location->m_entries[amount].m_kind > 0; amount++)
        ;
    return amount;
}
