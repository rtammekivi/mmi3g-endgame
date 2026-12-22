/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacVectors.h"
#include "xacTrace.h"

extern const char s_xac_vect[] __asm__("s_09432a7c");
extern const char s_noCheckMark[] __asm__("s_09432b54");
extern const char s_checkMarkChanged[] __asm__("s_09432b88");
extern char g_vectorMutex[] __asm__("d_094332bc");
extern const signed char g_lengthFactors[] __asm__("d_09432a00");
#define XAC_SOURCE_FILE s_xac_vect

int xacNextVectorOffset(const char *block, unsigned offset) __asm__("FUN_08272350");
int xacSetVectorKinds(unsigned kinds) __asm__("FUN_0827275c");
int xacGetVectorKinds(unsigned char *kinds) __asm__("FUN_08272798");
int xacReadVectorAt(SXacGlobals *state, char *block, unsigned number, unsigned offset, int direction,
                    SXacVectorInfo *info, int mode) __asm__("FUN_08272ef4");
int xacReadVector(SXacGlobals *state, unsigned id, int direction, SXacVectorInfo *info, int mode)
    __asm__("FUN_08273058");
int xacGetVectorInfo(unsigned id, int direction, SXacVectorInfo *info, int mode) __asm__("FUN_082730b8");
int xacGetElementSize(const char *element) __asm__("FUN_082733b4");
int xacScaleLength(int factor, int length) __asm__("FUN_08273c4c");

int xacNextVectorOffset(const char *block, unsigned offset)
{
    const short *position = (const short *)(block + offset);
    unsigned value;
    for (;;) {
        value = XAC_BE16(*position++);
        if (!(value & 0xc000)) {
            if (value == 0) {
                short flags = XAC_BE16(position[5]);
                position += flags < 0 ? 8 : 6;
            } else {
                return (unsigned short)(value * 2);
            }
        } else if ((short)value < 0) {
            short next;
            do {
                next = XAC_BE16(*position++);
            } while (next < 0);
        }
    }
}

int xacSetVectorKinds(unsigned kinds)
{
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    if ((kinds & 0x1e) == 0)
        return -1;
    state->m_vectorKinds = kinds;
    return 0;
}

int xacGetVectorKinds(unsigned char *kinds)
{
    if (!kinds) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1256);
        return -1;
    }
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    *kinds = state->m_vectorKinds;
    return 0;
}

int xacReadVector(SXacGlobals *state, unsigned id, int direction, SXacVectorInfo *info, int mode)
{
    unsigned number = id >> 16;
    char *block = (char *)xacGetVectorBlock(number);
    if (!block)
        return -1;
    return xacReadVectorAt(state, block, number, id & 0x7ffe, direction, info, mode);
}

int xacGetVectorInfo(unsigned id, int direction, SXacVectorInfo *info, int mode)
{
    int mark;
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    XAC_ASSERT(info, 521);
    xacLock(g_vectorMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_noCheckMark, id, direction);
    } else if (xacReadVector(state, id, direction, info, mode) == 0) {
        if (mark != xacCheckMark()) {
            xacTrace(s_checkMarkChanged, id, direction);
        } else {
            xacUnlock(g_vectorMutex, 541);
            return 0;
        }
    }
    xacUnlock(g_vectorMutex, 546);
    return -1;
}

int xacGetElementSize(const char *element)
{
    unsigned char kind;
    short size;
    if (!element)
        return 0;
    kind = *element;
    if ((kind & 0xc0) == 0x80) {
        size = (kind >> 5) & 1 ? 8 : 6;
        if ((kind & 15) == 15) {
            short points = element[size] << 8 | (unsigned char)element[size + 1];
            size = points * 2 + size + 2;
        } else {
            size += (kind & 15) * 2;
        }
        if ((kind >> 4) & 1)
            size += 2;
        return size;
    }
    return (kind & 0xc0) == 0xc0 ? 20 : 4;
}

int xacScaleLength(int factor, int length)
{
    XAC_ASSERT((unsigned short)factor < 16, 2842);
    XAC_ASSERT(length >= 0, 2843);
    if (factor < 0)
        factor = 0;
    else if (factor > 15)
        factor = 16;
    if (length < 5)
        length = 5;
    return g_lengthFactors[factor] * length >> 1;
}
