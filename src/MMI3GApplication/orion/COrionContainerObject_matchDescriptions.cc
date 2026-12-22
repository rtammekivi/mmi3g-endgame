/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: memcpy=0x08049910 memcmp=0x0804b44c __udivsi3_i4=0x0804a33c */
#include "COrionContainerObject.h"
#include "COrionDecompression.h"

enum { NameSize = 76, ReservedObjectSize = 0x18000, MinimumSize = 0x4000 };
enum { TypeGroup_Mask = 0xf0, TypeGroup_Unsigned = 0x20 };

extern const CGnTraceContext traceMatchDescriptions __asm__("d_0982a950");

void getTypeSize(EType type, UInt16 &alignment, UInt16 &size) __asm__("FUN_09254564");
Bool isConvertible(EType source, EType target) __asm__("FUN_09254522");

Bool COrionContainerObject::matchDescriptions(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceMatchDescriptions);
    if (creation.m_container->m_version.m_major == 4 && creation.m_container->m_version.m_minor <= 3)
        creation.m_objectAmount = 0;
    else
        creation.m_objectAmount = 1;
    for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
        SOrionComposite *composite = creation.m_composites[i];
        UInt16 tableIndex;
        creation.m_content->findTable(composite->m_name, composite->m_table, tableIndex);
        if (composite->m_matchState == MatchState_Parsed) {
            composite->m_matchState = MatchState_Unmatched;
            const SOrionTableDescription *table = composite->m_table;
            if (table) {
                UInt32 kind = composite->m_kind;
                if (kind == table->m_kind) {
                    if (kind != CompositeKind_Table || !composite->m_base ||
                        table->m_base == composite->m_base->m_table)
                        composite->m_matchState = MatchState_Matched;
                }
            }
            if (composite->m_matchState == MatchState_Unmatched) {
                char name[NameSize];
                memcpy(name, composite->m_name.m_text, composite->m_name.m_length);
                name[composite->m_name.m_length] = 0;
                GN_DISABLED_TRACE(&traceMatchDescriptions);
            }
        }
        if (composite->m_matchState == MatchState_Matched && composite->m_kind == CompositeKind_Table) {
            creation.m_objectAmount += composite->m_objectAmount;
            static_cast<SOrionTableComposite *>(composite)->m_totalObjectAmount = composite->m_objectAmount;
            for (SOrionComposite *base = composite->m_base; base; base = base->m_base)
                static_cast<SOrionTableComposite *>(base)->m_totalObjectAmount += composite->m_objectAmount;
            static_cast<SOrionTableComposite *>(composite)->m_tableIndex = tableIndex;
        }
        for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
            SOrionContainerMember *member = composite->m_members[j];
            if (member->m_kind == PartKind_Constant) {
                SOrionTableMember *tableMember = static_cast<SOrionTableMember *>(member);
                if (composite->m_table)
                    tableMember->m_description = composite->m_table->findMember(tableMember->m_name);
                else
                    tableMember->m_description = 0;
                if (tableMember->m_matchState == MatchState_Parsed) {
                    tableMember->m_matchState = MatchState_Unmatched;
                    const SOrionMemberDescription *description = tableMember->m_description;
                    if (description) {
                        int isMatching = 0;
                        if (tableMember->m_array) {
                            if (description->m_isArray == 1)
                                isMatching = 1;
                        } else if (!description->m_isArray) {
                            isMatching = 1;
                        }
                        if (isMatching &&
                            isConvertible(static_cast<EType>(tableMember->m_type),
                                          static_cast<EType>(tableMember->m_description->m_type)))
                            tableMember->m_matchState = MatchState_Matched;
                    }
                    if (tableMember->m_matchState == MatchState_Unmatched) {
                        char memberName[NameSize];
                        memcpy(memberName, tableMember->m_name.m_text, tableMember->m_name.m_length);
                        memberName[tableMember->m_name.m_length] = 0;
                        char compositeName[NameSize];
                        memcpy(compositeName, composite->m_name.m_text, composite->m_name.m_length);
                        compositeName[composite->m_name.m_length] = 0;
                        GN_DISABLED_TRACE(&traceMatchDescriptions);
                    }
                }
            }
            if (member->m_kind == PartKind_Direct && (member->m_type & TypeGroup_Mask) != TypeGroup_Unsigned)
                member->m_matchState = MatchState_Unmatched;
            for (UInt8 k = 0; k < member->m_partAmount; k++) {
                UInt16 size;
                SOrionContainerPart *part = member->m_parts[k];
                getTypeSize(static_cast<EType>(part->m_type), part->m_alignment, size);
                part->m_size = size;
                if (part->m_kind == PartKind_Indirect) {
                    part->m_elementSize = alignUp(part->m_alignment, part->m_size);
                    if (part->m_index->m_matchState == MatchState_Unmatched)
                        member->m_matchState = MatchState_Unmatched;
                    else
                        part->m_index->m_matchState = MatchState_Matched;
                }
            }
        }
    }
    if (creation.m_objectSize)
        creation.m_maximumSize = creation.m_content->m_size + creation.m_objectAmount * sizeof(UInt32) +
                                 creation.m_objectSize + creation.m_stringSize + creation.m_binarySize;
    else
        creation.m_maximumSize = (creation.m_objectAmount * 2 + creation.m_tableSize) * 2 +
                                 creation.m_content->m_size + creation.m_stringSize + creation.m_binarySize +
                                 ReservedObjectSize;
    UInt32 maximumSize = creation.m_maximumSize;
    if (maximumSize <= MinimumSize)
        maximumSize = MinimumSize;
    creation.m_maximumSize = maximumSize;
    creation.m_objectIndexOffset = creation.m_content->m_size;
    creation.m_tableOffset = creation.m_objectIndexOffset + creation.m_objectAmount * sizeof(UInt32);
    checkCreation(creation);
    return true;
}
