/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 sscanf=0x0804b4d8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CRBDiagPass.h"
#include "diagConvert.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const char formatAscii[] __asm__("s_09a25b3c");
extern const char formatValue[] __asm__("s_09a25b40");

enum { DigitCount = 8 };

int CRBDiagPass::convert(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    if (!values || !values->valueCount()) {
        *result = createParameters(0, 0);
        return ResultOutput;
    }
    unsigned converted = 0;
    unsigned value = values->int32(0);
    if (m_format == 'B') {
        for (unsigned short i = 0; i < DigitCount; i++) {
            converted |= value % 10 << i * 4;
            value /= 10;
        }
        *result = createParameters(0, 0);
        diagAppend(converted, 0, result);
    } else if (m_format == 'H') {
        int factor = 1;
        unsigned short i;
        if (m_hasDenial) {
            unsigned rest = value;
            for (i = 0; i < DigitCount; i++) {
                if ((rest & 15) > 9) {
                    *result = values->clone();
                    sendOutput(FunctionDenial, m_factory, execInfo, *result);
                    return ResultNone;
                }
                rest >>= 4;
            }
        }
        for (i = 0; i < DigitCount; i++) {
            converted += ((value & 15 << i * 4) >> i * 4) * factor;
            factor *= 10;
        }
        *result = createParameters(0, 0);
        diagAppend(converted, 0, result);
    } else if (m_format == 'A') {
        char text[12];
        unsigned char size = sprintf(text, formatAscii, value);
        *result = createParameters(0, 0);
        if (*result)
            (*result)->append(size, (const unsigned char *)text);
    } else if (m_format == 'V') {
        int state = ResultOutput;
        int size = values->size();
        char *text = new char[size + 1];
        if (text) {
            unsigned number = 0;
            CDiagByteOrder order(DIAG_BIG_ENDIAN);
            values->serialize((unsigned char *)text, order);
            text[size] = 0;
            if (sscanf(text, formatValue, &number)) {
                *result = createParameters(0, 0);
                if (*result)
                    (*result)->append(number);
                else
                    state = ResultError;
            } else {
                *result = values->clone();
                sendOutput(FunctionDenial, m_factory, execInfo, *result);
                state = ResultNone;
            }
            delete[] text;
        } else
            state = ResultError;
        return state;
    } else
        *result = values->clone();
    return ResultOutput;
}
