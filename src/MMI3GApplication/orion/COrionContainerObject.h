#ifndef CORIONCONTAINEROBJECT_H
#define CORIONCONTAINEROBJECT_H

#pragma interface

#include "COrionJobs.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);

class CDecompression;
struct SOrionComposite;

enum EOrionPartKind { PartKind_Constant = 1, PartKind_Direct, PartKind_Indirect };
enum EOrionCompositeKind { CompositeKind_Table = 1, CompositeKind_Structure, CompositeKind_Array };
enum EOrionMatchState { MatchState_Matched = 4 };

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

    UInt8 m_length;
    char m_text[Size - 1];
};

struct SOrionContainerPart {
    UInt8 m_kind;
    UInt8 m_type;
    char m_2[6];
    UInt8 m_decompressionAmount;
    CDecompression **m_decompressions;
    char m_10[4];
    UInt16 m_alignment;
    UInt32 m_size;
    UInt32 m_value;
    UInt32 m_offset;
    UInt32 m_elementAmount;
    UInt32 m_elementSize;
};

struct SOrionMemberDescription {
    char m_0[64];
    UInt32 m_offset;
    UInt8 m_type;
    char m_45[11];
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
    char m_11[67];
    SOrionArrayDescription *m_array;
    SOrionMemberDescription *m_description;
};

struct SOrionTableDescription {
    char m_0[64];
    UInt32 m_offset;
};

struct SOrionContainerTable {
    char m_0[8];
    UInt32 m_index;
};

struct SOrionComposite {
    UInt8 m_kind;
    char m_1[67];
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

struct SOrionContainerContent {
    Bool create(void *memory) const { return m_create(memory); }

    char m_0[68];
    Bool (*m_create)(void *memory);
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
    char m_92[4];
    UInt32 m_size;
    UInt32 m_maximumSize;
    UInt16 m_compositeAmount;
    SOrionComposite **m_composites;
    SOrionContainerContent *m_content;
    char m_116[8];
    UInt32 m_objectIndexOffset;
    UInt32 m_tableOffset;
    UInt32 m_objectOffset;
    UInt32 m_stringOffset;
    UInt32 m_binaryOffset;
};

struct SOrionContainerObjectCreation : public SOrionContainerCreationState {
    SOrionContainerObjectCreation(COrionDatabase &database, CHeapLoadableMemoryPointer &memory);

    CHeapLoadableMemoryPointer m_uncompressed;
    int m_148;
    CHeapLoadableMemoryPointer m_descriptions;
    int m_156;
    int m_160;
    CHeapLoadableMemoryPointer m_parts;
    int m_168;
    CHeapLoadableMemoryPointer m_172;
    CHeapLoadableMemoryPointer m_176;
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
