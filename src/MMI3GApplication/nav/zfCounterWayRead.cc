/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "zfCounterWays.h"

struct SCounterWayList {
    short m_count;
    char m_2[754];
    int m_isExact;
};
extern "C" void *memcpy(void *to, const void *from, unsigned int size);

int wayAtIndex(void *route, int index) __asm__("FUN_08298b18");
int kindAtIndex(void *route, int index) __asm__("FUN_08298ae0");
int readCrossWays(SCounterWayList *self, void *route, SCross *cross, SCounterWay *ways, int way, int kind, short from, short to, int step, int mode) __asm__("FUN_082c9440");
void nextStep(int *step) __asm__("FUN_082c8bb6");
void dropMotorwayWays(short *count, void *route, SCross *cross, SCounterWay *ways) __asm__("FUN_082ca9b4");
void dropRampWays(short *count, void *route, SCross *cross, SCounterWay *ways) __asm__("FUN_082ca9a0");
void dropDoubleWays(short *count, void *route, SCross *cross, SCounterWay *ways) __asm__("FUN_082ca8e8");

void readCounterWays(SCounterWayList *self, void *route, SCross *cross, SCounterWay *ways, short from, short to, int mode) __asm__("FUN_082cadc4");

void readCounterWays(SCounterWayList *self, void *route, SCross *cross, SCounterWay *ways, short from, short to, int mode)
{
    self->m_count = 0;
    cross->m_turn = cross->m_start;
    for (int step = 0; step <= 4; nextStep(&step)) {
        if (step > 0 || self->m_isExact) {
            if (readCrossWays(self, route, cross, ways, wayAtIndex(route, cross->m_index), kindAtIndex(route, cross->m_index), from, to, step, mode) > 0)
                break;
        }
    }
    if (cross->m_isMotorway)
        dropMotorwayWays(&self->m_count, route, cross, ways);
    else if (cross->m_isRamp)
        dropRampWays(&self->m_count, route, cross, ways);
    else if (cross->m_isDouble || cross->m_doubleCount || cross->m_isParallel)
        dropDoubleWays(&self->m_count, route, cross, ways);
    else
        dropCounterWays(&self->m_count, route, cross, ways);
    short to2 = 0;
    for (short i = 0; i < self->m_count; i++) {
        if (!isSet(ways[i].m_flags, 512)) {
            if (to2 != i)
                ways[to2] = ways[i];
            to2++;
        }
    }
    self->m_count = to2;
}
