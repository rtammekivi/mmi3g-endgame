/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZTV20CBitBitDecompressionIL5EType16EE=0x0982ae18 _Z9createBitI20CBitBitDecompressionIL5EType16EELS1_16EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebd50 _ZTV20CBitBitDecompressionIL5EType32EE=0x0982ae30 _Z9createBitI20CBitBitDecompressionIL5EType32EELS1_32EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebd7c _ZTV20CBitBitDecompressionIL5EType33EE=0x0982ae48 _Z9createBitI20CBitBitDecompressionIL5EType33EELS1_33EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebda8 _ZTV20CBitBitDecompressionIL5EType34EE=0x0982ae60 _Z9createBitI20CBitBitDecompressionIL5EType34EELS1_34EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebe44 _ZTV21CByteBitDecompressionIL5EType35EE=0x0982ae78 _Z9createBitI21CByteBitDecompressionIL5EType35EELS1_35EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebee0 _ZTV21CByteBitDecompressionIL5EType36EE=0x0982ae90 _Z9createBitI21CByteBitDecompressionIL5EType36EELS1_36EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebf7c _ZTV21CByteBitDecompressionIL5EType37EE=0x0982aea8 _Z9createBitI21CByteBitDecompressionIL5EType37EELS1_37EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec018 _ZTV21CByteBitDecompressionIL5EType38EE=0x0982aec0 _Z9createBitI21CByteBitDecompressionIL5EType38EELS1_38EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec0b4 _ZTV20CBitBitDecompressionIL5EType48EE=0x0982aed8 _Z9createBitI20CBitBitDecompressionIL5EType48EELS1_48EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec150 _ZTV20CBitBitDecompressionIL5EType49EE=0x0982aef0 _Z9createBitI20CBitBitDecompressionIL5EType49EELS1_49EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec17c _ZTV20CBitBitDecompressionIL5EType50EE=0x0982af08 _Z9createBitI20CBitBitDecompressionIL5EType50EELS1_50EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec218 _ZTV21CByteBitDecompressionIL5EType51EE=0x0982af20 _Z9createBitI21CByteBitDecompressionIL5EType51EELS1_51EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec2b4 _ZTV21CByteBitDecompressionIL5EType52EE=0x0982af38 _Z9createBitI21CByteBitDecompressionIL5EType52EELS1_52EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec350 _ZTV21CByteBitDecompressionIL5EType53EE=0x0982af50 _Z9createBitI21CByteBitDecompressionIL5EType53EELS1_53EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec3ec _ZTV21CByteBitDecompressionIL5EType54EE=0x0982af68 _Z9createBitI21CByteBitDecompressionIL5EType54EELS1_54EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cec488 _ZTV22CFloatBitDecompressionIL5EType69EE=0x0982add0 _Z14createFloatBitI22CFloatBitDecompressionIL5EType69EELS1_69EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceb020 _ZTV22CFloatBitDecompressionIL5EType70EE=0x0982ade8 _Z14createFloatBitI22CFloatBitDecompressionIL5EType70EELS1_70EEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceb0a0 */
#include "COrionDecompression.h"

extern const CGnTraceContext traceCreate __asm__("d_0982b480");
extern const char s_false[] __asm__("s_0982b19c");
extern const char s_unknownType[] __asm__("s_0982b1a4");

inline unsigned char getBitCount(unsigned value)
{
    int count;
    for (count = -1; count <= 30; count++) {
        if (value == 0)
            break;
        value >>= 1;
    }
    return count;
}

template <unsigned Width>
struct SBitCount {
    static void read(COrionBitStream *stream, unsigned short &bits)
    {
        bits = SBitReader<unsigned short>::read(stream, getBitCount(Width)) + 1;
    }
};

template <>
struct SBitCount<1> {
    static void read(COrionBitStream *, unsigned short &bits)
    {
        unsigned count = 0;
        for (unsigned width = 1; width > 1; width >>= 1)
            count++;
        bits = count + 1;
    }
};

template <class T, EType Type>
bool createBit(COrionBitStream *stream, void *&memory, CDecompression *&decompression, unsigned &size)
{
    decompression = new (memory) T(stream);
    memory = static_cast<char *>(memory) + sizeof(T);
    SBitCount<STypeTrait<Type>::Width>::read(stream, static_cast<T *>(decompression)->m_bits);
    size = 0;
    return true;
}

template <EType Type>
struct SFloatBits;

