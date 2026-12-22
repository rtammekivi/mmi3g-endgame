/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SNavAttribute {
    enum {
        Int32 = 2,
        Int16 = 3,
        Int8 = 4,
        UInt32 = 5,
        UInt16 = 6,
        Bool = 12,
        Enum = 13,
        Range = 16,
        Handle = 17,
        SByte = 24,
        Short = 25,
        Word = 27,
        Byte = 28
    };

    int m_type;
    int m_value;
    int m_upper;
};

int navAttributeToInt(const SNavAttribute *attribute, int isUpper) __asm__("FUN_08f35778");

int navAttributeToInt(const SNavAttribute *const attribute, int isUpper)
{
    switch (attribute->m_type) {
    case SNavAttribute::UInt32:
    case SNavAttribute::Enum:
        return attribute->m_value;
    case SNavAttribute::UInt16:
    case SNavAttribute::Word:
        return *(const unsigned short *)&attribute->m_value;
    case SNavAttribute::Byte:
        return *(const unsigned char *)&attribute->m_value;
    case SNavAttribute::Int32:
        return attribute->m_value;
    case SNavAttribute::Int16:
    case SNavAttribute::Short:
        return *(const short *)&attribute->m_value;
    case SNavAttribute::Int8:
    case SNavAttribute::SByte:
        return *(const signed char *)&attribute->m_value;
    case SNavAttribute::Bool:
        return attribute->m_value == 1;
    case SNavAttribute::Range:
        if (!isUpper)
            return attribute->m_value;
        return attribute->m_upper;
    case SNavAttribute::Handle:
        return attribute->m_value;
    }
    return 0;
}
