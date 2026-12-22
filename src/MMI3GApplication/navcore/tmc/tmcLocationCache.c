/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "tmcLocations.h"

extern void *memcpy(void *data, const void *source, unsigned size);

typedef struct TmcCachedLocation {
    unsigned char m_country;
    unsigned char m_table;
    unsigned short m_code;
    int m_data[9];
} TmcCachedLocation;

typedef struct TmcCachedCoordinates {
    unsigned char m_country;
    unsigned char m_table;
    unsigned short m_code;
    int m_firstX;
    int m_firstY;
    int m_secondX;
    int m_secondY;
} TmcCachedCoordinates;

enum { TMC_CACHE_SIZE = 128 };

extern int s_coordinatesSession __asm__("d_09c8c2e0");
extern TmcCachedCoordinates s_coordinates[TMC_CACHE_SIZE] __asm__("d_09c8c2e4");
extern int s_locationsSession __asm__("d_09c8cce4");
extern TmcCachedLocation s_locations[TMC_CACHE_SIZE] __asm__("d_09c8cce8");
extern const TmcCoordinates s_noCoordinates __asm__("d_0943586c");

int databaseReady(void) __asm__("FUN_08261254");
int databaseSession(void) __asm__("FUN_08ea45cc");
int readTableLocation(unsigned country, unsigned table, unsigned code, TmcLocation *data, TmcCoordinates *first,
                      TmcCoordinates *second) __asm__("FUN_082775e4");
int requestLocation(unsigned country, unsigned table, unsigned code, TmcLocation *data) __asm__("FUN_08277910");
int requestCoordinates(unsigned country, unsigned table, unsigned code, TmcCoordinates *first, TmcCoordinates *second)
    __asm__("FUN_08277934");
unsigned tmcLocationHash(unsigned country, unsigned table, unsigned code) __asm__("FUN_0824d798");

unsigned tmcLocationHash(unsigned country, unsigned table, unsigned code)
{
    unsigned hash = 0x811c9dc5;
    hash ^= country;
    hash *= 0x1000193;
    hash = (hash ^ table) * 0x1000193;
    hash = (hash ^ code >> 8) * 0x1000193;
    hash = (hash ^ (code & 255)) * 0x1000193;
    return hash;
}

static __inline__ int isSession(const int *const session, const int *const other)
{
    return *session == *other;
}

int tmcReadLocation(unsigned country, unsigned table, unsigned code, TmcLocation *data)
{
    int result;
    if (!data)
        return -1;
    if (databaseReady()) {
        const int session = databaseSession();
        const unsigned hash = tmcLocationHash(country, table, code);
        TmcCachedLocation *const entry = &s_locations[(hash ^ hash >> 7) & (TMC_CACHE_SIZE - 1)];
        if (!isSession(&session, &s_locationsSession)) {
            unsigned i;
            for (i = 0; i < TMC_CACHE_SIZE; i++)
                s_locations[i].m_country = 0;
            s_locationsSession = session;
        } else if (entry->m_country == country && entry->m_table == table && entry->m_code == code) {
            memcpy(data, entry, sizeof(*entry));
            return 0;
        }
        result = readTableLocation(country, table, code, data, 0, 0);
        if (result == 0)
            memcpy(entry, data, sizeof(*entry));
        return result;
    }
    return requestLocation(country, table, code, data);
}

int tmcReadCoordinates(unsigned country, unsigned table, unsigned code, TmcCoordinates *first,
                                      TmcCoordinates *second)
{
    int result;
    if (first && second && databaseReady()) {
        const int session = databaseSession();
        const unsigned hash = tmcLocationHash(country, table, code);
        TmcCachedCoordinates *const entry = &s_coordinates[(hash ^ hash >> 7) & (TMC_CACHE_SIZE - 1)];
        if (!isSession(&session, &s_coordinatesSession)) {
            unsigned i;
            for (i = 0; i < TMC_CACHE_SIZE; i++)
                s_coordinates[i].m_country = 0;
            s_coordinatesSession = session;
        } else if (entry->m_country == country && entry->m_table == table && entry->m_code == code) {
            *first = s_noCoordinates;
            first->m_x = entry->m_firstX;
            first->m_y = entry->m_firstY;
            *second = s_noCoordinates;
            second->m_x = entry->m_secondX;
            second->m_y = entry->m_secondY;
            return 0;
        }
        result = readTableLocation(country, table, code, 0, first, second);
        if (result == 0) {
            entry->m_country = country;
            entry->m_table = table;
            entry->m_code = code;
            entry->m_firstX = first->m_x;
            entry->m_firstY = first->m_y;
            entry->m_secondX = second->m_x;
            entry->m_secondY = second->m_y;
        }
        return result;
    }
    return requestCoordinates(country, table, code, first, second);
}
