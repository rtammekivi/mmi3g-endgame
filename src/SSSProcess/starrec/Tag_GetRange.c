/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

#define RANGE_MIN(range) ((int)(((range) & 0xff00) >> 8))
#define RANGE_MAX(range) ((int)((range) & 0xff))

unsigned int Tag_GetRange(struct Tag *tag)
{
    int min = 1000;
    int max = -1;
    unsigned int range;

    for (; tag != 0; tag = tag->next) {
        if (tag->type == 5) {
            range = Tag_GetRange(tag->u.child);
            if (range != 0) {
                if (min > RANGE_MIN(range))
                    min = RANGE_MIN(range);
                if (max < RANGE_MAX(range))
                    max = RANGE_MAX(range);
            }
        } else if (tag->type == 0) {
            range = tag->u.range;
            if (range != (unsigned int)-1) {
                if (min > RANGE_MIN(range))
                    min = RANGE_MIN(range);
                if (max < RANGE_MAX(range))
                    max = RANGE_MAX(range);
            }
        }
    }
    if (min == 1000 && max == -1)
        return 0;
    return min << 8 | max;
}
