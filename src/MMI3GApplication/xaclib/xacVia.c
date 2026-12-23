/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac __movstrSI12_i4=0x0804d180 */
#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_viaSource[] __asm__("s_099297fc");
#define XAC_SOURCE_FILE s_viaSource
extern const char s_firstUnchecked[] __asm__("s_09929850");
extern const char s_firstChanged[] __asm__("s_09929874");
extern const char s_previousStale[] __asm__("s_09929898");
extern const char s_previousChanged[] __asm__("s_099298c0");
extern const char s_nextStale[] __asm__("s_099298e8");
extern const char s_nextChanged[] __asm__("s_09929910");
extern char g_firstViaMutex[] __asm__("d_0992994c");
extern char g_previousViaMutex[] __asm__("d_0992996c");
extern char g_nextViaMutex[] __asm__("d_0992998c");

typedef struct {
    int m_x;
    int m_y;
    char m_flags;
    char m_pad9;
    short m_layer;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    unsigned char m_radius;
    char m_29;
    char m_text[34];
} SXacViaPlace;

typedef struct {
    short m_version;
    short m_kind;
    int m_count;
    short m_textSize;
    int m_mark;
    int m_index;
    int m_isUnlimited;
    SXacPoint m_from;
    SXacPoint m_to;
    SXacViaPlace m_place;
    long long m_distance;
    long long m_limit;
} SXacVia;

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
char *xacGetViaChunk(void) __asm__("FUN_08eb3adc");
int xacGetCdMark(void) __asm__("FUN_08eb9f90");
char *strncpy(char *to, const char *from, unsigned size);
void *memcpy(void *to, const void *from, unsigned size);
long long xacGetViaLimit(unsigned long long distance) __asm__("FUN_08f476ac");
long long xacSquareDistance(const SXacPoint *from, const SXacPoint *to) __asm__("FUN_08f4779c");
int xacCheckVia(const SXacViaPlace *place, const SXacPoint *from, const SXacPoint *to, long long distance,
                long long limit) __asm__("FUN_08f477fc");
int xacReadVia(SXacVia *via, int step) __asm__("FUN_08f47a00");
int xacGetFirstVia(SXacVia *via, const SXacPoint *from, const SXacPoint *to) __asm__("FUN_08f47b5c");
int xacGetPreviousVia(SXacVia *via) __asm__("FUN_08f47d08");
int xacGetNextVia(SXacVia *via) __asm__("FUN_08f47dc8");

int xacReadVia(SXacVia *via, int step)
{
    char *chunk;
    const char *data;
    int size;

    if (!via) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 366);
        return -1;
    }
    if ((unsigned short)via->m_version <= 2)
        goto failed;
    size = (unsigned short)via->m_textSize + 28;
    chunk = xacGetViaChunk();
    if (!chunk)
        goto failed;
    chunk += 28;
    for (;;) {
        data = chunk + via->m_index * size;
        via->m_place.m_x = xacReadLong(data);
        data += 4;
        via->m_place.m_y = xacReadLong(data);
        data += 4;
        via->m_place.m_flags = 0;
        via->m_place.m_layer = XAC_SHORT(data);
        data += 2;
        via->m_place.m_12 = xacReadLong(data);
        data += 4;
        via->m_place.m_16 = xacReadLong(data);
        data += 4;
        via->m_place.m_20 = xacReadLong(data);
        data += 4;
        via->m_place.m_24 = xacReadLong(data);
        data += 4;
        via->m_place.m_radius = *data++;
        via->m_place.m_29 = *data++;
        strncpy(via->m_place.m_text, data, (unsigned short)via->m_textSize);
        via->m_place.m_text[(unsigned short)via->m_textSize - 1] = 0;
        if (via->m_isUnlimited)
            return 0;
        if (!xacCheckVia(&via->m_place, &via->m_from, &via->m_to, via->m_distance, via->m_limit))
            return 0;
        if (step == 1) {
            if (via->m_index >= via->m_count - 1)
                break;
            via->m_index++;
        } else {
            if (via->m_index <= 0)
                break;
            via->m_index--;
        }
    }
failed:
    return -1;
}

int xacGetFirstVia(SXacVia *via, const SXacPoint *from, const SXacPoint *to)
{
    const char *data;
    short high;

    if (!via) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 437);
        return -1;
    }
    if (!from)
        return -1;
    if (!to)
        return -1;
    via->m_count = 0;
    xacLock(g_firstViaMutex);
    via->m_mark = xacGetCdMark();
    if (via->m_mark < 0) {
        xacTrace(s_firstUnchecked);
        goto failed;
    }
    data = xacGetViaChunk();
    if (!data)
        goto failed;
    via->m_version = XAC_SHORT(data + 20);
    if ((unsigned short)via->m_version != 3)
        goto failed;
    data += 22;
    high = *data++ << 8;
    via->m_kind = high | (unsigned char)*data++;
    high = *data++ << 8;
    via->m_count = (unsigned short)(high | (unsigned char)*data++);
    high = *data++ << 8;
    via->m_textSize = high | (unsigned char)*data++;
    via->m_index = 0;
    via->m_from = *from;
    via->m_to = *to;
    if ((from->m_x || from->m_y) && (to->m_x || to->m_y)) {
        via->m_distance = xacSquareDistance(from, to);
        via->m_limit = xacGetViaLimit(via->m_distance);
        via->m_isUnlimited = 0;
    } else {
        via->m_distance = 0;
        via->m_limit = 0;
        via->m_isUnlimited = 1;
    }
    if ((unsigned short)via->m_version <= 2)
        goto failed;
    if (via->m_kind)
        goto failed;
    if (xacReadVia(via, 1))
        goto failed;
    if (via->m_mark != xacGetCdMark()) {
        xacTrace(s_firstChanged);
        goto failed;
    }
    xacUnlock(g_firstViaMutex, 506);
    return 0;
failed:
    xacUnlock(g_firstViaMutex, 511);
    return -1;
}

int xacGetPreviousVia(SXacVia *via)
{
    if (!via) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 525);
        return -1;
    }
    xacLock(g_previousViaMutex);
    if (via->m_mark != xacGetCdMark()) {
        xacTrace(s_previousStale);
        goto failed;
    }
    if (via->m_index <= 0)
        goto failed;
    via->m_index--;
    if (xacReadVia(via, -1))
        goto failed;
    if (via->m_mark != xacGetCdMark()) {
        xacTrace(s_previousChanged);
        goto failed;
    }
    xacUnlock(g_previousViaMutex, 559);
    return 0;
failed:
    xacUnlock(g_previousViaMutex, 564);
    return -1;
}

int xacGetNextVia(SXacVia *via)
{
    if (!via) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 578);
        return -1;
    }
    xacLock(g_nextViaMutex);
    if (via->m_mark != xacGetCdMark()) {
        xacTrace(s_nextStale);
        goto failed;
    }
    if (via->m_index >= via->m_count - 1)
        goto failed;
    via->m_index++;
    if (xacReadVia(via, 1))
        goto failed;
    if (via->m_mark != xacGetCdMark()) {
        xacTrace(s_nextChanged);
        goto failed;
    }
    xacUnlock(g_nextViaMutex, 612);
    return 0;
failed:
    xacUnlock(g_nextViaMutex, 617);
    return -1;
}
