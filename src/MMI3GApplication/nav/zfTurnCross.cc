/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "zfCounterWays.h"

short rotateHeading(short *count, short heading, short from, short to) __asm__("FUN_082c8cb8");
void turnCross(short *count, SCross &cross, SCounterWay (&ways)[50]) __asm__("FUN_082c8efc");

void turnCross(short *count, SCross &cross, SCounterWay (&ways)[50])
{
    for (short i = 0; i < *count; i++) {
        if (!isSet(ways[i].m_flags, 512))
            ways[i].m_turn = rotateHeading(count, ways[i].m_turn, cross.m_heading, cross.m_turnedHeading);
    }
    cross.m_turn = rotateHeading(count, cross.m_turn, cross.m_heading, cross.m_turnedHeading);
}
