#ifndef CORIONCONTAINEROBJECT_H
#define CORIONCONTAINEROBJECT_H

#pragma interface

#include "COrionJobs.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" int memcmp(const void *left, const void *right, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);

class CDecompression;
class COrionBitStream;
struct SOrionComposite;
struct SOrionContainerMember;

enum EOrionPartKind { PartKind_Constant = 1, PartKind_Direct, PartKind_Indirect };
enum EOrionCompositeKind { CompositeKind_Table = 1, CompositeKind_Structure, CompositeKind_Array };
enum EOrionMatchState { MatchState_Parsed = 1, MatchState_Unmatched, MatchState_Matched = 4 };

template <unsigned Size>
struct SOrionName {
    enum { MaximumLength = Size - 1 };

    template <unsigned OtherSize>
    void assign(const SOrionName<OtherSize> &other)
    {
        if (other.m_length <= MaximumLength)
            m_length = other.m_length;
        else
            m_length = MaximumLength;
        if (m_length)
            memcpy(m_text, other.m_text, m_length);
    }

    template <unsigned OtherSize>
    Bool isEqual(const SOrionName<OtherSize> &other) const
    {
        return m_length == other.m_length && memcmp(m_text, other.m_text, m_length) == 0;
    }
    void getText(char *text) const
    {
        memcpy(text, m_text, m_length);
        text[m_length] = 0;
    }

    UInt8 m_length;
    char m_text[Size - 1];
};

struct SOrionContainerPart {
    UInt8 m_kind;
    UInt8 m_type;
    UInt32 m_dataSize;
    UInt8 m_decompressionAmount;
    CDecompression **m_decompressions;
    COrionBitStream *m_stream;
    UInt16 m_alignment;
    UInt32 m_size;
    UInt32 m_value;
    union {
        UInt32 m_offset;
        SOrionContainerMember *m_index;
    };
    UInt32 m_elementAmount;
    UInt32 m_elementSize;
};

struct SOrionMemberDescription {
    SOrionName<64> m_name;
    UInt32 m_offset;
    UInt8 m_type;
    char m_45[7];
    UInt32 m_isArray;
    const void *m_defaultValue;
};

struct SOrionArrayDescription {
    UInt16 m_alignment;
    UInt32 m_size;
    UInt32 m_maximumSize;
    UInt8 *m_usedBits;
    UInt32 m_distance;
};

struct SOrionContainerMember {
    UInt8 m_kind;
    UInt8 m_type;
    SOrionComposite *m_composite;
    UInt8 m_partAmount;
    SOrionContainerPart **m_parts;
    UInt8 m_matchState;
};

struct SOrionTableMember : public SOrionContainerMember {
    SOrionName<64> m_name;
    SOrionArrayDescription *m_array;
    const SOrionMemberDescription *m_description;
};

struct SOrionTableDescription {
    const SOrionMemberDescription *findMember(const SOrionName<64> &name) const
    {
        for (UInt32 i = 0; i < m_memberAmount; i++) {
            const SOrionMemberDescription *member = &m_members[i];
            if (name.isEqual(member->m_name))
                return member;
        }
        return 0;
    }

    SOrionName<64> m_name;
    UInt32 m_offset;
    UInt8 m_kind;
    char m_45[7];
    SOrionTableDescription *m_base;
    UInt32 m_memberAmount;
    SOrionMemberDescription *m_members;
};

struct SOrionContainerTable {
    UInt32 m_objectAmount;
    UInt32 m_totalObjectAmount;
    UInt32 m_index;
    UInt16 m_tableIndex;
};

struct SOrionComposite {
    UInt8 m_kind;
    SOrionName<64> m_name;
    UInt32 m_objectAmount;
    UInt8 m_memberAmount;
    SOrionContainerMember **m_members;
    SOrionTableDescription *m_table;
    UInt8 m_matchState;
    UInt16 m_alignment;
    UInt32 m_size;
    UInt32 m_maximumSize;
    UInt8 *m_usedBits;
    union {
        SOrionComposite *m_base;
        UInt32 m_distance;
    };
};

struct SOrionTableComposite : public SOrionComposite {
    UInt32 m_totalObjectAmount;
    UInt8 m_firstMember;
    UInt16 m_tableIndex;
};

struct SOrionContainerContent {
    Bool create(void *memory) const { return m_create(memory); }

    void findTable(const SOrionName<64> &name, SOrionTableDescription *&table, UInt16 &index) const
    {
        for (UInt16 i = 0; i < m_tableAmount; i++) {
            SOrionTableDescription *candidate = m_tables[i];
            if (name.isEqual(candidate->m_name)) {
                table = candidate;
                index = i;
                return;
            }
        }
        table = 0;
        index = 0;
    }

