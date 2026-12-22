/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: __udivsi3_i4=0x0804a33c */
#include "COrionContainerObject.h"
#include "COrionDecompression.h"

enum { MaximumClassHierarchyDepth = 16 };
enum { Type_Structure = 0xc0, Type_Array = 0xd0 };

struct SOrionAmountGetter {
    typedef UInt32 (*Function)(const void *object, UInt32 offset, const void *base);

    UInt32 get(const void *object, const char *base) const;

    UInt32 m_function;
    UInt32 m_offset;
    UInt32 m_value;
};

struct SOrionArrayMember {
    UInt32 m_offset;
    SOrionAmountGetter m_amount;
};

extern const SOrionAmountGetter::Function amountGetters[] __asm__("d_09a5a2cc");
extern const CGnTraceContext traceCreateComposite __asm__("d_0982a938");
extern const char s_hierarchyToDeep[] __asm__("s_09829dec");
extern const char s_hierarchyDepth[] __asm__("s_09829e04");
extern const char s_partDirect[] __asm__("s_09829e3c");
extern const char s_offsetNotDirect[] __asm__("s_09829e58");
extern const char s_noDecompression[] __asm__("s_09829e70");
extern const char s_decompressionAmount[] __asm__("s_09829e84");

inline UInt32 SOrionAmountGetter::get(const void *object, const char *base) const
{
    UInt32 value = m_value;
    return amountGetters[m_function](object, m_offset, base + value);
}

static inline int isDone(UInt32 i, UInt32 amount)
{
    return i >= amount;
}

static inline char *alignPointer(char *pointer, UInt32 alignment)
{
    return reinterpret_cast<char *>(alignUp((alignment + 7) >> 3, reinterpret_cast<UInt32>(pointer)));
}

Bool COrionContainerObject::createComposite(SOrionComposite *const composite, char *&created, char *&next)
{
    CGnTraceScope trace(&traceCreateComposite);
    SOrionComposite *hierarchy[MaximumClassHierarchyDepth];
    hierarchy[0] = composite;
    UInt32 index = 0;
    if (composite->m_kind == CompositeKind_Table) {
        SOrionComposite *base = composite;
        while (true) {
            base = base->m_base;
            if (!base)
                break;
            index++;
            if (index >= MaximumClassHierarchyDepth) {
                GN_ASSERT(&traceCreateComposite, GnError, 0xba0, s_hierarchyDepth, (s_hierarchyToDeep));
                return false;
            }
            hierarchy[index] = base;
        }
    }
    if (!created) {
        created = alignPointer(next, composite->m_alignment);
        next = created + ((composite->m_size + 7) >> 3);
    }
    while (true) {
        SOrionComposite *current = hierarchy[index];
        for (UInt8 i = 0; !isDone(i, current->m_memberAmount); i++) {
            SOrionContainerMember *member = current->m_members[i];
            if (member->m_matchState != MatchState_Matched)
                continue;
            SOrionArrayDescription *array = static_cast<SOrionTableMember *>(member)->m_array;
            if (!array) {
                for (UInt8 j = 0; j < member->m_partAmount; j++) {
                    SOrionContainerPart *part = member->m_parts[j];
                    if (part->m_kind == PartKind_Direct) {
                        if (part->m_decompressionAmount) {
                            part->m_decompressions[0]->read(created, part->m_offset);
                        } else {
                            int isComposite = (member->m_type == Type_Structure) | (member->m_type == Type_Array);
                            if (isComposite) {
                                char *element = created + (part->m_offset >> 3);
                                if (!createComposite(member->m_composite, element, next))
                                    return false;
                            }
                        }
                    }
                }
            } else {
                char *elements = alignPointer(next, array->m_alignment);
                SOrionContainerPart *part = member->m_parts[0];
                if (part->m_kind == PartKind_Direct) {
                    UInt32 offset = elements - created;
                    *reinterpret_cast<UInt32 *>(created + (part->m_offset >> 3)) = offset;
                } else {
                    GN_ASSERT(&traceCreateComposite, GnWarning, 0xc07, s_partDirect, (s_offsetNotDirect));
                }
                part = member->m_parts[1];
                if (part->m_kind == PartKind_Direct) {
                    if (part->m_decompressionAmount) {
                        part->m_decompressions[0]->read(created, part->m_offset);
                    } else {
                        GN_ASSERT(&traceCreateComposite, GnError, 0xc18, s_decompressionAmount, (s_noDecompression));
                        return false;
                    }
                }
                const SOrionArrayMember *arrayMember = reinterpret_cast<const SOrionArrayMember *>(
                    data() + current->m_table->m_offset + static_cast<SOrionTableMember *>(member)->m_description->m_offset);
                UInt32 amount = arrayMember->m_amount.get(created, data());
                if (amount) {
                    part = member->m_parts[2];
                    next = elements + (((amount - 1) * array->m_distance + array->m_size + 7) >> 3);
                    if (member->m_partAmount > 3 || part->m_kind != PartKind_Direct ||
                        !part->m_decompressionAmount) {
                        UInt32 offset = 0;
                        for (UInt32 k = 0; k < amount; k++) {
                            for (UInt8 j = 2; j < member->m_partAmount; j++) {
                                part = member->m_parts[j];
                                if (part->m_kind == PartKind_Direct) {
                                    if (part->m_decompressionAmount) {
                                        part->m_decompressions[0]->read(elements, offset + part->m_offset);
                                    } else {
                                        int isComposite =
                                            (member->m_type == Type_Structure) | (member->m_type == Type_Array);
                                        if (isComposite) {
                                            char *element = elements + ((part->m_offset + offset + 7) >> 3);
                                            if (!createComposite(member->m_composite, element, next))
                                                return false;
                                        }
                                    }
                                }
                            }
                            offset += array->m_distance;
                        }
                    } else {
                        part->m_decompressions[0]->read(elements, part->m_offset, amount, array->m_distance);
                    }
                }
            }
        }
        if (index == 0)
            break;
        index--;
    }
    return true;
}
