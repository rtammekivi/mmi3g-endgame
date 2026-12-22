/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __ashldi3=0x08048cec */
#pragma interface
#include "tmcRoute.h"
#include "tmcStoredMessage.h"
#include "tmcTrace.h"

extern const char textCalcNew[] __asm__("s_0942fc30");
extern const char textCalcSecond[] __asm__("s_0942fc3c");
extern const char textCalcReuse[] __asm__("s_0942fc48");

int tmcMessageRoads(const STmcMessageData *data, int kind, unsigned short *locations, unsigned short *directions, int size,
                    int flags) __asm__("FUN_0824caf4");
int tmcFirstTable() __asm__("FUN_08250710");
int tmcTableStatus(int table) __asm__("FUN_082506cc");
int tmcNextTable(int table) __asm__("FUN_0825075c");
int tmcFirstMessage(int table, STmcMessageData *data, const STmcTableKey *tables, unsigned count) __asm__("FUN_08254594");
int tmcNextMessage(int table, int message, STmcMessageData *data, const STmcTableKey *tables,
                   unsigned count) __asm__("FUN_08254580");
int tmcIsRelevant(const STmcMessageData *data) __asm__("FUN_08250954");

int CTmcRouteList::evaluate(int first, int last, int before, unsigned long long seen, int message, const STmcMessageData *data)
{
    int index;
    int changes = 0;
    int i;
    int previous;
    int isReused;
    int count;
    if (!data)
        return -1;
    if (last < 0)
        return 0;
    if (!data->m_location)
        return 0;
    unsigned short locations[64];
    unsigned short directions[64];
    count = tmcMessageRoads(data, 5, locations, directions, 64, 0);
    if (count < 0)
        return count - 100;
    if (!count)
        return 0;
    isReused = 0;
    unsigned long long bit;
    index = find(message, 1);
    if (index < 0) {
        index = find(message, 0);
        if (index >= 0) {
            isReused = 1;
            bit = 1ULL << index;
        } else {
            index = -1;
            bit = 0;
        }
    } else {
        bit = 1ULL << index;
    }
    i = first;
    previous = before;
    unsigned long long all = seen;
    for (; i >= 0; i = CTmcRouteTable::following(i)) {
        CTmcSegment *segment = &table()->m_segments[i];
        all |= segment->m_messages;
        const STmcRoadKey *road = &segment->m_road;
        int isOnRoad = 0;
        if (road->table() == data->table() && road->country() == data->country()) {
            int direction = 1 << road->direction();
            for (int j = 0; j < count; j++) {
                if (road->location() == locations[j] && (direction & directions[j])) {
                    isOnRoad = 1;
                    break;
                }
            }
        }
        if (isOnRoad) {
            if (!bit) {
                index = allocate(textCalcNew, message, data->m_hasDelay, road->m_location, data->m_location);
                if (index < 0) {
                    if (freeLatest(i, all))
                        index = allocate(textCalcSecond, message, data->m_hasDelay, road->m_location, data->m_location);
                    if (index < 0) {
                        m_table->moveDone(previous);
                        break;
                    }
                }
                isReused = 0;
                bit = 1ULL << index;
            }
            if (bit) {
                if (!(segment->m_messages & bit)) {
                    segment->m_messages |= bit;
                    changes++;
                    all |= bit;
                }
                if (isReused) {
                    if (!(m_used & bit)) {
                        unsigned long long used = bit | m_used;
                        traceUsed(textCalcReuse, m_used, used, message, road->m_location, data->m_location);
                        m_used = used;
                        m_known |= used;
                        changes++;
                    }
                    if (data->m_hasDelay)
                        m_delayed |= bit;
                    else
                        m_delayed &= ~bit;
                    notify(1, index, message);
                }
            }
        } else if (bit && (segment->m_messages & bit)) {
            segment->m_messages &= ~bit;
            all = seen | m_table->messages(first, i);
            changes++;
        }
        if (i == last)
            break;
        previous = i;
    }
    return changes;
}

int CTmcRouteList::updateAll(int count)
{
    int changes = 0;
    int first = m_table->firstPending();
    int before = m_table->previous(first);
    unsigned long long seen = 0;
    if (before >= 0)
        seen = m_table->messages(m_table->m_first, before);
    if (seen == ~0ULL)
        return 0;
    if (first == m_table->m_end)
        return 0;
    int last = first;
    if ((unsigned)(count - 1) <= 1022) {
        int next = first;
        while (count-- > 0) {
            int end = m_table->m_end;
            last = next;
            next = CTmcRouteTable::following(next);
            if (next == end)
                break;
        }
    } else {
        last = m_table->previous(m_table->m_end);
    }
    int table = tmcFirstTable();
    m_table->setDone(last);
    while (table > 0) {
        if (tmcTableStatus(table) >= 0) {
            STmcMessageData data;
            int message = tmcFirstMessage(table, &data, m_table->tables(), m_table->tableCount());
            while (message > 0) {
                if (tmcIsRelevant(&data)) {
                    int result = evaluate(first, last, before, seen, message, &data);
                    if (result < 0) {
                        m_table->moveDone(before);
                        return 0;
                    }
                    if (result > 0)
                        changes += result;
                }
                message = tmcNextMessage(table, message, &data, m_table->tables(), m_table->tableCount());
            }
        }
        table = tmcNextTable(table);
    }
    return changes > 0;
}
