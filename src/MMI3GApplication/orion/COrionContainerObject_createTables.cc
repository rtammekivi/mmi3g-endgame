/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc __udivsi3_i4=0x0804a33c */
#include "COrionContainerObject.h"
#include "COrionDecompression.h"

extern const CGnTraceContext traceCreateTables __asm__("d_0982a92c");
extern const char s_status[] __asm__("s_09829bb4");
extern const char s_conversionFailed[] __asm__("s_09829da0");

void getTypeSize(EType type, UInt16 &alignment, UInt16 &size) __asm__("FUN_09254564");
EType getPartType(EType type, UInt32 part) __asm__("FUN_0925469c");
Bool convertValue(EType sourceType, const void *source, EType targetType, void *target) __asm__("FUN_0925483c");

static inline UInt32 greatestCommonDivisor(UInt32 a, UInt32 b)
{
    if (a == 0)
        return b;
    if (b == 0)
        return a;
    while (true) {
        UInt32 rest = a % b;
        a = b;
        if (rest == 0)
            break;
        b = rest;
    }
    return a;
}

static inline UInt16 leastCommonMultiple(UInt32 a, UInt32 b)
{
    return a * b / greatestCommonDivisor(a, b);
}

Bool COrionContainerObject::createTables(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceCreateTables);
    char *next = data() + creation.m_tableOffset;
    for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
        SOrionComposite *composite = creation.m_composites[i];
        if (composite->m_matchState != MatchState_Matched)
            continue;
        for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
            SOrionContainerMember *member = composite->m_members[j];
            if (member->m_matchState != MatchState_Matched)
                continue;
            SOrionArrayDescription *array = 0;
            if (member->m_kind == PartKind_Constant)
                array = member->m_array;
            for (UInt8 k = 0; k < member->m_partAmount; k++) {
                SOrionContainerPart *part = member->m_parts[k];
                UInt16 alignment = 1;
                UInt16 size = 0;
                EType type = static_cast<EType>(0);
                int isIndex = (array != 0) & (k <= 1);
                if (isIndex) {
                    type = Type_UInt32;
                    getTypeSize(type, alignment, size);
                } else if (member->m_kind == PartKind_Constant) {
                    type = getPartType(static_cast<EType>(member->m_description->m_type), k);
                    getTypeSize(type, alignment, size);
                }
                size = (size + 7) / 8;
                if (size || part->m_kind == PartKind_Indirect || part->m_kind == PartKind_Constant) {
                    alignment = leastCommonMultiple(alignment, part->m_alignment);
                    next = reinterpret_cast<char *>(
                        alignUp((alignment + 7u) >> 3, reinterpret_cast<UInt32>(next) + size));
                    part->m_value = next - data();
                } else {
                    part->m_value = 0;
                }
                if (size) {
                    const void *defaultValue = 0;
                    if (member->m_kind == PartKind_Constant)
                        defaultValue = member->m_description->m_defaultValue;
                    if (defaultValue)
                        memcpy(next - size, defaultValue, size);
                    else
                        memset(next - size, 0, size);
                }
                if (part->m_kind == PartKind_Constant) {
                    if (part->m_decompressionAmount) {
                        UInt8 value[64];
                        value[0] = 0;
                        part->m_decompressions[0]->read(value, 0);
                        if (!convertValue(static_cast<EType>(part->m_type), value, type, next - size))
                            GN_ASSERT(&traceCreateTables, GnWarning, 0x889, s_status, (s_conversionFailed));
                    }
                } else if (part->m_kind == PartKind_Indirect) {
                    CDecompression *decompression = part->m_decompressions[0];
                    UInt32 elementSize = part->m_elementSize;
                    UInt32 offset = 0;
                    for (UInt32 amount = part->m_elementAmount; amount; amount--) {
                        decompression->read(next, offset);
                        offset += elementSize;
                    }
                    next += (part->m_elementAmount * elementSize + 7) >> 3;
                }
            }
        }
    }
    creation.m_objectOffset = next - data();
    checkCreation(creation);
    return true;
}
