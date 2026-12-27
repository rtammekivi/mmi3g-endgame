#ifndef CORIONDECOMPRESSION_H
#define CORIONDECOMPRESSION_H

#pragma interface

#include "CGnTrace.h"
#include "COrionBitStream.h"

enum EType {
    Type_Bool = 16,
    Type_UInt1 = 32,
    Type_UInt2,
    Type_UInt4,
    Type_UInt8,
    Type_UInt16,
    Type_UInt32,
    Type_UInt64,
    Type_UInt128,
    Type_UInt256,
    Type_Int1 = 48,
    Type_Int2,
    Type_Int4,
    Type_Int8,
    Type_Int16,
    Type_Int32,
    Type_Int64,
    Type_Int128,
    Type_Int256,
    Type_Float16 = 68,
    Type_Float32,
    Type_Float64,
    Type_Float128,
    Type_Float256,
    Type_Float80 = 79,
    Type_Reference
};

template <EType Type>
struct STypeTrait;

#define ORION_TYPE(type, valueType, readType, width) \
    template <> \
    struct STypeTrait<type> { \
        typedef valueType Value; \
        typedef readType Read; \
        enum { Width = width }; \
    }

ORION_TYPE(Type_Bool, unsigned char, unsigned char, 1);
ORION_TYPE(Type_UInt1, unsigned char, unsigned char, 1);
ORION_TYPE(Type_UInt2, unsigned char, unsigned char, 2);
ORION_TYPE(Type_UInt4, unsigned char, unsigned char, 4);
ORION_TYPE(Type_UInt8, unsigned char, unsigned, 8);
ORION_TYPE(Type_UInt16, unsigned short, unsigned, 16);
ORION_TYPE(Type_UInt32, unsigned, unsigned, 32);
ORION_TYPE(Type_UInt64, unsigned long long, unsigned long long, 64);
ORION_TYPE(Type_Int1, signed char, signed char, 1);
ORION_TYPE(Type_Int2, signed char, signed char, 2);
ORION_TYPE(Type_Int4, signed char, signed char, 4);
ORION_TYPE(Type_Int8, signed char, int, 8);
ORION_TYPE(Type_Int16, short, int, 16);
ORION_TYPE(Type_Int32, int, int, 32);
ORION_TYPE(Type_Int64, long long, long long, 64);
ORION_TYPE(Type_Float32, unsigned, unsigned, 32);
ORION_TYPE(Type_Float64, unsigned long long, unsigned long long, 64);

extern const char s_byteAligned[] __asm__("s_0982b378");
extern const char s_elementAligned[] __asm__("s_0982b3dc");
extern const char s_brokenAlignment[] __asm__("s_0982b390");

enum ECompression { Compression_Plain = 1, Compression_Bit, Compression_Huffman };

class CDecompression {
public:
    virtual void init(void *&memory);
    virtual void setNext(CDecompression *next);
    virtual void read(void *memory, unsigned iOffset) const = 0;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const = 0;

    static bool create(ECompression compression, const unsigned char *type, COrionBitStream *stream, void *&memory,
                       CDecompression *&decompression, unsigned &size) __asm__("FUN_08cec6e8");

protected:
    CDecompression(COrionBitStream *stream) : m_stream(stream) {}

    COrionBitStream *m_stream;
};

template <EType Type>
class CByteBitDecompression : public CDecompression {
public:
    typedef typename STypeTrait<Type>::Value Value;

    CByteBitDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;

    static const CGnTraceContext s_read;
    static const CGnTraceContext s_readArray;

    unsigned short m_bits;
};

template <EType Type>
void CByteBitDecompression<Type>::read(void *memory, unsigned iOffset) const
{
    GN_LIGHT_ASSERT((iOffset & 7) == 0, &s_read, GnError, 0x306, s_byteAligned, (s_brokenAlignment));
    Value *value = reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3));
    *value = SBitReader<typename STypeTrait<Type>::Read>::read(m_stream, m_bits);
}

template <EType Type>
void CByteBitDecompression<Type>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    GN_LIGHT_ASSERT((iOffset & 7) == 0, &s_readArray, GnError, 0x328, s_byteAligned, (s_brokenAlignment));
    Value *value = reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3));
    for (unsigned i = iAmount; i; i--) {
        *value = SBitReader<typename STypeTrait<Type>::Read>::read(m_stream, m_bits);
        value++;
    }
}

