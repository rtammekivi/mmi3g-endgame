/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    short m_version;
    const char *m_codes;
    int m_count;
    unsigned m_size;
} SXacTmcCodes;

extern char g_tmcLock[] __asm__("d_09433774");
extern const char s_locked[] __asm__("s_09433558");
extern const char s_changed[] __asm__("s_0943358c");
void xacGetPartPlace(SXacGlobals *state, int part, short *place, short *layer) __asm__("FUN_08275764");
const void *xacTmcBlock(int place, int layer) __asm__("FUN_08eb3bd4");
int xacReadTmcCodes(const void *block, SXacTmcCodes *codes) __asm__("FUN_0827e4c8");
int xacGetLayerNames(SXacGlobals *state, int area, int place, int part, int letters, short size, short *count,
                     unsigned *names, int *types) __asm__("FUN_082740bc");

static inline SXacGlobals *xacCurrentState(void)
{
    SXacGlobals *state = xacGlobals();
    if (state)
        return state;
    return 0;
}

int xacGetTmcCodes(unsigned vector, int isReversed, int direction, int size, short *count,
                   unsigned *codes) __asm__("FUN_082757ec");

int xacGetTmcCodes(unsigned vector, int isReversed, int direction, int size, short *count, unsigned *codes)
{
    unsigned names[32];
    int types[32];
    short found;
    SXacTmcCodes table;
    short place;
    short layer;
    int mark;
    int part;
    unsigned letters;
    SXacGlobals *state;

    if (!count)
        return -1;
    if (!codes)
        return -1;
    *count = 0;
    if (size <= 0)
        return 0;
    xacLock(g_tmcLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, vector);
        goto failed;
    }
    part = vector >> 16;
    letters = vector & 0x7ffe;
    state = xacCurrentState();
    xacGetPartPlace(state, part, &place, &layer);
    if (place == -1)
        goto failed;
    if (layer == -1)
        goto failed;
    if (xacReadTmcCodes(xacTmcBlock(place, layer), &table))
        goto failed;
    found = 0;
    if (xacGetLayerNames(state, place, layer, part, letters, 32, &found, names, types))
        goto failed;
    if (table.m_version == 0)
        goto failed;
    const char *data = table.m_codes;
    unsigned length = table.m_size;
    if (data && table.m_count) {
        short used = 0;
        int i;
        int want = isReversed;
        if (direction == 2)
            want = -1;
        else if (direction == 1)
            want ^= 1;
        for (i = 0; i < found; i++) {
            if (types[i] == 4) {
                unsigned code;
                unsigned offset = (names[i] & 0xffff) << 2;
                if (offset >= length)
                    goto failed;
                code = xacSwap32(*(const unsigned *)(data + offset));
                if (want != (code >> 19 & 1)) {
                    codes[used] = code;
                    used++;
                    if (used >= size)
                        break;
                }
            }
        }
        *count = used;
    }
    if (mark != xacCheckMark()) {
        xacTrace(s_changed, vector);
        goto failed;
    }
    xacUnlock(g_tmcLock, 528);
    return 0;
failed:
    xacUnlock(g_tmcLock, 533);
    return -1;
}
