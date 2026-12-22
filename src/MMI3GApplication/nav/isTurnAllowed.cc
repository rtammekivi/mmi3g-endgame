/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CWhereAmICandidates.h"

int readConnections(unsigned from, int direction, int size, int *unused, int *count, unsigned *segments, int *flags,
                    unsigned char *pairs, int mode)
    __asm__("FUN_082707e8");

int isTurnAllowed(unsigned from, int direction, unsigned to)
{
    int allowed = 1;
    int unused = 0;
    int count = 0;
    unsigned segments[12];
    int flags[3];
    unsigned char pairs[144];
    if (readConnections(from, direction, sizeof pairs, &unused, &count, segments, flags, pairs, 0) == 0) {
        for (int i = 0; i < count; i++) {
            int first = pairs[i] & 15;
            int second = pairs[i] >> 4;
            if (segments[first] == from && segments[second] == to) {
                allowed = 0;
                break;
            }
        }
    }
    return allowed;
}
