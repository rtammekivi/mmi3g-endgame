/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZTV22CBitPlainDecompressionIL5EType16EE=0x0982af80 _Z11createPlainI22CBitPlainDecompressionIL5EType16EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceb970 _ZTV22CBitPlainDecompressionIL5EType32EE=0x0982af98 _Z11createPlainI22CBitPlainDecompressionIL5EType32EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceb994 _ZTV22CBitPlainDecompressionIL5EType33EE=0x0982afb0 _Z11createPlainI22CBitPlainDecompressionIL5EType33EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceb9b8 _ZTV22CBitPlainDecompressionIL5EType34EE=0x0982afc8 _Z11createPlainI22CBitPlainDecompressionIL5EType34EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceb9dc _ZTV23CBytePlainDecompressionIL5EType35EE=0x0982afe0 _Z11createPlainI23CBytePlainDecompressionIL5EType35EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceba00 _ZTV23CBytePlainDecompressionIL5EType36EE=0x0982aff8 _Z11createPlainI23CBytePlainDecompressionIL5EType36EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceba24 _ZTV23CBytePlainDecompressionIL5EType37EE=0x0982b010 _Z11createPlainI23CBytePlainDecompressionIL5EType37EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceba48 _ZTV23CBytePlainDecompressionIL5EType38EE=0x0982b028 _Z11createPlainI23CBytePlainDecompressionIL5EType38EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceba6c _ZTV22CBitPlainDecompressionIL5EType48EE=0x0982b040 _Z11createPlainI22CBitPlainDecompressionIL5EType48EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08ceba90 _ZTV22CBitPlainDecompressionIL5EType49EE=0x0982b058 _Z11createPlainI22CBitPlainDecompressionIL5EType49EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebab4 _ZTV22CBitPlainDecompressionIL5EType50EE=0x0982b070 _Z11createPlainI22CBitPlainDecompressionIL5EType50EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebad8 _ZTV23CBytePlainDecompressionIL5EType51EE=0x0982b088 _Z11createPlainI23CBytePlainDecompressionIL5EType51EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebafc _ZTV23CBytePlainDecompressionIL5EType52EE=0x0982b0a0 _Z11createPlainI23CBytePlainDecompressionIL5EType52EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebb20 _ZTV23CBytePlainDecompressionIL5EType53EE=0x0982b0b8 _Z11createPlainI23CBytePlainDecompressionIL5EType53EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebb44 _ZTV23CBytePlainDecompressionIL5EType54EE=0x0982b0d0 _Z11createPlainI23CBytePlainDecompressionIL5EType54EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cebb68 _ZTV24CFloatPlainDecompressionIL5EType69EE=0x0982ada0 _Z11createPlainI24CFloatPlainDecompressionIL5EType69EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cead2c _ZTV24CFloatPlainDecompressionIL5EType70EE=0x0982adb8 _Z11createPlainI24CFloatPlainDecompressionIL5EType70EEEbP15COrionBitStreamRPvRP14CDecompressionRj=0x08cead50 */
#include "COrionDecompression.h"

extern const CGnTraceContext traceCreate __asm__("d_0982b474");
extern const char s_false[] __asm__("s_0982b19c");
extern const char s_unknownType[] __asm__("s_0982b1a4");

template <class T>
bool createPlain(COrionBitStream *stream, void *&memory, CDecompression *&decompression, unsigned &size)
{
    decompression = new (memory) T(stream);
    memory = static_cast<char *>(memory) + sizeof(T);
    size = 0;
    return true;
}

template bool createPlain<CBitPlainDecompression<Type_Bool> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBitPlainDecompression<Type_UInt1> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBitPlainDecompression<Type_UInt2> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBitPlainDecompression<Type_UInt4> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_UInt8> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_UInt16> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_UInt32> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_UInt64> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBitPlainDecompression<Type_Int1> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBitPlainDecompression<Type_Int2> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBitPlainDecompression<Type_Int4> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_Int8> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_Int16> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_Int32> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CBytePlainDecompression<Type_Int64> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CFloatPlainDecompression<Type_Float32> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);
template bool createPlain<CFloatPlainDecompression<Type_Float64> >(COrionBitStream *stream, void *&memory,
    CDecompression *&decompression, unsigned &size);

bool CPlainDecompression::create(EType type, COrionBitStream *stream, void *&memory, CDecompression *&decompression,
                                 unsigned &size)
{
    switch (type) {
    case Type_Bool:
        return createPlain<CBitPlainDecompression<Type_Bool> >(stream, memory, decompression, size);
    case Type_UInt1:
        return createPlain<CBitPlainDecompression<Type_UInt1> >(stream, memory, decompression, size);
    case Type_UInt2:
        return createPlain<CBitPlainDecompression<Type_UInt2> >(stream, memory, decompression, size);
    case Type_UInt4:
        return createPlain<CBitPlainDecompression<Type_UInt4> >(stream, memory, decompression, size);
    case Type_UInt8:
        return createPlain<CBytePlainDecompression<Type_UInt8> >(stream, memory, decompression, size);
    case Type_UInt16:
        return createPlain<CBytePlainDecompression<Type_UInt16> >(stream, memory, decompression, size);
    case Type_UInt32:
        return createPlain<CBytePlainDecompression<Type_UInt32> >(stream, memory, decompression, size);
    case Type_UInt64:
        return createPlain<CBytePlainDecompression<Type_UInt64> >(stream, memory, decompression, size);
    case Type_Int1:
        return createPlain<CBitPlainDecompression<Type_Int1> >(stream, memory, decompression, size);
    case Type_Int2:
        return createPlain<CBitPlainDecompression<Type_Int2> >(stream, memory, decompression, size);
    case Type_Int4:
        return createPlain<CBitPlainDecompression<Type_Int4> >(stream, memory, decompression, size);
    case Type_Int8:
        return createPlain<CBytePlainDecompression<Type_Int8> >(stream, memory, decompression, size);
    case Type_Int16:
        return createPlain<CBytePlainDecompression<Type_Int16> >(stream, memory, decompression, size);
    case Type_Int32:
        return createPlain<CBytePlainDecompression<Type_Int32> >(stream, memory, decompression, size);
    case Type_Int64:
        return createPlain<CBytePlainDecompression<Type_Int64> >(stream, memory, decompression, size);
    case Type_Float32:
        return createPlain<CFloatPlainDecompression<Type_Float32> >(stream, memory, decompression, size);
    case Type_Float64:
        return createPlain<CFloatPlainDecompression<Type_Float64> >(stream, memory, decompression, size);
    default:
        GN_LIGHT_ASSERT(false, &traceCreate, GnError, 0xe7, s_false, (s_unknownType));
        return false;
    }
}
