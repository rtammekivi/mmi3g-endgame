/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: memcpy=0x08049910 memcmp=0x0804b44c */
#include "COrionContainerObject.h"
#include "COrionDecompression.h"

enum { Type_FirstComposite = 0xb0, Type_Structure = 0xc0, Type_Array = 0xd0 };
enum { ConstantPartSize = 32, DirectPartSize = 36, IndirectPartSize = 44 };

extern const CGnTraceContext traceParseDescriptions __asm__("d_0982a95c");
extern const char s_unknownContainer[] __asm__("s_0982a030");
extern const char s_softwareKnown[] __asm__("s_0982a044");
extern const char s_status[] __asm__("s_09829bb4");
extern const char s_canNotCreateMemory[] __asm__("s_0982a078");
extern const char s_false[] __asm__("s_0982a094");
extern const char s_unknownCompositeKind[] __asm__("s_0982a09c");
extern const char s_baseIndexInRange[] __asm__("s_0982a0b4");
extern const char s_baseBroken[] __asm__("s_0982a0e0");
extern const char s_baseIsClass[] __asm__("s_0982a0f4");
extern const char s_baseNotClass[] __asm__("s_0982a118");
extern const char s_memoryOverflow[] __asm__("s_0982a128");
extern const char s_memoryInRange[] __asm__("s_0982a138");
extern const char s_unknownMemberKind[] __asm__("s_0982a150");
extern const char s_unknownPartKind[] __asm__("s_0982a164");
extern const char s_indexBroken[] __asm__("s_0982a178");
extern const char s_memberCompositeValid[] __asm__("s_0982a188");
extern const char s_indexInRange[] __asm__("s_0982a1a8");
extern const char s_memberNotIndex[] __asm__("s_0982a1d4");
extern const char s_indexIsDirect[] __asm__("s_0982a1e8");
extern const char s_partMismatch[] __asm__("s_0982a218");
extern const char s_partIndexMatches[] __asm__("s_0982a228");
extern const char s_decompressionOverflow[] __asm__("s_0982a248");
extern const char s_canNotInstantiateDecompression[] __asm__("s_0982a268");

Bool createMemory(UInt32 size, CHeapManagement *management, CHeapLoadableMemoryPointer &memory)
    __asm__("FUN_09253578");
UInt8 getPartAmount(EType type) __asm__("FUN_09254620");

class CByteReader {
public:
    CByteReader(const UInt8 *data) : m_data(data) {}
    ~CByteReader() {}
    UInt8 readUInt8() { return *m_data++; }
    UInt16 readUInt16()
    {
        UInt16 value = m_data[0] | m_data[1] << 8;
        m_data += 2;
        return value;
    }
    UInt32 readUInt32()
    {
        UInt32 value = m_data[0] | m_data[1] << 8 | m_data[2] << 16 | m_data[3] << 24;
        m_data += 4;
        return value;
    }
    Bool readBool() { return readUInt8() != 0; }
    void readName(SOrionName<64> &name)
    {
        UInt8 length = readUInt8();
        if (length <= SOrionName<64>::MaximumLength)
            name.m_length = length;
        else
            name.m_length = SOrionName<64>::MaximumLength;
        if (name.m_length)
            memcpy(name.m_text, m_data, name.m_length);
        m_data += length;
    }

    const UInt8 *m_data;
};

static inline Bool isCompositeType(UInt8 type)
{
    return type == Type_Structure || type == Type_Array;
}

static inline Bool isValueType(UInt8 type)
{
    return type != Type_Structure && type != Type_Array;
}

static inline Bool allocate(COrionDatabase &database, UInt32 size, CHeapLoadableMemoryPointer &memory)
{
    return createMemory(size, database.m_management, memory);
}

class CCompressedType {
public:
    CCompressedType(UInt8 type) : m_type(type) {}
    ~CCompressedType() {}

    UInt8 m_type;
};