template <EType Type>
class CBitBitDecompression : public CDecompression {
public:
    typedef typename STypeTrait<Type>::Read Read;
    enum { Width = STypeTrait<Type>::Width };

    CBitBitDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;

    static const CGnTraceContext s_read;
    static const CGnTraceContext s_readArray;

    unsigned short m_bits;
};

inline unsigned placeBits(unsigned char value, unsigned bit, unsigned char)
{
    return value << bit;
}

inline unsigned placeBits(signed char value, unsigned bit, unsigned char mask)
{
    return static_cast<unsigned char>(value) << bit & mask;
}

template <EType Type>
void CBitBitDecompression<Type>::read(void *memory, unsigned iOffset) const
{
    unsigned bit = iOffset & 7;
    unsigned char mask = ~(0xff << Width) << bit;
    GN_LIGHT_ASSERT((iOffset & (Width - 1)) == 0, &s_read, GnError, 0x275, s_elementAligned, (s_brokenAlignment));
    unsigned char *byte = static_cast<unsigned char *>(memory) + (iOffset >> 3);
    unsigned value = *byte;
    value &= ~mask;
    value |= placeBits(SBitReader<Read>::read(m_stream, m_bits), bit, mask);
    *byte = value;
}

template <EType Type>
void CBitBitDecompression<Type>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    GN_LIGHT_ASSERT((iOffset & (Width - 1)) == 0, &s_readArray, GnError, 0x292, s_elementAligned, (s_brokenAlignment));
    unsigned char *byte = static_cast<unsigned char *>(memory) + (iOffset >> 3);
    unsigned i = iAmount;
    unsigned bit = iOffset & 7;
    unsigned char mask = 0;
    unsigned char value = 0;
    while (i) {
        mask |= static_cast<unsigned char>(~(0xff << Width)) << bit;
        value |= placeBits(SBitReader<Read>::read(m_stream, m_bits), bit, mask);
        bit += Width;
        int isFull = bit > 7;
        isFull |= --i == 0;
        if (isFull) {
            if (mask != 0xff) {
                unsigned current = *byte;
                current &= ~mask;
                current |= value;
                *byte = current;
            } else {
                *byte = value;
            }
            byte++;
            bit = 0;
            value = 0;
            mask = 0;
        }
    }
}

template <EType Type>
class CBytePlainDecompression : public CDecompression {
public:
    typedef typename STypeTrait<Type>::Value Value;

    CBytePlainDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;

    static const CGnTraceContext s_read;
    static const CGnTraceContext s_readArray;
};

template <EType Type>
void CBytePlainDecompression<Type>::read(void *memory, unsigned iOffset) const
{
    GN_LIGHT_ASSERT((iOffset & 7) == 0, &s_read, GnError, 0x16d, s_byteAligned, (s_brokenAlignment));
    Value *value = reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3));
    *value = SBitReader<typename STypeTrait<Type>::Read>::read(m_stream, STypeTrait<Type>::Width);
}

template <EType Type>
void CBytePlainDecompression<Type>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    GN_LIGHT_ASSERT((iOffset & 7) == 0, &s_readArray, GnError, 0x190, s_byteAligned, (s_brokenAlignment));
    Value *value = reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3));
    for (unsigned i = iAmount; i; i--) {
        *value = SBitReader<typename STypeTrait<Type>::Read>::read(m_stream, STypeTrait<Type>::Width);
        value++;
    }
}

inline unsigned placeFixedBits(unsigned char value, unsigned bit, unsigned char)
{
    return value << bit;
}

inline unsigned placeFixedBits(signed char value, unsigned bit, unsigned char mask)
{
    return value << bit & mask;
}

template <EType Type>
class CBitPlainDecompression : public CDecompression {
public:
    typedef typename STypeTrait<Type>::Read Read;
    enum { Width = STypeTrait<Type>::Width };

    CBitPlainDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;

    static const CGnTraceContext s_read;
    static const CGnTraceContext s_readArray;
};

template <EType Type>
void CBitPlainDecompression<Type>::read(void *memory, unsigned iOffset) const
{
    unsigned bit = iOffset & 7;
    unsigned char mask = ~(0xff << Width) << bit;
    GN_LIGHT_ASSERT((iOffset & (Width - 1)) == 0, &s_read, GnError, 0xdb, s_elementAligned, (s_brokenAlignment));
    unsigned char *byte = static_cast<unsigned char *>(memory) + (iOffset >> 3);
    unsigned value = *byte;
    value &= ~mask;
    value |= placeFixedBits(SBitReader<Read>::read(m_stream, Width), bit, mask);
    *byte = value;
}

