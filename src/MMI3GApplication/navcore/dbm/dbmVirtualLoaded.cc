/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fno-defer-pop */
#include "../../xaclib/xacEndian.h"
#include "dbmLayers.h"
#include "dbmTrace.h"

enum { BASE_LAYER = 1, MAX_LAYER = 4, NO_INDEX = 0xffff };
enum { TYPE_REDUCED = 44, TYPE_LOADED = 45 };
enum { PART_VIRTUAL = 0x40, PARTS_COMPLETE = 0x48 };

struct SGroupBlock {
    int m_unknown0[4];
    unsigned m_size;
    int m_unknown20[8];
    unsigned short m_number;
};

extern STraceChannel traceDbmWarning __asm__("d_09a5be58");
extern const char s_illegalType[] __asm__("s_09899a6c");
extern const char s_illegalTypeBlock[] __asm__("s_09899a94");
extern const char s_wrongNumber[] __asm__("s_09899aa4");
extern const char s_outOfBounds[] __asm__("s_09899adc");

int feIndex(int fe) __asm__("FUN_08eb5bf4");
int isVirtualLoaded(int fe, int layer, short *found) __asm__("FUN_08ec448c");

static inline unsigned short swapShort(short value)
{
    __asm__("swap.b %0,%0" : "+r"(value));
    return value;
}

static inline int areDifferent(int first, int second)
{
    return first != second;
}

static inline short layerOfOffset(int fe, int offset)
{
    if (feIndex(fe))
        return -1;
    if (offset == -1)
        return 1;
    if (offset >= (int)s_dbmFes[fe].m_offsets[1])
        return 2;
    if (offset >= (int)s_dbmFes[fe].m_offsets[3])
        return 3;
    return offset >= s_dbmFes[fe].m_unknown16[1] ? 4 : -1;
}

static inline short loadedBaseLayer(int fe, int layer)
{
    int offset = 0;
    unsigned short last = NO_INDEX;
    if (feIndex(fe))
        return -1;
    const SMemoryBlock *memory = (const SMemoryBlock *)s_dbmFes[(short)fe].m_unknown104;
    if (!memory->m_data)
        return 0;
    if (memory->m_type == TYPE_REDUCED)
        return memory->m_unknown28 == 1 ? 1 : -1;
    if (memory->m_type != TYPE_LOADED) {
        dbmTrace(&traceDbmWarning, s_illegalType, fe);
        traceBlock(s_illegalTypeBlock, memory);
        return -1;
    }
    unsigned short count;
    unsigned short first;
    const char *block = memory->m_data;
    unsigned size = memory->m_size;
    getLayerBlocks(fe, BASE_LAYER, (short *)&count, (short *)&first);
    unsigned short i;
    for (i = 0; i < count; i++) {
        if (!s_layers[first + i].m_data)
            break;
        last = i;
    }
    if (i == NO_INDEX)
        return 0;
    if (i + 1 == count)
        return 1;
    i = 0;
    do {
        const SGroupBlock *group = (const SGroupBlock *)block;
        int length = xacSwap32(group->m_size) + 20;
        if (areDifferent(i + first, swapShort(group->m_number))) {
            dbmTrace(&traceDbm, s_wrongNumber, i + first, swapShort(group->m_number));
            break;
        }
        offset += length;
        block += length;
        if ((unsigned)offset > size) {
            dbmTrace(&traceDbm, s_outOfBounds);
            offset = size;
            break;
        }
        i++;
    } while (i <= last);
    short found = layerOfOffset(fe, offset);
    return !isEither(found == -1, found > layer);
}

int isVirtualLoaded(int fe, int layer, short *found)
{
    if (!found)
        return -1;
    *found = layer;
    if ((unsigned short)(layer - 1) > MAX_LAYER - 1)
        return -1;
    if (layer == BASE_LAYER)
        return 0;
    short i;
    for (i = BASE_LAYER; i < layer; i++) {
        if (i == BASE_LAYER) {
            if ((~(unsigned)loadedParts(-1, fe, BASE_LAYER) >> 6 ^ 1) & 1) {
                *found = i;
                if (loadedBaseLayer(fe, layer))
                    return 1;
                break;
            }
        } else if (!(~loadedParts(-1, fe, i) & PARTS_COMPLETE)) {
            *found = i;
            break;
        }
    }
    return 0;
}
