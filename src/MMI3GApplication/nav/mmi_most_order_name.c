/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcpy=0x08048cd0 */
#include "mmiMostOrder.h"

enum { KIND_CENTRE = 1, KIND_PLACE = 2, KIND_STREET = 3, KIND_JUNCTION = 4, KIND_HOUSE_NUMBER = 5, KIND_POSTAL_CODE = 6 };
enum { KIND_COUNTRY = 16, KIND_NO_DATA = 121, KIND_POSITION = 124, KIND_LAST_DESTINATION = 256 };
enum { KIND_STORED_DESTINATION = 260, KIND_TRIP_DESTINATION = 261, KIND_NAVIGABLE = 385, KIND_POI = 0x500, KIND_USER_POI = 0x501 };
enum { MODE_POSITION = 1, MODE_TOWN = 2, MODE_COUNTRY = 3 };

typedef struct SMostOrderName {
    int m_id;
    char m_name[12];
} SMostOrderName;

extern const char s_centre[] __asm__("s_09a22f30");
extern const char s_postalCode[] __asm__("s_09a22f38");
extern const char s_statePlace[] __asm__("s_09a22f40");
extern const char s_place[] __asm__("s_09a22f48");
extern const char s_street[] __asm__("s_09a22f50");
extern const char s_country[] __asm__("s_09a22f58");
extern const char s_countryPosition[] __asm__("s_09a22f60");
extern const char s_houseNumber[] __asm__("s_09a22f68");
extern const char s_junction[] __asm__("s_09a22f70");
extern const char s_lastDestination[] __asm__("s_09a22f78");
extern const char s_storedDestination[] __asm__("s_09a22f80");
extern const char s_tripDestination[] __asm__("s_09a22f88");
extern const char s_position[] __asm__("s_09a22f90");
extern const char s_noData[] __asm__("s_09a22f98");
extern const char s_file[] __asm__("s_09a22fa0");
extern const char s_nearPosition[] __asm__("s_09a23014");
extern const char s_nearTown[] __asm__("s_09a2301c");
extern const char s_nearCountry[] __asm__("s_09a23024");
extern const char s_nearCountryPosition[] __asm__("s_09a2302c");
extern const char s_poi[] __asm__("s_09a23034");

char *strcpy(char *to, const char *from);
int mostReadCountryPosition(STmcPosition *position, const SMostLocation *location) __asm__("FUN_08ef1934");
int mostReadMode(const SMostLocation *location, int *mode, const SMostLocationEntry **entry, const SMostLocationEntry **addition)
    __asm__("FUN_08ef736c");

void mostNameOrder(SMostOrderName *order, int type, const SMostLocation *location) __asm__("FUN_0939db10");

void mostNameOrder(SMostOrderName *order, int type, const SMostLocation *location)
{
    STmcPosition position;
    STmcPosition countryPosition;
    int kind;
    const SMostLocationEntry *entry;
    int mode;
    int country;
    int geo = -1;
    const char *text;
    int i;
    country = mostReadCountryPosition(&countryPosition, location);
    mostReadGeoPosition(&position, location);
    if (position.m_x || position.m_y)
        geo = 0;
    for (int step = 0; step < 2; step++) {
        switch (type) {
        case KIND_CENTRE:
            strcpy(order->m_name, s_centre);
            return;
        case KIND_PLACE:
            mostLastEntry(location, &kind, &entry, 0);
            if (kind == KIND_PLACE && entry > location->m_entries && entry[-1].m_kind == KIND_POSTAL_CODE) {
                strcpy(order->m_name, s_postalCode);
                return;
            }
            text = mostFindEntry(location, KIND_STREET, 0, 0);
            if (text && text[0]) {
                strcpy(order->m_name, s_statePlace);
                return;
            }
            strcpy(order->m_name, s_place);
            return;
        case KIND_STREET:
            text = mostFindEntry(location, KIND_PLACE, 0, 0);
            if (text && text[0]) {
                strcpy(order->m_name, s_street);
                return;
            }
            if (geo < 0)
                strcpy(order->m_name, s_statePlace);
            else
                strcpy(order->m_name, s_street);
            return;
        case KIND_COUNTRY:
            if (country < 0)
                strcpy(order->m_name, s_country);
            else
                strcpy(order->m_name, s_countryPosition);
            return;
        case KIND_HOUSE_NUMBER:
            strcpy(order->m_name, s_houseNumber);
            return;
        case KIND_JUNCTION:
            text = mostFindEntry(location, KIND_PLACE, 0, 0);
            if (text && text[0]) {
                strcpy(order->m_name, s_junction);
                return;
            }
            if (geo < 0)
                strcpy(order->m_name, s_statePlace);
            else
                strcpy(order->m_name, s_junction);
            return;
        case KIND_LAST_DESTINATION:
            strcpy(order->m_name, s_lastDestination);
            return;
        case KIND_STORED_DESTINATION:
            strcpy(order->m_name, s_storedDestination);
            return;
        case KIND_TRIP_DESTINATION:
            strcpy(order->m_name, s_tripDestination);
            return;
        case KIND_POSTAL_CODE:
            strcpy(order->m_name, s_postalCode);
            return;
        case KIND_NAVIGABLE:
            if (geo < 0) {
                for (i = mostCountEntries(location) - 1; i >= 0; i--) {
                    kind = location->m_entries[i].m_kind;
                    if (kind == KIND_NAVIGABLE)
                        continue;
                    if (!(kind >= 125 && kind <= 127) && kind != 512 && kind != 513 && kind != 267 && !(kind >= 16384 && kind < 20480))
                        break;
                }
                if (i < 0)
                    return;
                type = kind;
                break;
            }
        case KIND_POSITION:
            strcpy(order->m_name, s_position);
            return;
        case KIND_NO_DATA:
            strcpy(order->m_name, s_noData);
            return;
        case KIND_POI:
        case KIND_USER_POI:
            kind = mostReadMode(location, &mode, &entry, 0);
            if (kind) {
                switch (mode) {
                default:
                    navTrace(&mostError, s_file, 294, mode);
                    break;
                case MODE_POSITION:
                    strcpy(order->m_name, s_nearPosition);
                    break;
                case MODE_TOWN:
                    strcpy(order->m_name, s_nearTown);
                    break;
                case MODE_COUNTRY:
                    if (country < 0)
                        strcpy(order->m_name, s_nearCountry);
                    else
                        strcpy(order->m_name, s_nearCountryPosition);
                    break;
                }
                if (kind >= KIND_POI && kind <= KIND_USER_POI)
                    strcpy(order->m_name + 4, s_poi);
                return;
            }
            navTrace(&mostError, s_file, 322, 0);
            return;
        default:
            navTrace(&mostNotice, s_file, 327, step);
            mostLastEntry(location, &kind, 0, 0);
            if (kind >= 17 && kind <= 97)
                type = KIND_POI;
            else if (kind >= 1281 && kind <= 4095)
                type = KIND_USER_POI;
            else
                type = kind;
            break;
        }
    }
}
