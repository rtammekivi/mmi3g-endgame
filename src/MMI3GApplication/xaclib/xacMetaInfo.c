/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/xaclib */

#include "xacTrace.h"
#include "xacVectors.h"

typedef struct {
    unsigned m_kind : 3;
    unsigned m_roadClass : 3;
    unsigned m_reserved6 : 3;
    unsigned m_restriction : 2;
    unsigned m_level : 3;
    unsigned m_isMinor : 1;
    unsigned m_isReversed : 1;
    unsigned m_isReverse : 1;
    unsigned m_reserved17 : 1;
    unsigned m_ownRestriction : 2;
    unsigned m_reserved20 : 4;
    unsigned char m_scale;
    unsigned char m_value;
    int m_length;
    int m_otherLength;
    unsigned m_link;
} SXacMetaLink;

typedef struct {
    signed char m_count;
    SXacMetaLink m_links[32];
} SXacMetaInfo;

typedef struct {
    char m_reserved0[28];
    unsigned char m_flags[2048][4];
} SXacVectorAttributes;

enum { META_CROSS = 2, META_SIGN = 3, META_CROSS_EXT = 4, META_WIDE = 7 };

extern const char s_source[] __asm__("s_09432a7c");
#define XAC_SOURCE_FILE s_source
extern char g_metaLock[] __asm__("d_094332dc");
extern const char s_locked[] __asm__("s_09432c78");
extern const char s_noVector[] __asm__("s_09432cac");
extern const char s_badVector[] __asm__("s_09432ce0");
extern const char s_noAttributes[] __asm__("s_09432d14");
extern const char s_changed[] __asm__("s_09432d50");
extern const char s_noCross[] __asm__("s_09432d84");

SXacVectorAttributes *xacGetVectorAttributes(void) __asm__("FUN_08eb3874");
int xacGetMetaInfo(unsigned link, int direction, SXacMetaInfo *info) __asm__("FUN_08273434");

static inline int isSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

static inline int testBit(unsigned value, int bit)
{
    return (value >> bit & 1) ? 1 : 0;
}

static inline int isClear(unsigned value, int bit)
{
    return !(value >> bit & 1);
}

static inline int readLength(const short *data)
{
    unsigned value = XAC_BE16(*data);
    return (value & 0xfff) << ((int)(value & 0x7000) >> 11);
}