template <>
struct SFloatBits<Type_Float32> {
    typedef unsigned short Read;
    enum { Count = 5 };
};

template <>
struct SFloatBits<Type_Float64> {
    typedef unsigned Read;
    enum { Count = 6 };
};

template <class T, EType Type>
bool createFloatBit(COrionBitStream *stream, void *&memory, CDecompression *&decompression, unsigned &size)
{
    decompression = new (memory) T(stream);
    memory = static_cast<char *>(memory) + sizeof(T);
    static_cast<T *>(decompression)->m_bits =
        SBitReader<typename SFloatBits<Type>::Read>::read(stream, SFloatBits<Type>::Count) + 1;
    size = 0;
    return true;
}

template bool createBit<CBitBitDecompression<Type_Bool>, Type_Bool>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CBitBitDecompression<Type_UInt1>, Type_UInt1>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CBitBitDecompression<Type_UInt2>, Type_UInt2>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CBitBitDecompression<Type_UInt4>, Type_UInt4>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_UInt8>, Type_UInt8>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_UInt16>, Type_UInt16>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_UInt32>, Type_UInt32>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_UInt64>, Type_UInt64>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CBitBitDecompression<Type_Int1>, Type_Int1>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CBitBitDecompression<Type_Int2>, Type_Int2>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CBitBitDecompression<Type_Int4>, Type_Int4>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_Int8>, Type_Int8>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_Int16>, Type_Int16>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_Int32>, Type_Int32>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createBit<CByteBitDecompression<Type_Int64>, Type_Int64>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createFloatBit<CFloatBitDecompression<Type_Float32>, Type_Float32>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createFloatBit<CFloatBitDecompression<Type_Float64>, Type_Float64>(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);

bool CBitDecompression::create(EType type, COrionBitStream *stream, void *&memory, CDecompression *&decompression,
                               unsigned &size)
{
    switch (type) {
    case Type_Bool:
        return createBit<CBitBitDecompression<Type_Bool>, Type_Bool>(stream, memory, decompression, size);
    case Type_UInt1:
        return createBit<CBitBitDecompression<Type_UInt1>, Type_UInt1>(stream, memory, decompression, size);
    case Type_UInt2:
        return createBit<CBitBitDecompression<Type_UInt2>, Type_UInt2>(stream, memory, decompression, size);
    case Type_UInt4:
        return createBit<CBitBitDecompression<Type_UInt4>, Type_UInt4>(stream, memory, decompression, size);
    case Type_UInt8:
        return createBit<CByteBitDecompression<Type_UInt8>, Type_UInt8>(stream, memory, decompression, size);
    case Type_UInt16:
        return createBit<CByteBitDecompression<Type_UInt16>, Type_UInt16>(stream, memory, decompression, size);
    case Type_UInt32:
        return createBit<CByteBitDecompression<Type_UInt32>, Type_UInt32>(stream, memory, decompression, size);
    case Type_UInt64:
        return createBit<CByteBitDecompression<Type_UInt64>, Type_UInt64>(stream, memory, decompression, size);
    case Type_Int1:
        return createBit<CBitBitDecompression<Type_Int1>, Type_Int1>(stream, memory, decompression, size);
    case Type_Int2:
        return createBit<CBitBitDecompression<Type_Int2>, Type_Int2>(stream, memory, decompression, size);
    case Type_Int4:
        return createBit<CBitBitDecompression<Type_Int4>, Type_Int4>(stream, memory, decompression, size);
    case Type_Int8:
        return createBit<CByteBitDecompression<Type_Int8>, Type_Int8>(stream, memory, decompression, size);
    case Type_Int16:
        return createBit<CByteBitDecompression<Type_Int16>, Type_Int16>(stream, memory, decompression, size);
    case Type_Int32:
        return createBit<CByteBitDecompression<Type_Int32>, Type_Int32>(stream, memory, decompression, size);
    case Type_Int64:
        return createBit<CByteBitDecompression<Type_Int64>, Type_Int64>(stream, memory, decompression, size);
    case Type_Float32:
        return createFloatBit<CFloatBitDecompression<Type_Float32>, Type_Float32>(stream, memory, decompression, size);
    case Type_Float64:
        return createFloatBit<CFloatBitDecompression<Type_Float64>, Type_Float64>(stream, memory, decompression, size);
    default:
        GN_LIGHT_ASSERT(false, &traceCreate, GnError, 0x198, s_false, (s_unknownType));
        return false;
    }
}
