/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CRBDiagSelect10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093af498 __sdivsi3_i4=0x08048e3c */
#include "CRBDiagSelect.h"

extern const char textNoFunction[] __asm__("s_09a25a3c");

int CRBDiagSelect::select(CDiagParameters *values, CDiagParameters **result, int isLength)
{
    unsigned size = 0;
    int first = m_first;
    int second = m_second;
    unsigned short used = 0;
    if (values && values->valueCount()) {
        if (m_positions) {
            if (m_count == 1 && !*m_positions && isContinuous())
                size = values->valueCount();
            else
                size = values->count();
        }
        if (first == FromInput) {
            first = values->int32(0);
            used = 1;
        }
        if (second == FromInput && size > used) {
            second = values->int32(used);
            used++;
        }
        if (first < 0) {
            first += size;
            if (first < 0)
                first = 0;
        } else {
            first += used;
            if (first >= size) {
                *result = createParameters(0, 0);
                return ResultOutput;
            }
        }
        if (second >= 0) {
            if (isLength == 1)
                second = second + first - 1;
            else
                second += used;
        } else {
            second += size;
            if (second < first)
                second = first;
        }
        if (m_positions) {
            if (m_count == 1 && !*m_positions && isContinuous()) {
                *result = values->clone();
                (*result)->clip(first, second);
                return ResultOutput;
            }
            *result = createParameters(0, 0);
            if (m_period == -1) {
                for (int i = 0; i < m_count; i++)
                    (*result)->append(((const CDiagParameters *)values)->parameter(m_positions[i] + first, DIAG_BY_VALUE));
            } else {
                int periods = (second - first + 1) / m_period;
                for (int period = 0; period < periods; period++) {
                    int start = m_period * period + first;
                    for (int i = 0; i < m_count; i++) {
                        unsigned position = m_positions[i] + start;
                        if (position >= size)
                            break;
                        (*result)->append(((const CDiagParameters *)values)->parameter(position, DIAG_BY_VALUE));
                    }
                }
            }
        } else
            *result = createParameters(0, 0);
    }
    return ResultOutput;
}

int CRBDiagSelect::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionSelectRange:
        return select(input->values(), result, 0);
    case FunctionSelectLength:
        return select(input->values(), result, 1);
    default:
        return error(3073, textNoFunction);
    }
}
