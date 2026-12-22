/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "CRGRouteList.h"
#include "CRGSegInfo.h"

extern "C" int strcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");

struct SStreetTable {
    unsigned int m_flags;
    int m_4;
    int m_first;
    int m_last;
    int m_16;
    char m_name[256];
};

struct SLanguage;

class CNameQuery {
public:
    void init(int kind, SLanguage *language) __asm__("FUN_08edcf18");
    int read(int id, const char *separator, int unused, int first, int second, int *number, int *code, char *name, int size) __asm__("FUN_08edd868");

    int m_0[2];
};

extern SStreetTable streetTables[] __asm__("d_09cb81ec");
extern const char s_separator[] __asm__("s_0946465c");

CRGRouteList *routeList() __asm__("FUN_0829908c");
SLanguage *currentLanguage() __asm__("FUN_08edb268");
int readSpeedClass(CRGRouteList *list, int index) __asm__("FUN_082987c8");
int removeRepetition(char *name, char separator) __asm__("FUN_0829bf84");
int readStreet(SStreetTable *table, int id, int index) __asm__("FUN_082b5474");
int updateStreets(int index) __asm__("FUN_082b557c");

int readStreet(SStreetTable *table, int id, int index)
{
    SSegmentAnswer answer;
    memset(table, 0, sizeof(table->m_flags));
    if (index >= 0 && !(id & 0x7ffe)) {
        id = routeList()->streetId(index);
        readSpeedClass(routeList(), index);
    } else {
        querySegment(id, 0, &answer);
    }
    if (id & 0x7ffe) {
        CNameQuery query;
        int none = 0;
        query.init(2, currentLanguage());
        query.read(id, s_separator, 0, none, none, &table->m_4, &table->m_16, table->m_name, sizeof(table->m_name));
        removeRepetition(table->m_name, '/');
        if (!table->m_name[0])
            table->m_flags |= 1;
        else
            table->m_flags |= 2;
        if (table->m_4 & 0x7ffe)
            table->m_flags |= 8;
        if (index >= 0) {
            table->m_first = index;
            table->m_last = index;
            table->m_flags |= 16;
        }
    }
    return 0;
}

static inline int extendStreet(unsigned int slot, int index)
{
    SStreetTable next;
    int result = readStreet(&next, 0, index);
    if (result < 0)
        return result;
    if (streetTables[slot].m_16 == next.m_16) {
        result = strcmp(streetTables[slot].m_name, next.m_name);
        if (!result) {
            streetTables[slot].m_last = index;
            return result;
        }
    }
    slot++;
    if (slot <= 2)
        memcpy(&streetTables[slot], &next, sizeof(next));
    return 0;
}

int updateStreets(int index)
{
    for (unsigned int i = 0; i <= 1; i++) {
        if (((streetTables[i].m_flags >> 1) & 1) && ((streetTables[i].m_flags >> 4) & 1)) {
            if (streetTables[i].m_first <= index && index < streetTables[i].m_last)
                return 0;
            if (index == streetTables[i].m_last)
                return extendStreet(i, index + 1);
        }
    }
    return streetTables[1].m_flags & 3 ? 0 : -1;
}
