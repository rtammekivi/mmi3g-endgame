/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN13CRBDiagFormatC1EiiPKiPKcS3_=0x093b55a8 _ZTV13CRBDiagFormat=0x09a26750 _ZNK13CRBDiagFormat10functionIdEPKc=0x093b56b4 _ZN13CRBDiagFormat10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b6308 _ZN14CDiagParameterC1EjPKh14EDiagOwnership=0x08fd5b84 _ZN14CDiagParameterD1Ev=0x08fd5c18 */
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

int CRBDiagFormat::format(const CDiagParameters *values, CDiagParameters **result, int withRest)
{
    if (!values || !values->valueCount())
        return ResultOutput;
    *result = createParameters(0, 0);
    int byte = 0;
    unsigned char group = 0;
    unsigned char bit = 0;
    unsigned short used = 0;
    short first;
    short *formats = 0;
    int read = readFormats(values, &first, &formats);
    unsigned short position = m_startIndex + first + read;
    unsigned short i;
    for (i = 0; i < m_count; i++) {
        unsigned char mask;
        short format = m_formats[i];
        if (m_formats[i] == FromInput) {
            format = formats[used];
            used++;
        }
        if (format < 0) {
            unsigned short size = -format;
            unsigned char *data = new unsigned char[size];
            for (int j = 0; j < size; j++) {
                data[j] = values->uint8(position);
                position++;
            }
            CDiagParameter parameter(size, data, DIAG_COPY_DATA);
            (*result)->append(parameter);
        } else if (format <= 6) {
            group = 1;
            mask = 0;
            if (!bit) {
                byte = values->uint8(position);
                position++;
            }
            for (int j = 0; j < format; j++)
                mask = mask * 2 + 1;
            (*result)->append((unsigned char)(byte >> bit & mask));
            bit += format;
            if (bit > 7)
                bit = 0;
        } else if (format > 99) {
            if (!bit) {
                byte = values->uint8(position);
                position++;
            }
            if (group != (unsigned char)format / 100) {
                int isUsed = group && bit;
                if (isUsed) {
                    byte = values->uint8(position);
                    position++;
                }
                group = format / 100;
            }
            unsigned short from = format % 100 / 10;
            unsigned short width = format % 10;
            mask = 0;
            for (int j = 0; j < width; j++)
                mask = mask * 2 + 1;
            (*result)->append((unsigned char)(byte >> from & mask));
            bit += from + width;
        } else {
            switch (format) {
            case FormatInt8:
                if (values->valueCount() <= position)
                    return ResultNone;
                (*result)->append((signed char)values->uint8(position));
                position++;
                break;
            case FormatUInt8:
                if (values->valueCount() <= position)
                    return ResultNone;
                (*result)->append((unsigned char)values->uint8(position));
                position++;
                break;
            case FormatInt16:
                if (values->valueCount() <= position + 1)
                    return ResultNone;
                (*result)->append((short)(values->uint8(position) << 8 | values->uint8(position + 1)));
                position += 2;
                break;
            case FormatUInt16:
                if (values->valueCount() <= position + 1)
                    return ResultNone;
                (*result)->append((unsigned short)(values->uint8(position) << 8 | values->uint8(position + 1)));
                position += 2;
                break;
            case FormatUInt16Swapped:
                if (values->valueCount() <= position + 1)
                    return ResultNone;
                (*result)->append((unsigned short)(values->uint8(position + 1) << 8 | values->uint8(position)));
                position += 2;
                break;
            case FormatInt24:
                if (values->valueCount() <= position + 2)
                    return ResultNone;
                (*result)->append((int)(values->uint8(position) << 16 | values->uint8(position + 1) << 8 | values->uint8(position + 2)));
                position += 3;
                break;
            case FormatUInt24:
                if (values->valueCount() <= position + 2)
                    return ResultNone;
                (*result)->append((unsigned)(values->uint8(position) << 16 | values->uint8(position + 1) << 8 | values->uint8(position + 2)));
                position += 3;
                break;
            case FormatUInt24Swapped:
                if (values->valueCount() <= position + 2)
                    return ResultNone;
                (*result)->append((unsigned)(values->uint8(position + 2) << 16 | values->uint8(position + 1) << 8 | values->uint8(position)));
                position += 3;
                break;
            case FormatInt32:
                if (values->valueCount() <= position + 3)
                    return ResultNone;
                (*result)->append((int)(values->uint8(position) << 24 | values->uint8(position + 1) << 16 | values->uint8(position + 2) << 8 | values->uint8(position + 3)));
                position += 4;
                break;
            case FormatUInt32:
                if (values->valueCount() <= position + 3)
                    return ResultNone;
                (*result)->append((unsigned)(values->uint8(position) << 24 | values->uint8(position + 1) << 16 | values->uint8(position + 2) << 8 | values->uint8(position + 3)));
                position += 4;
                break;
            case FormatUInt32Swapped:
                if (values->valueCount() <= position + 3)
                    return ResultNone;
                (*result)->append((unsigned)(values->uint8(position + 3) << 24 | values->uint8(position + 2) << 16 | values->uint8(position + 1) << 8 | values->uint8(position)));
                position += 4;
                break;
            }
        }
    }
    if (withRest == 1) {
        for (i = position; i < values->valueCount(); i++)
            (*result)->append(values->parameter(i, DIAG_BY_VALUE));
    }
    delete formats;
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

int CRBDiagFormat::reformat(const CDiagParameters *values, CDiagParameters **result)
{
    unsigned char byte = 0;
    unsigned short bit = 0;
    unsigned short group = 0;
    unsigned short used = 0;
    short first;
    short *formats = 0;
    if (values && values->valueCount()) {
        int read = readFormats(values, &first, &formats);
        unsigned short position = m_startIndex + first + read;
        *result = createParameters(0, 0);
        for (int i = 0; i < m_count; i++) {
            unsigned short format = m_formats[i];
            if (m_formats[i] == FromInput) {
                format = formats[used];
                used++;
            }
            if (format <= 6) {
                group = 1;
                byte |= values->uint8(position) << bit;
                bit += format;
                if (bit > 7) {
                    (*result)->append(byte);
                    bit = 0;
                    byte = 0;
                    group = 0;
                }
            } else if (format > 99) {
                struct SBitGroup {
                    unsigned short id;
                };
                SBitGroup nextGroup;
                nextGroup.id = format / 100;
                unsigned short next = nextGroup.id;
                if (group != next) {
                    if (group) {
                        (*result)->append(byte);
                        byte = 0;
                        bit = 0;
                    }
                    group = next;
                }
                unsigned short from = format % 100 / 10;
                unsigned short width = format % 10;
                byte |= values->uint8(position) << from;
                bit += from + width;
            } else {
                if (group) {
                    (*result)->append(byte);
                    group = 0;
                    byte = 0;
                }
                switch (format) {
                case FormatInt8:
                case FormatUInt8:
                    appendBytes(values->int32(position), 1, 1, result);
                    break;
                case FormatInt16:
                case FormatUInt16:
                    appendBytes(values->int32(position), 2, 1, result);
                    break;
                case FormatUInt16Swapped:
                    appendBytes(values->int32(position), 2, 0, result);
                    break;
                case FormatInt24:
                case FormatUInt24:
                    appendBytes(values->int32(position), 3, 1, result);
                    break;
                case FormatUInt24Swapped:
                    appendBytes(values->int32(position), 3, 0, result);
                    break;
                case FormatUInt32Swapped:
                    appendBytes(values->int32(position), 4, 0, result);
                    break;
                case FormatInt32:
                case FormatUInt32:
                default:
                    appendBytes(values->int32(position), 4, 1, result);
                    break;
                }
            }
            position++;
        }
        if (group)
            (*result)->append(byte);
    }
    return ResultOutput;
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