int xacGetMetaInfo(unsigned link, int direction, SXacMetaInfo *info)
{
    SXacBlockIndex idx;
    unsigned high;
    unsigned low;
    unsigned word;
    unsigned target;
    int hasMore;
    int mark;
    int isReversed;
    unsigned version;
    int cross;
    int crossDirection;
    int isExtension;
    int isLong;
    unsigned offset;
    const char *block;
    const char *entry;
    if (!info) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 2245);
        return -1;
    }
    xacLock(g_metaLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, link, direction);
        goto failed;
    }
    block = (const char *)xacGetVectorBlock(link >> 16);
    if (!block)
        goto failed;
    version = XAC_BE16(((SXacVectorBlock *)block)->m_version);
    offset = link & 0x7ffe;
    if (xacFindBlockIndex(block, &idx))
        goto failed;
    if (idx.m_offsets) {
        unsigned index = offset >> 1;
        if (index >= idx.m_count)
            goto failed;
        offset = idx.m_offsets[index];
        __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
        offset = (unsigned short)offset;
        offset *= 2;
    }
    high = (unsigned char)block[offset++];
 low = (unsigned char)block[offset++];
    int kind = high & 0xc0;
    if (kind != 0xc0) {
        if (kind == 0)
            xacTrace(s_noVector, link, direction);
        else
            xacTrace(s_badVector, link, direction);
        goto failed;
    }
    high = (unsigned char)block[offset++];
    low = (unsigned char)block[offset++];
    if (direction == 1) {
        if (isClear(high, 5))
            goto failed;
    } else if (direction == 0) {
        if (isClear(high, 4))
            goto failed;
    }
    isReversed = testBit(high, 5);
    isLong = isSet(high, 6);
    if (isLong)
        offset += 2;
    if (isClear(high, 3)) {
        unsigned attribute = (high & 7) << 8 | low;
        entry = (const char *)xacGetVectorAttributes();
        if (!entry) {
            xacTrace(s_noAttributes, link, direction);
            goto failed;
        }
        entry += 28;
        attribute <<= 2;
        entry += attribute;
        high = (unsigned char)*entry;
        if ((signed char)high < 0) {
            high = (unsigned char)block[offset];
            offset += 2;
        }
        word = high;
        entry += 2;
        if (*entry < 0)
            offset += 2;
        if (isSet(high, 6))
            offset += 4;
        if (isSet(high, 4))
            offset += 4;
        if (isSet(high, 5)) {
            high = (unsigned char)block[offset];
            offset += 2;
            while (isSet(high, 6)) {
                high = (unsigned char)block[offset];
                offset += 2;
            }
        }
    } else {
        unsigned tail = offset;
        if (isLong)
            offset -= 2;
        offset -= 2;
        offset -= ((high & 7) << 8 | low) * 2;
        word = XAC_BE16(*(const short *)(block + offset));
        offset += 2;
        if (isSet(word, 14))
            offset += 2;
        unsigned attribute = word & 0x7ff;
        entry = (const char *)xacGetVectorAttributes();
        if (!entry) {
            xacTrace(s_noAttributes, link, direction);
            goto failed;
        }
        entry += 28;
        attribute <<= 2;
        word = (unsigned char)entry[attribute];
        if ((signed char)word < 0)
            word = (unsigned char)block[offset];
        offset = tail;
    }
    if (version > 3 && isSet(word, 3)) {
        word = XAC_BE16(*(const short *)(block + offset));
        offset += 2;
        while (isSet(word, 14)) {
            word = XAC_BE16(*(const short *)(block + offset));
            offset += 2;
            if (isSet(word, 13)) {
                int tmp = *(const short *)(block + offset);
                __asm__("swap.b %0, %0;" : "=r"(tmp) : "0"(tmp));
                offset += 2;
                if (isSet((unsigned short)tmp, 14))
                    offset += 2;
            }
        }
    }
    if (((((int)(unsigned char)block[57] >> 1 & 3) - 1) & 3) + 1 > 1) {
        offset += 2;
        if (version == 2 || (version > 2 && block[61] < 0))
            offset += 2;
    }
    crossDirection = -1;
    target = 0;
    int number = 0;
    cross = -1;
    do {
        high = (unsigned char)block[offset++];
        low = (unsigned char)block[offset++];
        hasMore = high & 0x40;
        int hasLength = 0;
        int hasOther = 0;
        int hasTarget = 0;
        int hasBlock = 0;
        isExtension = 0;
        switch (high & 3) {
        case 0:
            info->m_links[number].m_roadClass = (high & 0x1c) >> 2;
            info->m_links[number].m_kind = 0;
            info->m_links[number].m_reserved6 = (int)(low & 0xe0) >> 5;
            info->m_links[number].m_restriction = (low & 0x18) >> 3;
            info->m_links[number].m_level = low & 7;
            info->m_links[number].m_isReversed = isReversed;
            hasOther = 1;
            hasTarget = 1;
            hasBlock = isSet(high, 5);
            break;
        case 1:
            info->m_links[number].m_roadClass = (high & 0x1c) >> 2;
            info->m_links[number].m_kind = 1;
            info->m_links[number].m_reserved6 = (int)(low & 0xe0) >> 5;
            info->m_links[number].m_restriction = (low & 0x18) >> 3;
            info->m_links[number].m_level = low & 7;
            info->m_links[number].m_isReversed = isReversed;
            hasLength = 1;
            hasOther = 1;
            hasTarget = 1;
            hasBlock = isSet(high, 5);
            break;
        case 2:
            info->m_links[number].m_reserved17 = testBit(high, 4);
            info->m_links[number].m_ownRestriction = (high & 0xc) >> 2;
            info->m_links[number].m_kind = META_CROSS;
            info->m_links[number].m_restriction = (int)(low & 0xc0) >> 6;
            info->m_links[number].m_isReversed = testBit(low, 5);
            info->m_links[number].m_scale = low & 0x1f;
            info->m_links[number].m_length = 0;
            info->m_links[number].m_otherLength = 0;
            isReversed = 0;
            hasTarget = 1;
            hasBlock = isSet(high, 5);
            cross = number;
            crossDirection = info->m_links[number].m_isReversed;
            break;
        case 3:
            if ((high & 7) == 7) {
                unsigned third = (unsigned char)block[offset++];
                low = (unsigned char)block[offset++];
                info->m_links[number].m_kind = META_WIDE;
                info->m_links[number].m_roadClass = (third & 0x1c) >> 2;
                info->m_links[number].m_isMinor = third & 1;
                info->m_links[number].m_reserved6 = (int)(low & 0xe0) >> 5;
                info->m_links[number].m_restriction = (low & 0x18) >> 3;
                info->m_links[number].m_level = low & 7;
                info->m_links[number].m_isReversed = isReversed;
                hasLength = 1;
                hasOther = 1;
                hasTarget = 1;
                hasBlock = isSet(high, 5);
            } else if ((high & 15) == 3) {
                info->m_links[number].m_isReversed = testBit(high, 4);
                info->m_links[number].m_kind = META_SIGN;
                info->m_links[number].m_value = low;
                hasOther = 1;
                hasTarget = 1;
                hasBlock = isSet(high, 5);
            } else {
                if (cross == -1) {
                    xacTrace(s_noCross, link, direction);
                    goto failed;
                }
                if (crossDirection == direction)
                    info->m_links[cross].m_kind = META_CROSS_EXT;
                hasLength = 1;
                hasOther = 1;
                isExtension = 1;
            }
            break;
        }
        if (hasLength) {
            if (isExtension) {
                if (crossDirection == direction)
                    info->m_links[cross].m_length = readLength((const short *)(block + offset));
            } else {
                info->m_links[number].m_length = readLength((const short *)(block + offset));
            }
            offset += 2;
        }
        if (hasOther) {
            if (isExtension) {
                if (crossDirection == direction)
                    info->m_links[cross].m_otherLength = readLength((const short *)(block + offset));
            } else {
                info->m_links[number].m_otherLength = readLength((const short *)(block + offset));
            }
            offset += 2;
        }
        if (hasTarget) {
            target = (block[offset++] & 0x7f) << 8;
            target |= (unsigned char)block[offset++];
            info->m_links[number].m_isReverse = target & 1;
            target &= 0x7ffe;
        }
        unsigned region;
        if (hasBlock) {
            int step = *(const short *)(block + offset);
            offset += 2;
            __asm__ ("swap.b %0, %0;" : "=r" (step) : "0" (step));
            step &= 0x7fff;
            int base = (short)((SXacVectorBlock *)block)->m_firstNumber;
            __asm__ ("swap.b %0, %0;" : "=r" (base) : "0" (base));
            region = (unsigned short)(base + step);
        } else {
            region = link >> 16;
        }
        info->m_links[number].m_link = region << 16 | (target & 0x7ffe);
        if (info->m_links[number].m_isReversed == direction)
            number++;
        if (isExtension) {
            cross = -1;
            crossDirection = -1;
        }
    } while (number < 32 && hasMore);
    info->m_count = number;
    if (mark != xacCheckMark()) {
        xacTrace(s_changed, link, direction);
        goto failed;
    }
    xacUnlock(g_metaLock, 2798);
    return 0;
failed:
    xacUnlock(g_metaLock, 2803);
    return -1;
}
