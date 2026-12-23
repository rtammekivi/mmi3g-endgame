/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-cse-skip-blocks */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 strlen=0x0804cc08 */
#include "mmiLibrary.h"

enum { MAX_WAY_NAMES = 32, NO_LENGTH = -1 };

extern const char s_streetKinds[] __asm__("s_098a1da0");

extern "C" unsigned strlen(const char *text);

void movePoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c5a4");
int firstVectorInBox(SMmiVectorIterator *iterator, SMmiVector *vector, const SKdvPoint *from, const SKdvPoint *to)
    __asm__("FUN_08272044");
int startsWith(unsigned name, const char *text, int length) __asm__("FUN_08ed8ef8");
int readWayNames(unsigned way, const char *kinds, unsigned *names) __asm__("FUN_08ed9084");
int nearestWayNames(const SKdvPoint *point, int distance, const char *text, const char *kinds, unsigned *nearestWay,
                    unsigned *names, int size) __asm__("FUN_08ed9894");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int nearestWayNames(const SKdvPoint *point, int distance, const char *text, const char *kinds, unsigned *nearestWay,
                    unsigned *names, int size)
{
    SMmiVectorIterator iterator;
    SMmiVector vector;
    unsigned wayNames[MAX_WAY_NAMES];
    unsigned current;
    unsigned nearestDistance = 0xffffffff;
    unsigned way;
    int nameCount = 0;
    if (!kinds)
        kinds = s_streetKinds;
    SKdvPoint from = *point;
    SKdvPoint to = *point;
    int length = NO_LENGTH;
    if (text)
        length = strlen(text);
    movePoint(&from, -distance, -distance);
    movePoint(&to, distance, distance);
    for (int error = firstVectorInBox(&iterator, &vector, &from, &to); !error; error = nextVector(&iterator, &vector)) {
        way = vector.m_way;
        current = nearestOnSegment(&vector.m_first, &vector.m_last, point, 0);
        if (current < nearestDistance) {
            int found = 0;
            int count = readWayNames(way, kinds, wayNames);
            for (short i = 0; i < count; i++) {
                if (length > 0) {
                    if (*text != '!') {
                        if (!startsWith(wayNames[i], text, length))
                            continue;
                    } else if (length > 1) {
                        if (startsWith(wayNames[i], text + 1, length - 1))
                            continue;
                    }
                }
                nearestDistance = current;
                if (nearestWay)
                    *nearestWay = way;
                if (areBoth(names != 0, found < size)) {
                    names[found] = wayNames[i];
                    found++;
                }
            }
            if (found > 0)
                nameCount = found;
        }
    }
    return nameCount;
}
