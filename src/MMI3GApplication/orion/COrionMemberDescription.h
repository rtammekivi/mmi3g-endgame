#ifndef CORIONMEMBERDESCRIPTION_H
#define CORIONMEMBERDESCRIPTION_H

#pragma interface

#include "COrionDecompression.h"

typedef int Bool;

enum EPartKind { Kind_Constant = 1, Kind_Direct, Kind_Indirect };

struct SOrionPart;

struct SOrionPartList {
    char m_0[12];
    SOrionPart **m_parts;
};

struct SOrionPart {
    unsigned char m_kind;
    unsigned char m_type;
    char m_2[26];
    unsigned m_value;
    union {
        unsigned m_offset;
        SOrionPartList *m_index;
    };
};

struct SOrionLayout {
    char m_0[16];
    unsigned m_width;
};

struct SOrionMemberComposite {
    char m_0[12];
    SOrionPart **m_parts;
    char m_10[48];
    struct {
        char m_0[20];
        SOrionLayout *m_layout;
    } m_element;
};

int getConversion(EType target, EType source, EType index) __asm__("FUN_092546cc");

template <EType Type>
class CMemberDescription {
public:
    void initConstant(unsigned value);
    void init(EType type, int conversion, unsigned offset, unsigned value);

    unsigned m_state[3];
};

template <EType Type>
class CElementDescription {
public:
    void initConstant(unsigned value);
    void init(EType type, int conversion, unsigned value);
};

class CArrayMember {
public:
    void setOffset(unsigned offset) __asm__("FUN_092546b2");
    void setWidth(unsigned width) __asm__("FUN_092546c2");

    unsigned m_offset;
    CMemberDescription<Type_UInt32> m_amount;
    unsigned m_width;
    unsigned m_conversion;
    unsigned m_value;
};

template <EType Type>
class CArrayMemberDescription : public CElementDescription<Type>, public CArrayMember {};

template <class TDescription>
struct SMemberTrace {
    static const CGnTraceContext s_index;
    static const CGnTraceContext s_kind;
};

template <EType Type>
struct SArrayTrace {
    static const CGnTraceContext s_offset;
};

extern const char s_false[] __asm__("s_0982a094");
extern const char s_indexDirect[] __asm__("s_0982a408");
extern const char s_indexNotDirect[] __asm__("s_0982a428");
extern const char s_unknownPartKind[] __asm__("s_0982a164");
extern const char s_offsetNotDirect[] __asm__("s_0982a46c");

template <EType Type>
inline Bool initializeMemberDescription(CMemberDescription<Type> &member, const SOrionPart *part)
{
    typedef SMemberTrace<CMemberDescription<Type> > Trace;
    switch (part->m_kind) {
    case Kind_Constant:
        member.initConstant(part->m_value);
        break;
    case Kind_Direct: {
        int conversion = getConversion(Type, static_cast<EType>(part->m_type), static_cast<EType>(0));
        member.init(static_cast<EType>(part->m_type), conversion, part->m_offset, part->m_value);
        break;
    }
    case Kind_Indirect: {
        const SOrionPart *index = part->m_index->m_parts[0];
        if (index->m_kind != Kind_Direct) {
            GN_LIGHT_ASSERT(false, &Trace::s_index, GnError, 0x8c9, s_indexDirect, (s_indexNotDirect));
            return false;
        }
        int conversion = getConversion(Type, static_cast<EType>(part->m_type),
                                       static_cast<EType>(index->m_type));
        member.init(static_cast<EType>(part->m_type), conversion, index->m_offset, part->m_value);
        break;
    }
    default:
        GN_LIGHT_ASSERT(false, &Trace::s_kind, GnError, 0x8d7, s_false, (s_unknownPartKind));
        return false;
    }
    return true;
}

template <EType Type>
inline Bool initializeMemberDescription(CElementDescription<Type> &member, const SOrionPart *part)
{
    typedef SMemberTrace<CElementDescription<Type> > Trace;
    switch (part->m_kind) {
    case Kind_Constant:
        member.initConstant(part->m_value);
        break;
    case Kind_Direct: {
        int conversion = getConversion(Type, static_cast<EType>(part->m_type), static_cast<EType>(0));
        member.init(static_cast<EType>(part->m_type), conversion, part->m_value);
        break;
    }
    case Kind_Indirect: {
        const SOrionPart *index = part->m_index->m_parts[0];
        if (index->m_kind != Kind_Direct) {
            GN_LIGHT_ASSERT(false, &Trace::s_index, GnError, 0x8fd, s_indexDirect, (s_indexNotDirect));
            return false;
        }
        int conversion = getConversion(Type, static_cast<EType>(part->m_type),
                                       static_cast<EType>(index->m_type));
        member.init(static_cast<EType>(part->m_type), conversion, part->m_value);
        break;
    }
    default:
        GN_LIGHT_ASSERT(false, &Trace::s_kind, GnError, 0x90b, s_false, (s_unknownPartKind));
        return false;
    }
    return true;
}

template <class TDescription>
Bool initializeMemberDescription(const SOrionMemberComposite *composite, TDescription &member, unsigned index)
{
    return initializeMemberDescription(member, composite->m_parts[index]);
}

template <EType Type>
Bool initializeArrayMemberDescription(const SOrionMemberComposite *composite, CArrayMemberDescription<Type> &member)
{
    member.setWidth(composite->m_element.m_layout->m_width);
    const SOrionPart *offset = composite->m_parts[0];
    if (offset->m_kind != Kind_Direct) {
        GN_LIGHT_ASSERT(false, &SArrayTrace<Type>::s_offset, GnError, 0x928, s_false, (s_offsetNotDirect));
        return false;
    }
    member.setOffset(offset->m_offset);
    if (!initializeMemberDescription(member.m_amount, composite->m_parts[1]))
        return false;
    if (!initializeMemberDescription(static_cast<CElementDescription<Type> &>(member), composite->m_parts[2]))
        return false;
    return true;
}

#endif
