/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "mmiLibrary.h"

enum { PART_SIZE = 32 };

int readGroupPart(unsigned group, unsigned char *flags, unsigned *names, int size, int first, short *count,
                  short *total) __asm__("FUN_0827a564");
short keepNamesOfCity(unsigned name, unsigned *names, int count) __asm__("FUN_08eda600");
int isNameInArea(unsigned name, unsigned area) __asm__("FUN_08278f28");
int readGroupNames(const unsigned *areas, int areaCount, unsigned group, unsigned char *flags, unsigned *names,
                   short size) __asm__("FUN_08eda6c0");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int readGroupNames(const unsigned *areas, int areaCount, unsigned group, unsigned char *flags, unsigned *names,
                   short size)
{
    short first = 0;
    int found = 0;
    if (flags)
        *flags = 0;
    unsigned part[PART_SIZE];
    short count;
    short total;
    do {
        unsigned char partFlags;
        if (readGroupPart(group, &partFlags, part, PART_SIZE, first, &count, &total))
            return -1;
        first += count;
        if (flags)
            *flags |= partFlags;
        count = keepNamesOfCity(group, part, count);
        for (short i = 0; i < count; i++) {
            if (size == found)
                return found;
            if (areBoth(areas != 0, areaCount > 0)) {
                for (short j = 0; j < areaCount; j++) {
                    if (!isNameId(areas[j]) || isNameInArea(part[i], areas[j])) {
                        names[found] = part[i];
                        found++;
                        break;
                    }
                }
            } else {
                names[found] = part[i];
                found++;
            }
        }
    } while (first < total);
    return found;
}
