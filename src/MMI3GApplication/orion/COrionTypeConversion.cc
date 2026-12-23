/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
#include "COrionMemberDescription.h"

enum { TypeGroup_Mask = 0xf0, TypeGroup_Unsigned = 0x20, TypeGroup_Signed = 0x30, TypeGroup_Float = 0x40 };
enum { Type_ClassNine = 0x90, Type_ClassTen = 0xa0, Type_ClassEleven = 0xb0, Type_ClassFourteen = 0xe0 };
enum ETypeKind { TypeKind_Unknown, TypeKind_Value, TypeKind_Array };

extern const CGnTraceContext traceTarget __asm__("d_099f5e90");
extern const CGnTraceContext traceSource __asm__("d_099f5e9c");
extern const CGnTraceContext traceIndex __asm__("d_099f5ea8");
extern const char s_conditionFalse[] __asm__("s_099f5e08");
extern const char s_targetNotSupported[] __asm__("s_099f5e10");
extern const char s_cannotConvert[] __asm__("s_099f5e44");
extern const char s_indexNotSupported[] __asm__("s_099f5e6c");

Bool isConvertible(EType source, EType target) __asm__("FUN_09254522");
void getTypeSize(EType type, unsigned short &alignment, unsigned short &size) __asm__("FUN_09254564");
ETypeKind getTypeKind(EType type) __asm__("FUN_09254620");

ETypeKind getTypeKind(EType type)
{
    switch (type) {
    default:
        return TypeKind_Unknown;
    case Type_Bool:
    case Type_UInt1:
    case Type_UInt2:
    case Type_UInt4:
    case Type_UInt8:
    case Type_UInt16:
    case Type_UInt32:
    case Type_UInt64:
    case Type_UInt128:
    case Type_UInt256:
    case Type_Int1:
    case Type_Int2:
    case Type_Int4:
    case Type_Int8:
    case Type_Int16:
    case Type_Int32:
    case Type_Int64:
    case Type_Int128:
    case Type_Int256:
    case Type_Float16:
    case Type_Float32:
    case Type_Float64:
    case Type_Float128:
    case Type_Float256:
    case Type_Float80:
    case Type_Reference:
    case Type_ClassEleven:
    case Type_ClassFourteen:
        return TypeKind_Value;
    case Type_ClassNine:
    case Type_ClassTen:
        return TypeKind_Array;
    }
}

static inline Bool isGroupPair(int sourceGroup, int targetGroup, int source, int target)
{
    return sourceGroup == source && targetGroup == target;
}

Bool isConvertible(EType source, EType target)
{
    int sourceGroup = source & TypeGroup_Mask;
    int targetGroup = target & TypeGroup_Mask;
    if (sourceGroup == targetGroup)
        return 1;
    if (isGroupPair(sourceGroup, targetGroup, TypeGroup_Signed, TypeGroup_Unsigned))
        return 1;
    if (isGroupPair(sourceGroup, targetGroup, TypeGroup_Unsigned, TypeGroup_Unsigned))
        return 1;
    return isGroupPair(sourceGroup, targetGroup, TypeGroup_Signed, TypeGroup_Float);
}

static inline Bool isIndexUnsupported(EType type)
{
    return type != 0 && type != Type_UInt8 && type != Type_UInt16;
}

int getConversion(EType target, EType source, EType index)
{
    if (static_cast<unsigned char>(target - Type_Bool) > Type_Float256 - Type_Bool) {
        GN_LIGHT_ASSERT(0, &traceTarget, GnError, 67, s_conditionFalse, (s_targetNotSupported, target));
        return 0;
    }
    if (static_cast<unsigned char>(source - Type_Bool) > Type_Float256 - Type_Bool) {
        GN_LIGHT_ASSERT(0, &traceSource, GnWarning, 72, s_conditionFalse, (s_cannotConvert, source, target));
        return 0;
    }
    if (isIndexUnsupported(index)) {
        GN_LIGHT_ASSERT(0, &traceIndex, GnError, 77, s_conditionFalse, (s_indexNotSupported, index));
        return 0;
    }
    unsigned conversion = 0;
    if (source != Type_Bool)
        conversion = (source & 15) + 1;
    if (static_cast<unsigned>(source) > Type_UInt256)
        conversion += 9;
    if (static_cast<unsigned>(source) > Type_Int256)
        conversion += 9;
    if (static_cast<unsigned char>(source - Type_Float16) <= 4)
        conversion -= 4;
    if (index == Type_UInt8)
        conversion += 24;
    else if (index == Type_UInt16)
        conversion += 48;
    return conversion + 2;
}

void getTypeSize(EType type, unsigned short &alignment, unsigned short &size)
{
    switch (type) {
    default:
        alignment = 1;
        size = 0;
        break;
    case Type_Bool:
    case Type_UInt1:
    case Type_Int1:
        alignment = 1;
        size = 1;
        break;
    case Type_UInt2:
    case Type_Int2:
        alignment = 2;
        size = 2;
        break;
    case Type_UInt4:
    case Type_Int4:
        alignment = 4;
        size = 4;
        break;
    case Type_UInt8:
    case Type_Int8:
        alignment = 8;
        size = 8;
        break;
    case Type_UInt16:
    case Type_Int16:
    case Type_Float16:
        alignment = 16;
        size = 16;
        break;
    case Type_UInt32:
    case Type_Int32:
    case Type_Float32:
    case Type_Reference:
        alignment = 32;
        size = 32;
        break;
    case Type_UInt64:
    case Type_Int64:
    case Type_Float64:
        alignment = 32;
        size = 64;
        break;
    case Type_Float80:
        alignment = 32;
        size = 80;
        break;
    case Type_UInt128:
    case Type_Int128:
    case Type_Float128:
        alignment = 32;
        size = 128;
        break;
    case Type_UInt256:
    case Type_Int256:
    case Type_Float256:
        alignment = 32;
        size = 256;
        break;
    }
}

