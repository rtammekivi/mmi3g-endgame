/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "mmiLibrary.h"

enum { RADII = 3, SMALLEST_RADIUS = 250, MAX_WAYS = 10, ALL_LAYERS = 2 };

struct SRadii {
    short m_values[RADII];
};

extern const SRadii s_radii __asm__("d_098a1dba");

int readLayerFilter(unsigned char *filter) __asm__("FUN_08272798");
int setLayerFilter(int filter) __asm__("FUN_0827275c");
int setScale(SKdvPoint *point) __asm__("FUN_0827c314");
void movePoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c5a4");
int firstVectorInBox(SMmiVectorIterator *iterator, SMmiVector *vector, const SKdvPoint *from, const SKdvPoint *to)
    __asm__("FUN_08272044");
int readTimeZone(unsigned way, char *text, int size) __asm__("FUN_08edaf50");
int findTimeZone(const unsigned *ways, int count, int radius, char *text, SKdvPoint point, int size) __asm__("FUN_08edb030");

int findTimeZone(const unsigned *ways, int count, int radius, char *text, SKdvPoint point, int size)
{
    int i;
    unsigned char filter = 0;
    int isFilterChanged = 0;
    SMmiVectorIterator iterator;
    SMmiVector vector;
    SKdvPoint from;
    SKdvPoint to;
    SRadii radii = s_radii;
    int isDone = 0;
    int result = -1;
    *text = 0;
    for (i = 0; i < count; i++) {
        unsigned way = *ways++;
        if (way & 0x7ffe) {
            if (!readTimeZone(way, text, size))
                return 0;
        }
    }
    if (!readLayerFilter(&filter)) {
        isFilterChanged = 1;
        setLayerFilter(ALL_LAYERS);
    }
    if (point.m_x || point.m_y) {
        int smallest = SMALLEST_RADIUS;
        if (radius < smallest)
            radius = smallest;
        if (!point.m_scale)
            setScale(&point);
        for (i = 0; i < RADII && radii.m_values[i] <= radius;) {
            from = point;
            to = point;
            int distance = radii.m_values[i];
            movePoint(&from, -distance, -distance);
            movePoint(&to, distance, distance);
            int found = count;
            for (int error = firstVectorInBox(&iterator, &vector, &from, &to); !error; error = nextVector(&iterator, &vector)) {
                if (vector.m_way & 0x7ffe) {
                    if (++found > MAX_WAYS) {
                        isDone = 1;
                        result = -1;
                    }
                    if (!readTimeZone(vector.m_way, text, size)) {
                        isDone = 1;
                        result = 0;
                        break;
                    }
                    if (isDone)
                        break;
                }
            }
            i++;
            if (isDone)
                break;
        }
    }
    if (isFilterChanged)
        setLayerFilter(filter);
    return result;
}