    SOrionName<64> m_name;
    UInt32 m_size;
    Bool (*m_create)(void *memory);
    UInt16 m_tableAmount;
    SOrionTableDescription **m_tables;
};

struct SOrionContainerContents {
    SOrionContainerContent *find(const SOrionName<64> &name) const
    {
        for (UInt32 i = 0; i < m_amount; i++) {
            SOrionContainerContent *content = m_contents[i];
            if (name.isEqual(content->m_name))
                return content;
        }
        return 0;
    }

    char m_0[16];
    UInt32 m_amount;
    SOrionContainerContent **m_contents;
};

struct SOrionContainerDescription {
    char m_identification[16];
    UInt32 m_size;
    SOrionDatabaseVersion m_version;
    UInt64 m_identifier;
    UInt8 m_compression;
    UInt8 m_data[1];
};

struct SOrionContainerCreationState {
    SOrionContainerCreationState(COrionDatabase &database, CHeapLoadableMemoryPointer &memory)
        : m_database(&database), m_data(0)
    {
        m_container = static_cast<SOrionContainerDescription *>(memory->getMemory());
        memset(&m_name, 0, 132);
    }

    COrionDatabase *m_database;
    const UInt8 *m_data;
    SOrionContainerDescription *m_container;
    SOrionName<64> m_name;
    UInt32 m_descriptionSize;
    UInt32 m_tableSize;
    UInt32 m_stringSize;
    UInt32 m_binarySize;
    UInt32 m_objectSize;
    UInt32 m_size;
    UInt32 m_maximumSize;
    UInt16 m_compositeAmount;
    SOrionComposite **m_composites;
    SOrionContainerContent *m_content;
    UInt32 m_objectAmount;
    char m_120[4];
    UInt32 m_objectIndexOffset;
    UInt32 m_tableOffset;
    UInt32 m_objectOffset;
    UInt32 m_stringOffset;
    UInt32 m_binaryOffset;
};

struct SOrionContainerObjectCreation : public SOrionContainerCreationState {
    SOrionContainerObjectCreation(COrionDatabase &database, CHeapLoadableMemoryPointer &memory);

    CHeapLoadableMemoryPointer m_compositeMemory;
    UInt32 m_memberAmount;
    CHeapLoadableMemoryPointer m_memberMemory;
    UInt32 m_partAmount;
    UInt32 m_arrayAmount;
    CHeapLoadableMemoryPointer m_partMemory;
    UInt32 m_decompressionAmount;
    CHeapLoadableMemoryPointer m_streamMemory;
    CHeapLoadableMemoryPointer m_decompressionMemory;
};

struct SOrionContainerData {
    UInt32 m_0;
    SOrionName<16> m_name;
    UInt64 m_identifier;
    UInt32 m_objectIndexOffset;
    UInt32 m_stringOffset;
    UInt32 m_binaryOffset;
};

class COrionContainerObject : public CHeapObject {
public:
    enum { Type = 40 };

    COrionContainerObject(COrionDatabase &database, COrionIndex *parent, CHeapObjectBasePointer *basePointer);
    virtual ~COrionContainerObject();
    virtual void getDescription(char *description);
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static Bool create(CHeapLoadableMemoryPointer &memory, COrionDatabase &database, COrionIndex *parent,
                       CHeapObjectBasePointer *basePointer, COrionContainerObject *&object) __asm__("FUN_08cea818");
    Bool readString(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce2010");
    Bool readBinary(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce205c");
    Bool createTables(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce20ac");
    Bool createComposite(SOrionComposite *composite, char *&created, char *&next) __asm__("FUN_08ce241c");
    Bool createObjects(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce2890");
    Bool calculateOffsets(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce4408");
    Bool createDescriptions(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce93bc");
    static Bool uncompress(SOrionContainerObjectCreation &creation, COrionDatabase &database,
                           CHeapLoadableMemoryPointer &memory) __asm__("FUN_08ce5d94");
    static Bool parseDescriptions(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce2e98");
    static Bool matchDescriptions(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce2a4c");

    void shrinkTo(UInt32 size, CHeapManagement *management) __asm__("FUN_080b744c");

    char *data() { return reinterpret_cast<char *>(this + 1); }
    SOrionContainerData &header() { return *reinterpret_cast<SOrionContainerData *>(this + 1); }

    COrionDatabase *m_database;
    COrionIndex *m_parent;
};

void checkCreation(SOrionContainerObjectCreation &creation) __asm__("FUN_08ce1de0");
void positionParts(SOrionContainerPart **parts, UInt32 amount, UInt8 *usedBits) __asm__("FUN_08ce42a8");

#endif