typedef int (*BoolGetter)(const void *object, unsigned offset, const void *base);
typedef unsigned char (*UInt8Getter)(const void *object, unsigned offset, const void *base);
typedef unsigned short (*UInt16Getter)(const void *object, unsigned offset, const void *base);
typedef unsigned (*UInt32Getter)(const void *object, unsigned offset, const void *base);
typedef unsigned long long (*UInt64Getter)(const void *object, unsigned offset, const void *base);
typedef float (*Float32Getter)(const void *object, unsigned offset, const void *base);
typedef double (*Float64Getter)(const void *object, unsigned offset, const void *base);

extern const BoolGetter boolGetters[] __asm__("d_09a5ee74");
extern const UInt8Getter uint1Getters[] __asm__("d_09a5ed4c");
extern const UInt8Getter uint2Getters[] __asm__("d_09a5ec24");
extern const UInt8Getter uint4Getters[] __asm__("d_09a5eafc");
extern const UInt8Getter uint8Getters[] __asm__("d_09a5a07c");
extern const UInt16Getter uint16Getters[] __asm__("d_09a5d7a0");
extern const UInt32Getter uint32Getters[] __asm__("d_09a5a2cc");
extern const UInt64Getter uint64Getters[] __asm__("d_09a5d300");
extern const UInt8Getter int1Getters[] __asm__("d_09a5e9d4");
extern const UInt8Getter int2Getters[] __asm__("d_09a5e8ac");
extern const UInt8Getter int4Getters[] __asm__("d_09a5e784");
extern const UInt8Getter int8Getters[] __asm__("d_09a5e65c");
extern const UInt16Getter int16Getters[] __asm__("d_09a5e534");
extern const UInt32Getter int32Getters[] __asm__("d_09a5a3f4");
extern const UInt64Getter int64Getters[] __asm__("d_09a5e40c");
extern const Float32Getter float32Getters[] __asm__("d_09a5a1a4");
extern const Float64Getter float64Getters[] __asm__("d_09a5e2e4");

Bool convertValue(EType sourceType, const void *source, EType targetType, void *target) __asm__("FUN_0925483c");

Bool convertValue(EType sourceType, const void *source, EType targetType, void *target)
{
    int conversion = getConversion(targetType, sourceType, static_cast<EType>(0));
    if (static_cast<unsigned>(conversion) <= 1)
        return 0;
    switch (targetType) {
    case Type_Bool:
        *static_cast<int *>(target) = boolGetters[conversion](source, 0, 0);
        break;
    case Type_UInt1:
        *static_cast<unsigned char *>(target) = uint1Getters[conversion](source, 0, 0);
        break;
    case Type_UInt2:
        *static_cast<unsigned char *>(target) = uint2Getters[conversion](source, 0, 0);
        break;
    case Type_UInt4:
        *static_cast<unsigned char *>(target) = uint4Getters[conversion](source, 0, 0);
        break;
    case Type_UInt8:
        *static_cast<unsigned char *>(target) = uint8Getters[conversion](source, 0, 0);
        break;
    case Type_UInt16:
        *static_cast<unsigned short *>(target) = uint16Getters[conversion](source, 0, 0);
        break;
    case Type_UInt32:
        *static_cast<unsigned *>(target) = uint32Getters[conversion](source, 0, 0);
        break;
    case Type_UInt64:
        *static_cast<unsigned long long *>(target) = uint64Getters[conversion](source, 0, 0);
        break;
    case Type_Int1:
        *static_cast<unsigned char *>(target) = int1Getters[conversion](source, 0, 0);
        break;
    case Type_Int2:
        *static_cast<unsigned char *>(target) = int2Getters[conversion](source, 0, 0);
        break;
    case Type_Int4:
        *static_cast<unsigned char *>(target) = int4Getters[conversion](source, 0, 0);
        break;
    case Type_Int8:
        *static_cast<unsigned char *>(target) = int8Getters[conversion](source, 0, 0);
        break;
    case Type_Int16:
        *static_cast<unsigned short *>(target) = int16Getters[conversion](source, 0, 0);
        break;
    case Type_Int32:
        *static_cast<unsigned *>(target) = int32Getters[conversion](source, 0, 0);
        break;
    case Type_Int64:
        *static_cast<unsigned long long *>(target) = int64Getters[conversion](source, 0, 0);
        break;
    case Type_Float32:
        *static_cast<float *>(target) = float32Getters[conversion](source, 0, 0);
        break;
    case Type_Float64:
        *static_cast<double *>(target) = float64Getters[conversion](source, 0, 0);
        break;
    default:
        return 0;
    }
    return 1;
}