template <EType Type>
void CBitPlainDecompression<Type>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    GN_LIGHT_ASSERT((iOffset & (Width - 1)) == 0, &s_readArray, GnError, 0xfa, s_elementAligned, (s_brokenAlignment));
    unsigned char *byte = static_cast<unsigned char *>(memory) + (iOffset >> 3);
    unsigned i = iAmount;
    unsigned bit = iOffset & 7;
    unsigned char mask = 0;
    unsigned char value = 0;
    while (i) {
        mask |= static_cast<unsigned char>(~(0xff << Width)) << bit;
        value |= placeFixedBits(SBitReader<Read>::read(m_stream, Width), bit, mask);
        bit += Width;
        int isFull = bit > 7;
        isFull |= --i == 0;
        if (isFull) {
            if (mask != 0xff) {
                unsigned current = *byte;
                current &= ~mask;
                current |= value;
                *byte = current;
            } else {
                *byte = value;
            }
            byte++;
            bit = 0;
            value = 0;
            mask = 0;
        }
    }
}

template <EType Type>
class CFloatBitDecompression : public CDecompression {
public:
    typedef typename STypeTrait<Type>::Value Value;

    CFloatBitDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;

    unsigned short m_bits;
};

template <EType Type>
void CFloatBitDecompression<Type>::read(void *memory, unsigned iOffset) const
{
    *reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3)) =
        SBitReader<Value>::read(m_stream, m_bits);
}

template <EType Type>
void CFloatBitDecompression<Type>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    Value *value = reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3));
    for (unsigned i = iAmount; i; i--) {
        *value = SBitReader<Value>::read(m_stream, m_bits);
        value++;
    }
}

template <EType Type>
class CFloatPlainDecompression : public CDecompression {
public:
    typedef typename STypeTrait<Type>::Value Value;

    CFloatPlainDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
};

template <EType Type>
void CFloatPlainDecompression<Type>::read(void *memory, unsigned iOffset) const
{
    *reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3)) =
        SBitReader<Value>::read(m_stream, STypeTrait<Type>::Width);
}

template <EType Type>
void CFloatPlainDecompression<Type>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    Value *value = reinterpret_cast<Value *>(static_cast<char *>(memory) + (iOffset >> 3));
    for (unsigned i = iAmount; i; i--) {
        *value = SBitReader<Value>::read(m_stream, STypeTrait<Type>::Width);
        value++;
    }
}

inline unsigned alignUp(unsigned alignment, unsigned value)
{
    unsigned rest = value % alignment;
    if (rest == 0)
        return value;
    return value + alignment - rest;
}

class CHuffmanDecompression : public CDecompression {
public:
    struct SNode {
        const void *m_value;
        SNode *m_parent;
        SNode *m_children[2];
    };

    CHuffmanDecompression(COrionBitStream *stream) : CDecompression(stream) {}
    static bool create(EType type, COrionBitStream *stream, void *&memory, CDecompression *&decompression,
                       unsigned &size) __asm__("FUN_08cec7b4");
    virtual void init(void *&memory);
    virtual void setNext(CDecompression *next);
    virtual void read(void *memory, unsigned iOffset) const;
    virtual void read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;

    CDecompression *internal() { return reinterpret_cast<CDecompression *>(m_internal); }
    const CDecompression *internal() const { return reinterpret_cast<const CDecompression *>(m_internal); }

    unsigned short m_codeBits;
    unsigned short m_alignment;
    char *m_values;
    unsigned m_amount;
    unsigned short m_size;
    unsigned short m_distance;
    SNode *m_root;
    unsigned m_internal[3];

private:
    static void createTree(SNode *node, unsigned *amount, unsigned *lastAmount, SNode *&leaf, SNode *&inner)
        __asm__("FUN_08ceb458");
    const SNode *find() const;
};

inline void *operator new(unsigned, void *memory)
{
    return memory;
}

class CPlainDecompression {
public:
    static bool create(EType type, COrionBitStream *stream, void *&memory, CDecompression *&decompression,
                       unsigned &size) __asm__("FUN_08cebb8c");
};

class CBitDecompression {
public:
    static bool create(EType type, COrionBitStream *stream, void *&memory, CDecompression *&decompression,
                       unsigned &size) __asm__("FUN_08cec524");
};

#endif