Bool COrionContainerObject::parseDescriptions(SOrionContainerObjectCreation &creation)
{
    CGnTraceScope trace(&traceParseDescriptions);
    CByteReader reader(creation.m_data);
    reader.readName(creation.m_name);
    creation.m_content = creation.m_database->m_contents->find(creation.m_name);
    if (!creation.m_content) {
        GN_ASSERT(&traceParseDescriptions, GnError, 0x35d, s_softwareKnown, (s_unknownContainer));
        return false;
    }
    creation.m_descriptionSize = reader.readUInt32();
    creation.m_tableSize = reader.readUInt32();
    creation.m_stringSize = reader.readUInt32();
    creation.m_binarySize = reader.readUInt32();
    if ((creation.m_container->m_version.m_major == 3 && creation.m_container->m_version.m_minor > 4) ||
        creation.m_container->m_version.m_major == 4)
        creation.m_objectSize = reader.readUInt32();
    else
        creation.m_objectSize = 0;
    creation.m_compositeAmount = reader.readUInt16();
    Bool isValid = allocate(*creation.m_database,
                            creation.m_compositeAmount * (sizeof(SOrionTableComposite) + sizeof(SOrionComposite *)),
                            creation.m_compositeMemory);
    if (!isValid) {
        GN_ASSERT(&traceParseDescriptions, GnError, 0x379, s_status, (s_canNotCreateMemory));
        return false;
    }
    {
        char *next = static_cast<char *>(creation.m_compositeMemory->getMemory());
        char *end = next + creation.m_compositeMemory->getSize();
        creation.m_composites = reinterpret_cast<SOrionComposite **>(next);
        next += creation.m_compositeAmount * sizeof(SOrionComposite *);
        for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
            SOrionComposite *composite = reinterpret_cast<SOrionComposite *>(next);
            creation.m_composites[i] = composite;
            switch (reader.readUInt8()) {
            case CompositeKind_Table:
                composite->m_kind = CompositeKind_Table;
                next += sizeof(SOrionTableComposite);
                break;
            case CompositeKind_Structure:
                composite->m_kind = CompositeKind_Structure;
                next += sizeof(SOrionComposite);
                break;
            case CompositeKind_Array:
                composite->m_kind = CompositeKind_Array;
                next += sizeof(SOrionComposite);
                break;
            default:
                GN_ASSERT(&traceParseDescriptions, GnError, 0x3af, s_false, (s_unknownCompositeKind));
                return false;
            }
            composite->m_matchState = MatchState_Parsed;
            reader.readName(composite->m_name);
            if (composite->m_kind == CompositeKind_Table) {
                UInt16 baseIndex = reader.readUInt16();
                Bool isRoot = baseIndex >= creation.m_compositeAmount;
                if (!isRoot) {
                    if (baseIndex >= i) {
                        GN_ASSERT(&traceParseDescriptions, GnError, 0x3c7, s_baseIndexInRange, (s_baseBroken));
                        return false;
                    }
                    SOrionComposite *base = creation.m_composites[baseIndex];
                    if (base->m_kind != CompositeKind_Table) {
                        GN_ASSERT(&traceParseDescriptions, GnError, 0x3d7, s_baseIsClass, (s_baseNotClass));
                        return false;
                    }
                    composite->m_base = base;
                    static_cast<SOrionTableComposite *>(composite)->m_firstMember =
                        static_cast<SOrionTableComposite *>(base)->m_firstMember + base->m_memberAmount;
                } else {
                    composite->m_base = 0;
                    static_cast<SOrionTableComposite *>(composite)->m_firstMember = 0;
                }
            }
            composite->m_objectAmount = reader.readUInt32();
            composite->m_memberAmount = reader.readUInt8();
            creation.m_memberAmount += composite->m_memberAmount;
        }
        if (next > end)
            GN_ASSERT(&traceParseDescriptions, GnFatal, 0x3ef, s_memoryInRange, (s_memoryOverflow));
        checkCreation(creation);
    }
    isValid = allocate(*creation.m_database,
                       creation.m_memberAmount * (sizeof(SOrionTableMember) + sizeof(SOrionContainerMember *)),
                       creation.m_memberMemory);
    if (!isValid) {
        GN_ASSERT(&traceParseDescriptions, GnError, 0x3fa, s_status, (s_canNotCreateMemory));
        return false;
    }
    {
        char *next = static_cast<char *>(creation.m_memberMemory->getMemory());
        char *end = next + creation.m_memberMemory->getSize();
        for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
            SOrionComposite *composite = creation.m_composites[i];
            composite->m_members = reinterpret_cast<SOrionContainerMember **>(next);
            next += composite->m_memberAmount * sizeof(SOrionContainerMember *);
            for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
                SOrionContainerMember *member = reinterpret_cast<SOrionContainerMember *>(next);
                composite->m_members[j] = member;
                switch (reader.readUInt8()) {
                case PartKind_Constant:
                    member->m_kind = PartKind_Constant;
                    next += sizeof(SOrionTableMember);
                    break;
                case PartKind_Direct:
                    member->m_kind = PartKind_Direct;
                    next += sizeof(SOrionContainerMember);
                    break;
                default:
                    GN_ASSERT(&traceParseDescriptions, GnError, 0x433, s_false, (s_unknownMemberKind));
                    return false;
                }
                member->m_matchState = MatchState_Parsed;
                if (member->m_kind == PartKind_Constant)
                    reader.readName(static_cast<SOrionTableMember *>(member)->m_name);
                member->m_type = reader.readUInt8();
                if (member->m_type >= Type_FirstComposite)
                    member->m_composite = creation.m_composites[reader.readUInt16()];
                else
                    member->m_composite = 0;
                if (isValueType(member->m_type))
                    member->m_partAmount = getPartAmount(static_cast<EType>(member->m_type));
                else
                    member->m_partAmount = 1;
                if (member->m_kind == PartKind_Constant) {
                    static_cast<SOrionTableMember *>(member)->m_array =
                        reinterpret_cast<SOrionArrayDescription *>(reader.readBool());
                    if (static_cast<SOrionTableMember *>(member)->m_array) {
                        member->m_partAmount += 2;
                        creation.m_arrayAmount++;
                    }
                }
                creation.m_partAmount += member->m_partAmount;
            }
        }
        if (next > end)
            GN_ASSERT(&traceParseDescriptions, GnFatal, 0x473, s_memoryInRange, (s_memoryOverflow));
        checkCreation(creation);
    }
    isValid = allocate(*creation.m_database,
                       creation.m_partAmount * (sizeof(SOrionContainerPart) + sizeof(SOrionContainerPart *)) +
                           creation.m_arrayAmount * sizeof(SOrionArrayDescription),
                       creation.m_partMemory);
    if (!isValid) {
        GN_ASSERT(&traceParseDescriptions, GnError, 0x47e, s_status, (s_canNotCreateMemory));
        return false;
    }
    {
        char *next = static_cast<char *>(creation.m_partMemory->getMemory());
        char *end = next + creation.m_partMemory->getSize();
        for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
            SOrionComposite *composite = creation.m_composites[i];
            for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
                SOrionContainerMember *member = composite->m_members[j];
                UInt8 partAmount = 0;
                Bool isComposite = isCompositeType(member->m_type);
                if (!isComposite)
                    partAmount = getPartAmount(static_cast<EType>(member->m_type));
                Bool isArray = false;
                if (member->m_kind == PartKind_Constant) {
                    isArray = static_cast<SOrionTableMember *>(member)->m_array != 0;
                    if (isArray) {
                        static_cast<SOrionTableMember *>(member)->m_array =
                            reinterpret_cast<SOrionArrayDescription *>(next);
                        next += sizeof(SOrionArrayDescription);
                        partAmount++;
                    }
                }
                member->m_parts = reinterpret_cast<SOrionContainerPart **>(next);
                next += member->m_partAmount * sizeof(SOrionContainerPart *);
                UInt8 partIndex = 0;
                if (isArray) {
                    SOrionContainerPart *part = reinterpret_cast<SOrionContainerPart *>(next);
                    member->m_parts[partIndex] = part;
                    next += DirectPartSize;
                    part->m_kind = PartKind_Direct;
                    part->m_type = Type_UInt32;
                    part->m_dataSize = 0;
                    part->m_decompressionAmount = 0;
                    partIndex++;
                }
                for (; partAmount; partAmount--) {
                    SOrionContainerPart *part = reinterpret_cast<SOrionContainerPart *>(next);
                    member->m_parts[partIndex] = part;
                    switch (reader.readUInt8()) {
                    case PartKind_Constant:
                        part->m_kind = PartKind_Constant;
                        next += ConstantPartSize;
                        break;
                    case PartKind_Direct:
                        part->m_kind = PartKind_Direct;
                        next += DirectPartSize;
                        break;
                    case PartKind_Indirect:
                        part->m_kind = PartKind_Indirect;
                        next += IndirectPartSize;
                        break;
                    default:
                        GN_ASSERT(&traceParseDescriptions, GnError, 0x508, s_false, (s_unknownPartKind));
                        return false;
                    }
                    part->m_type = reader.readUInt8();
                    if (part->m_kind == PartKind_Indirect) {
                        UInt8 memberIndex = reader.readUInt8();
                        if (composite->m_kind == CompositeKind_Table) {
                            SOrionTableComposite *memberComposite = static_cast<SOrionTableComposite *>(composite);
                            while (memberIndex < memberComposite->m_firstMember) {
                                memberComposite = static_cast<SOrionTableComposite *>(memberComposite->m_base);
                                if (!memberComposite) {
                                    GN_ASSERT(&traceParseDescriptions, GnError, 0x520, s_memberCompositeValid,
                                              (s_indexBroken));
                                    return false;
                                }
                            }
                            memberIndex -= memberComposite->m_firstMember;
                            part->m_index = memberComposite->m_members[memberIndex];
                        } else if (composite->m_kind == CompositeKind_Structure ||
                                   composite->m_kind == CompositeKind_Array) {
                            if (memberIndex >= composite->m_memberAmount) {
                                GN_ASSERT(&traceParseDescriptions, GnError, 0x52e, s_indexInRange, (s_indexBroken));
                                return false;
                            }
                            part->m_index = composite->m_members[memberIndex];
                        }
                        if (part->m_index->m_kind != PartKind_Direct) {
                            GN_ASSERT(&traceParseDescriptions, GnError, 0x538, s_indexIsDirect, (s_memberNotIndex));
                            return false;
                        }
                        part->m_elementAmount = reader.readUInt32();
                    }
                    part->m_dataSize = reader.readUInt32();
                    part->m_decompressionAmount = reader.readUInt8();
                    creation.m_decompressionAmount += part->m_decompressionAmount;
                    partIndex++;
                }
                if (isComposite) {
                    SOrionContainerPart *part = reinterpret_cast<SOrionContainerPart *>(next);
                    member->m_parts[partIndex] = part;
                    next += DirectPartSize;
                    part->m_kind = PartKind_Direct;
                    part->m_type = member->m_type;
                    part->m_dataSize = 0;
                    part->m_decompressionAmount = 0;
                    partIndex++;
                }
                if (partIndex != member->m_partAmount)
                    GN_ASSERT(&traceParseDescriptions, GnFatal, 0x560, s_partIndexMatches, (s_partMismatch));
            }
        }
        if (next > end)
            GN_ASSERT(&traceParseDescriptions, GnFatal, 0x564, s_memoryInRange, (s_memoryOverflow));
        checkCreation(creation);
    }
    UInt32 decompressionSize = 0;
    isValid = allocate(*creation.m_database,
                       creation.m_decompressionAmount * IndirectPartSize +
                           creation.m_partAmount * sizeof(COrionBitStream),
                       creation.m_streamMemory);
    if (!isValid) {
        GN_ASSERT(&traceParseDescriptions, GnError, 0x571, s_status, (s_canNotCreateMemory));
        return false;
    }
    {
        void *next = creation.m_streamMemory->getMemory();
        char *end = static_cast<char *>(next) + creation.m_streamMemory->getSize();
        const UInt8 *data = creation.m_data + creation.m_descriptionSize;
        for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
            SOrionComposite *composite = creation.m_composites[i];
            for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
                SOrionContainerMember *member = composite->m_members[j];
                for (UInt8 k = 0; k < member->m_partAmount; k++) {
                    SOrionContainerPart *part = member->m_parts[k];
                    if (part->m_decompressionAmount) {
                        part->m_stream = new (next) COrionBitStream(data);
                        next = static_cast<char *>(next) + sizeof(COrionBitStream);
                        if (next > end)
                            GN_ASSERT(&traceParseDescriptions, GnError, 0x5a3, s_memoryInRange,
                                      (s_decompressionOverflow));
                        data += part->m_dataSize;
                        part->m_decompressions = static_cast<CDecompression **>(next);
                        next = static_cast<char *>(next) + part->m_decompressionAmount * sizeof(CDecompression *);
                        CCompressedType type(part->m_type);
                        for (UInt8 l = 0; l < part->m_decompressionAmount; l++) {
                            UInt32 size;
                            isValid = CDecompression::create(static_cast<ECompression>(reader.readUInt8()),
                                                             &type.m_type, part->m_stream, next,
                                                             part->m_decompressions[l], size);
                            if (next > end)
                                GN_ASSERT(&traceParseDescriptions, GnError, 0x5b2, s_memoryInRange,
                                          (s_decompressionOverflow));
                            if (!isValid) {
                                GN_ASSERT(&traceParseDescriptions, GnError, 0x5b6, s_status,
                                          (s_canNotInstantiateDecompression));
                                return false;
                            }
                            decompressionSize += size;
                        }
                    } else {
                        part->m_stream = 0;
                        part->m_decompressions = 0;
                    }
                }
            }
        }
        if (next > end)
            GN_ASSERT(&traceParseDescriptions, GnFatal, 0x5c7, s_memoryInRange, (s_memoryOverflow));
        checkCreation(creation);
    }
    isValid = allocate(*creation.m_database, decompressionSize, creation.m_decompressionMemory);
    if (!isValid) {
        GN_ASSERT(&traceParseDescriptions, GnError, 0x5d2, s_status, (s_canNotCreateMemory));
        return false;
    }
    {
        void *next = creation.m_decompressionMemory->getMemory();
        char *end = static_cast<char *>(next) + creation.m_decompressionMemory->getSize();
        for (UInt16 i = 0; i < creation.m_compositeAmount; i++) {
            SOrionComposite *composite = creation.m_composites[i];
            for (UInt8 j = 0; j < composite->m_memberAmount; j++) {
                SOrionContainerMember *member = composite->m_members[j];
                for (UInt8 k = 0; k < member->m_partAmount; k++) {
                    SOrionContainerPart *part = member->m_parts[k];
                    if (part->m_decompressionAmount) {
                        for (UInt8 l = 0; l < part->m_decompressionAmount; l++)
                            part->m_decompressions[l]->init(next);
                        CDecompression **decompression = part->m_decompressions;
                        for (UInt8 l = 1; l < part->m_decompressionAmount; l++) {
                            CDecompression **next = decompression + 1;
                            (*decompression)->setNext(*next);
                            decompression = next;
                        }
                    }
                }
            }
        }
        if (next > end)
            GN_ASSERT(&traceParseDescriptions, GnFatal, 0x616, s_memoryInRange, (s_memoryOverflow));
        checkCreation(creation);
    }
    return true;
}
