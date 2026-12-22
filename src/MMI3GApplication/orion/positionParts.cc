/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
#include "COrionContainerObject.h"

class CPartSorter {
public:
    CPartSorter(SOrionContainerPart **parts, UInt32 amount) : m_parts(parts), m_amount(amount) {}
    ~CPartSorter()
    {
        m_parts = 0;
        m_amount = 0;
    }
    void sort(UInt32 first, UInt32 amount) __asm__("FUN_08ce4154");

private:
    static int compare(const SOrionContainerPart *left, const SOrionContainerPart *right)
    {
        int difference = left->m_alignment - right->m_alignment;
        if (difference)
            return difference;
        difference = left->m_size - right->m_size;
        if (difference)
            return difference;
        difference = reinterpret_cast<int>(right) - reinterpret_cast<int>(left);
        if (difference)
            return difference;
        return 0;
    }
    static void swap(SOrionContainerPart *&left, SOrionContainerPart *&right)
    {
        SOrionContainerPart *part = left;
        left = right;
        right = part;
    }

    SOrionContainerPart **m_parts;
    UInt32 m_amount;
};

extern const CGnTraceContext tracePositionParts __asm__("d_0982a968");
extern const char s_alignmentPositive[] __asm__("s_0982a29c");
extern const char s_alignmentBroken[] __asm__("s_0982a2b8");

void CPartSorter::sort(UInt32 first, UInt32 amount)
{
    if (amount <= 1)
        return;
    swap(m_parts[first], m_parts[first + (amount >> 1)]);
    int left = 1;
    int right = amount - 1;
    while (true) {
        while (true) {
            if (left > right)
                goto partitioned;
            if (compare(m_parts[first + left], m_parts[first]) <= 0)
                break;
            left++;
        }
        while (true) {
            if (right < left)
                goto partitioned;
            if (compare(m_parts[first + right], m_parts[first]) > 0)
                break;
            right--;
        }
        swap(m_parts[first + left], m_parts[first + right]);
        left++;
        right--;
    }
partitioned:
    amount -= left;
    if (static_cast<int>(amount) > 1)
        sort(first + left, amount);
    if (left > 1) {
        left--;
        UInt32 last = first + left;
        swap(m_parts[first], m_parts[last]);
        if (left > 1)
            sort(first, left);
    }
}

static inline int isUsed(const UInt8 *usedBits, UInt32 position)
{
    UInt32 index = position >> 3;
    UInt32 shift = position & 7;
    return (usedBits[index] >> shift) & 1;
}

static inline void setUsed(UInt8 *usedBits, UInt32 position)
{
    UInt8 &bits = usedBits[position >> 3];
    bits |= 1 << (position & 7);
}

void positionParts(SOrionContainerPart **parts, UInt32 amount, UInt8 *usedBits)
{
    CGnTraceScope trace(&tracePositionParts);
    CPartSorter sorter(parts, amount);
    sorter.sort(0, amount);
    for (UInt16 i = 0; i < amount; i++) {
        SOrionContainerPart *part = parts[i];
        if (part->m_kind == PartKind_Direct) {
            if (part->m_alignment > 0) {
                UInt32 size = part->m_size;
                if (size) {
                    UInt32 position = 0;
                    UInt32 bit;
                retry:
                    for (bit = 0; bit < size; bit++) {
                        if (isUsed(usedBits, position + bit)) {
                            position += part->m_alignment;
                            goto retry;
                        }
                    }
                    part->m_offset = position;
                    for (bit = 0; bit < part->m_size; bit++)
                        setUsed(usedBits, position + bit);
                } else {
                    UInt32 position = 0;
                    while (isUsed(usedBits, position))
                        position += part->m_alignment;
                    part->m_offset = position;
                }
            } else {
                GN_ASSERT(&tracePositionParts, GnError, 0x1c6, s_alignmentPositive, (s_alignmentBroken));
                return;
            }
        }
    }
}
