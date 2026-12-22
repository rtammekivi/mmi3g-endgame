/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __ashldi3=0x08048cec */
#pragma interface
#include "tmcRoute.h"
#include "tmcMessage.h"
#include "tmcTrace.h"

extern const char textCalcNew[] __asm__("s_0942fc30");
extern const char textCalcSecond[] __asm__("s_0942fc3c");
extern const char textCalcReuse[] __asm__("s_0942fc48");

int tmcMessageRoads(const STmcMessageData *data, int kind, unsigned short *locations, unsigned short *directions, int size,
                    int flags) __asm__("FUN_0824caf4");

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
