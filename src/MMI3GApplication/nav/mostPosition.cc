/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-strength-reduce -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SStreetTable {
    unsigned int m_isEmpty : 1;
    unsigned int m_isPartial : 1;
    unsigned int m_isSent : 1;
    unsigned int m_hasId : 1;
    unsigned int m_hasIndex : 1;
    unsigned int m_5 : 27;
    int m_id;
    int m_first;
    int m_last;
    int m_16;
    char m_name[256];
};

struct SStreetTables {
    SStreetTable m_streets[3];
};

struct SMatches {
    int m_0[5];
    int m_twid;
};

class CRouteList {
public:
    int isSkipped(int index) __asm__("FUN_08298d18");
    int streetId(int index) __asm__("FUN_08298b18");
    int checkCount(int first, int last) __asm__("FUN_08297534");
    int distanceTo(int index) __asm__("FUN_0829899c");
};

extern SStreetTables most __asm__("d_09cb81ec");
extern int zfPhase __asm__("d_09cb8888");
extern int guidanceState __asm__("d_09cafd3c");
extern int currentElement __asm__("d_09cafe60");
extern int routeDistance __asm__("d_09cafe54");
extern short matchCount __asm__("d_09cafed4");
extern SMatches matches __asm__("d_09caff08");

extern const char s_overrun[] __asm__("s_09464660");
extern const char s_infoFailed[] __asm__("s_09464688");

int optimizerState() __asm__("FUN_0829d5f4");
CRouteList *routeList() __asm__("FUN_0829908c");
int firstElement() __asm__("FUN_0829c5f0");
void clearMostTables(unsigned int first) __asm__("FUN_082b5230");
int readStreet(SStreetTable *table, int id, int index) __asm__("FUN_082b5474");
int updateStreets(int index) __asm__("FUN_082b557c");
int isStreetReady(int part) __asm__("FUN_082b565c");
int sendStreet(int part) __asm__("FUN_082b535c");
int sendMostStatus(int status) __asm__("FUN_082c0990");
int zf_most_trace_position(int isReset) __asm__("FUN_082b5690");

int zf_most_trace_position(int isReset)
{
    int id = 0;
    int index = -1;
    if (!isReset && (zfPhase == 1 || zfPhase == 2) && optimizerState() > 9) {
        index = currentElement;
        id = routeList()->streetId(index);
    } else if (guidanceState == 4 && matchCount > 0) {
        index = optimizerState() != 7 ? index : 0;
        id = matches.m_twid;
        for (unsigned int i = 1; i <= 2; i++) {
            SStreetTable *table = &most.m_streets[i];
            if (!table->m_isEmpty) {
                memset(table, 0, sizeof(*table));
                table->m_isEmpty = 1;
            }
        }
    }
    if (guidanceState <= 3) {
        if (!most.m_streets[0].m_isEmpty || most.m_streets[0].m_isPartial || most.m_streets[0].m_hasId || most.m_streets[0].m_hasIndex) {
            memset(&most.m_streets[0], 0, 4);
            most.m_streets[0].m_isEmpty = 1;
        }
        id = 0;
        index = -1;
        most.m_streets[0].m_name[0] = 0;
    } else {
        if (!((id & 0x7ffe) && most.m_streets[0].m_hasId && id == most.m_streets[0].m_id)
            && !(most.m_streets[0].m_hasIndex && most.m_streets[0].m_first <= index && index <= most.m_streets[0].m_last)) {
            if (((id & 0x7ffe) && most.m_streets[1].m_hasId && id == most.m_streets[1].m_id)
                || (most.m_streets[1].m_hasIndex && most.m_streets[1].m_first <= index && index <= most.m_streets[1].m_last)) {
                memcpy(&most.m_streets[0], &most.m_streets[1], sizeof(SStreetTable));
                most.m_streets[0].m_isSent = 0;
                memcpy(&most.m_streets[1], &most.m_streets[2], sizeof(SStreetTable));
                most.m_streets[1].m_isSent = 0;
                clearMostTables(2);
            } else {
                memset(&most.m_streets[0], 0, 4);
            }
        }
        if (index >= 0) {
            for (unsigned int i = 0; i <= 2; i++) {
                SStreetTable *table = &most.m_streets[i];
                if (table->m_hasIndex && table->m_last < index && (table->m_isEmpty || table->m_isPartial))
                    memset(table, 0, 4);
            }
        }
    }
    if (!most.m_streets[0].m_isEmpty && !most.m_streets[0].m_isPartial)
        readStreet(&most.m_streets[0], id, index);
    if (isStreetReady(0))
        sendStreet(0);
    if (isStreetReady(1))
        sendStreet(1);
    if (most.m_streets[0].m_hasIndex && index < most.m_streets[0].m_last)
        index = most.m_streets[0].m_last;
    if (most.m_streets[1].m_hasIndex && index < most.m_streets[1].m_last)
        index = most.m_streets[1].m_last;
    if (index >= 0) {
        int count = 0;
        while (!most.m_streets[1].m_isPartial) {
            if (routeList()->isSkipped(index))
                break;
            int next = index + 1;
            if (routeList()->checkCount(firstElement(), next)) {
                if (!isStreetReady(1))
                    rgTrace(&traceWarning, s_overrun);
                break;
            }
            if (most.m_streets[0].m_isPartial) {
                if (updateStreets(index) < 0) {
                    if (!isStreetReady(1))
                        rgTrace(&traceWarning, s_infoFailed);
                    break;
                }
                index = next;
            } else if (most.m_streets[1].m_isEmpty) {
                index = next;
                readStreet(&most.m_streets[1], 0, index);
            } else {
                readStreet(&most.m_streets[1], 0, index);
                index = next;
            }
            count++;
            if (count > 15)
                break;
            if (routeDistance - routeList()->distanceTo(next) > 10000)
                break;
        }
        if (isStreetReady(1)) {
            sendStreet(1);
            return 0;
        }
        if (index >= 0) {
            if (!most.m_streets[2].m_hasId && !routeList()->isSkipped(index)
                && !routeList()->checkCount(firstElement(), index + 1))
                updateStreets(index);
            if (most.m_streets[2].m_hasIndex && !most.m_streets[2].m_isPartial) {
                if (index < most.m_streets[2].m_last)
                    index = most.m_streets[2].m_last;
                readStreet(&most.m_streets[2], 0, index + 1);
            }
        }
    }
    sendMostStatus(0);
    return 0;
}
