/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc __udivsi3_i4=0x0804a33c */
#include "COrionContainerObject.h"
#include "COrionDecompression.h"
#include "COrionPartLayout.h"

enum { MaximumPartAmount = 256, UninitializedData = 0xcc };
enum { Type_Structure = 0xc0, Type_Array = 0xd0 };

extern const CGnTraceContext traceCalculateOffsets __asm__("d_0982a974");
extern const char s_partTypeBroken[] __asm__("s_0982a324");
extern const char s_typeStructure[] __asm__("s_0982a338");
extern const char s_compositeTypeBroken[] __asm__("s_0982a358");
extern const char s_kindStructure[] __asm__("s_0982a378");
extern const char s_typeArray[] __asm__("s_0982a3a0");
extern const char s_kindArray[] __asm__("s_0982a3bc");

static inline UInt32 getUsedSize(const UInt8 *usedBits, UInt32 size)
{
    while (size) {
        if (isUsed(usedBits, size - 1))
            break;
        size--;
    }
    return size;
}

static inline UInt32 getMaximumSize(const SOrionContainerPart *part)
{
    UInt32 alignment = part->m_alignment > 1 ? part->m_alignment : 1;
    return part->m_size + alignment;
}

Bool COrionContainerObject::calculateOffsets(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceCalculateOffsets);
    SOrionContainerPart *parts[MaximumPartAmount];
    SOrionContainerPart *arrayParts[MaximumPartAmount];
    char *next;
    UInt16 i;
    next = data() + creation.m_objectIndexOffset;
    for (i = 0; i < creation.m_compositeAmount; i++) {
        SOrionComposite *composite = creation.m_composites[i];
        SOrionComposite *base = 0;
        if (composite->m_kind == CompositeKind_Table && (base = composite->m_base)) {
            composite->m_alignment = base->m_alignment;
            composite->m_maximumSize = base->m_size;
        } else {
            composite->m_alignment = 8;
            composite->m_maximumSize = 0;
        }
        UInt16 partAmount = 0;
        for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
            SOrionContainerMember *member = composite->m_members[j];
            if (member->m_matchState != MatchState_Matched)
                continue;
            SOrionArrayDescription *array = 0;
            if (member->m_kind == PartKind_Constant) {
                array = static_cast<SOrionTableMember *>(member)->m_array;
                if (array) {
                    array->m_alignment = 1;
                    array->m_maximumSize = 0;
                }
            }
            UInt16 arrayPartAmount = 0;
            for (UInt8 k = 0; k < member->m_partAmount; k++) {
                SOrionContainerPart *part = member->m_parts[k];
                if (part->m_type == Type_Structure) {
                    if (member->m_type != part->m_type) {
                        GN_ASSERT(&traceCalculateOffsets, GnError, 0x782, s_typeStructure, (s_partTypeBroken));
                        return false;
                    }
                    SOrionComposite *memberComposite = member->m_composite;
                    if (memberComposite->m_kind != CompositeKind_Structure) {
                        GN_ASSERT(&traceCalculateOffsets, GnError, 0x78b, s_kindStructure, (s_compositeTypeBroken));
                        return false;
                    }
                    part->m_alignment = memberComposite->m_alignment;
                    part->m_size = memberComposite->m_size;
                } else if (part->m_type == Type_Array) {
                    if (member->m_type != part->m_type) {
                        GN_ASSERT(&traceCalculateOffsets, GnError, 0x79f, s_typeArray, (s_partTypeBroken));
                        return false;
                    }
                    SOrionComposite *memberComposite = member->m_composite;
                    if (memberComposite->m_kind != CompositeKind_Array) {
                        GN_ASSERT(&traceCalculateOffsets, GnError, 0x7a8, s_kindArray, (s_compositeTypeBroken));
                        return false;
                    }
                    part->m_alignment = memberComposite->m_alignment;
                    part->m_size = memberComposite->m_size;
                }
                if (part->m_kind == PartKind_Direct) {
                    int isCompositePart = (array == 0) | (k <= 1);
                    if (isCompositePart) {
                        composite->m_alignment = leastCommonMultiple(composite->m_alignment, part->m_alignment);
                        composite->m_maximumSize = composite->m_maximumSize + getMaximumSize(part) - 1;
                        parts[partAmount] = part;
                        partAmount++;
                    } else {
                        array->m_alignment = leastCommonMultiple(array->m_alignment, part->m_alignment);
                        array->m_maximumSize = array->m_maximumSize + getMaximumSize(part) - 1;
                        arrayParts[arrayPartAmount] = part;
                        arrayPartAmount++;
                    }
                }
            }
            if (array) {
                UInt32 size = (array->m_maximumSize + 7) >> 3;
                array->m_usedBits = reinterpret_cast<UInt8 *>(next);
                next += size;
                memset(array->m_usedBits, 0, size);
                positionParts(arrayParts, arrayPartAmount, array->m_usedBits);
                array->m_size = getUsedSize(array->m_usedBits, array->m_maximumSize);
                array->m_distance = alignUp(array->m_alignment, array->m_size);
                array->m_alignment = leastCommonMultiple(array->m_alignment, 8);
            }
        }
        UInt32 size = (composite->m_maximumSize + 7) >> 3;
        composite->m_usedBits = reinterpret_cast<UInt8 *>(next);
        next += size;
        memset(composite->m_usedBits, 0, size);
        if (composite->m_kind == CompositeKind_Table && composite->m_base) {
            UInt32 baseSize = (composite->m_base->m_size + 7) >> 3;
            if (baseSize)
                memcpy(composite->m_usedBits, composite->m_base->m_usedBits, baseSize);
        }
        positionParts(parts, partAmount, composite->m_usedBits);
        composite->m_size = getUsedSize(composite->m_usedBits, composite->m_maximumSize);
        if (composite->m_kind == CompositeKind_Structure)
            composite->m_distance = alignUp(composite->m_alignment, composite->m_size);
        else if (composite->m_kind == CompositeKind_Array)
            composite->m_distance = alignUp(composite->m_alignment, composite->m_size);
    }
    char *first = data() + creation.m_objectIndexOffset;
    memset(first, UninitializedData, next - first);
    checkCreation(creation);
    return true;
}
