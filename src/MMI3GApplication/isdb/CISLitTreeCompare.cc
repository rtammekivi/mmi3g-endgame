/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __lshrdi3=0x093caae0 */
#include "CISLitDecodeTree.h"

static inline int isNull(const void *text) { return text == 0; }
static inline int isPresent(const void *text) { return text != 0; }
static inline int isReached(const unsigned char *text, const unsigned char *end) { return text >= end; }
static inline int isDifferent(int first, int second) { return first != second; }
static inline int isAtMost(int value, int limit) { return value <= limit; }
static inline int isSet(unsigned long long code) { return code != 0; }

static const long long KeyMask = ~0xffLL;
static const long long LetterMask = ~0xffffLL;

int CISLitDecodeTree::compare(const unsigned char *first, const unsigned char *second, int size) const
{
    if (isNull(first) | isNull(second))
        return first - second;
    int byteOrder = 0;
    int order = 0;
    const unsigned char *end = size >= 0 ? first + size : 0;
    for (;;) {
        if (isPresent(end) & isReached(first, end)) {
            if (order)
                return order;
            return byteOrder;
        }
        int firstByte = *first;
        int secondByte = *second;
        if (!byteOrder)
            byteOrder = firstByte - secondByte;
        if (!firstByte) {
            if (secondByte)
                return -1;
            if (order)
                return order;
            return byteOrder;
        }
        if (!secondByte)
            return 1;
        if (firstByte == secondByte && m_table.m_nodes[firstByte].code == 0) {
            first++;
            second++;
            continue;
        }
        unsigned long long firstCode = findCombinedNode(&first);
        unsigned long long secondCode = findCombinedNode(&second);
        if (firstCode) {
            if (secondCode) {
                if (firstCode == secondCode)
                    continue;
                unsigned long long firstKey = firstCode & KeyMask;
                unsigned long long secondKey = secondCode & KeyMask;
                if (firstKey < secondKey) {
                    if ((firstCode & LetterMask) != (secondCode & LetterMask))
                        return -1;
                    if (!order)
                        order = -1;
                } else if (firstKey > secondKey) {
                    if ((firstCode & LetterMask) != (secondCode & LetterMask))
                        return 1;
                    if (!order)
                        order = 1;
                }
            } else {
                int difference = 0;
                int shift = 56;
                do {
                    int byte = (unsigned char)(firstCode >> shift);
                    if (!byte)
                        break;
                    int other = *second;
                    if (isDifferent(byte, other) & isAtMost(shift, 55)) {
                        unsigned long long code = findCombinedNode(&second);
                        if (code)
                            other = (unsigned char)(code >> 56);
                        else
                            other = *second++;
                    } else {
                        second++;
                    }
                    shift -= 8;
                    difference = byte - other;
                } while ((shift > 31) & (difference == 0));
                if (!difference) {
                    if (isSet(firstCode & 0xff0000)) {
                        difference = (unsigned char)(firstCode >> 16);
                        if (difference)
                            return difference;
                    }
                    if (!order)
                        order = (unsigned char)(firstCode >> 8);
                } else {
                    return difference;
                }
            }
        } else if (secondCode) {
            int difference = 0;
            int shift = 56;
            do {
                int byte = (unsigned char)(secondCode >> shift);
                if (!byte)
                    break;
                int other = *first;
                if (isDifferent(other, byte) & isAtMost(shift, 55)) {
                    unsigned long long code = findCombinedNode(&first);
                    if (code)
                        other = (unsigned char)(code >> 56);
                    else
                        other = *first++;
                } else {
                    first++;
                }
                shift -= 8;
                difference = other - byte;
            } while ((shift > 31) & (difference == 0));
            if (!difference) {
                if (isSet(secondCode & 0xff0000)) {
                    difference = -(int)(unsigned char)(secondCode >> 16);
                    if (difference)
                        return difference;
                }
                if (!order)
                    order = -(int)(unsigned char)(secondCode >> 8);
            } else {
                return difference;
            }
        } else {
            int difference = *first++ - *second++;
            if (difference)
                return difference;
        }
    }
}
