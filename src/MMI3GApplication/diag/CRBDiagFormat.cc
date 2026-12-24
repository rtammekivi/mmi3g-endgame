/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN13CRBDiagFormatC1EiiPKiPKcS3_=0x093b55a8 _ZTV13CRBDiagFormat=0x09a26750 _ZNK13CRBDiagFormat10functionIdEPKc=0x093b56b4 _ZN13CRBDiagFormat10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b6308 */
#include "CRBDiagFormat.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

extern const char sourceFile[] __asm__("s_09a26798");
extern const char textFormat[] __asm__("s_09a26790");
extern const char textFormatWithRest[] __asm__("s_09a267a8");
extern const char textReformat[] __asm__("s_09a267b8");
extern const char textSetStartIndex[] __asm__("s_09a267c4");
extern const char textMakeTypeRight[] __asm__("s_09a267d4");
extern const char textNoFunction[] __asm__("s_09a267f8");

CRBDiagFormat::CRBDiagFormat(int first, int count, const int *formats, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textFormat, 5, 0)
    , m_first(first)
    , m_count(count)
    , m_formats(0)
    , m_startIndex(0)
{
    if (!formats)
        hbAssertFailed(41, sourceFile);
    else {
        m_formats = new int[m_count];
        for (int i = 0; i < m_count; i++)
            m_formats[i] = formats[i];
    }
}

int CRBDiagFormat::functionId(const char *name) const
{
    if (!name)
        hbAssertFailed(67, sourceFile);
    else {
        if (!compareTextIgnoreCase(textFormat, name))
            return FunctionFormat;
        if (!compareTextIgnoreCase(textFormatWithRest, name))
            return FunctionFormatWithRest;
        if (!compareTextIgnoreCase(textReformat, name))
            return FunctionReformat;
        if (!compareTextIgnoreCase(textSetStartIndex, name))
            return FunctionSetStartIndex;
        if (!compareTextIgnoreCase(textMakeTypeRight, name))
            return FunctionMakeTypeRight;
    }
    return NoFunction;
}

int CRBDiagFormat::readFormats(const CDiagParameters *values, short *first, short **formats)
{
    short used = 0;
    short open = 0;
    if (!values || !m_formats)
        return 0;
    if (m_first == FromInput) {
        *first = values->int32(0);
        used = 1;
    } else
        *first = m_first;
    short i;
    for (i = 0; i < m_count; i++) {
        if (m_formats[i] == FromInput)
            open++;
    }
    if (open > 0) {
        *formats = new short[open];
        for (i = 0; i < open; i++) {
            (*formats)[i] = values->int32(used);
            used++;
        }
    }
    return used;
}

int CRBDiagFormat::makeTypeRight(const CDiagParameters *values, CDiagParameters **result)
{
    if (!values || !values->valueCount())
        return ResultOutput;
    *result = createParameters(0, 0);
    if (!*result)
        return ResultOutput;
    for (unsigned short i = 0; i < values->valueCount(); i++) {
        if (!m_formats || i >= m_count)
            break;
        switch ((unsigned short)m_formats[i]) {
        case FormatInt8:
        case FormatUInt8:
            (*result)->append((unsigned char)values->int32(i));
            break;
        case FormatInt16:
        case FormatUInt16:
            (*result)->append((unsigned short)values->int32(i));
            break;
        case FormatInt32:
        case FormatUInt32:
            (*result)->append((unsigned)values->int32(i));
            break;
        default:
            (*result)->append(values->parameter(i, DIAG_BY_VALUE));
            break;
        }
    }
    return ResultOutput;
}

void CRBDiagFormat::appendBytes(unsigned value, unsigned short count, int isBigEndian, CDiagParameters **result)
{
    if (isBigEndian) {
        for (unsigned short i = count; i; i--)
            (*result)->append((unsigned char)(value >> (i * 8 - 8)));
    } else {
        for (unsigned short i = 0; i < count; i++)
            (*result)->append((unsigned char)(value >> i * 8));
    }
}

int CRBDiagFormat::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input.m_input->function()) {
    case FunctionFormat:
        return format(input.m_input->values(), result, 0);
    case FunctionFormatWithRest:
        return format(input.m_input->values(), result, 1);
    case FunctionReformat:
        return reformat(input.m_input->values(), result);
    case FunctionSetStartIndex:
        return setStartIndex(input.m_input->values(), result);
    case FunctionMakeTypeRight:
        return makeTypeRight(input.m_input->values(), result);
    default:
        return error(1537, textNoFunction);
    }
}
