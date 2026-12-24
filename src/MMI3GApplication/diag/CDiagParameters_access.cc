/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: atexit=0x0804bfac _ZN14CDiagParameterC1Ev=0x08fd5a08 _ZN14CDiagParameterC1Eh=0x08fd5a54 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZGVZNK15CDiagParameters9parameterEt11EDiagAccessE10outOfRange=0x09d79f90 _ZZNK15CDiagParameters9parameterEt11EDiagAccessE10outOfRange=0x09d7aa98 __tcf_0=0x08fd6204 _ZGVZNK15CDiagParameters9parameterEt11EDiagAccessE5value=0x09d79f88 _ZZNK15CDiagParameters9parameterEt11EDiagAccessE5value=0x09d7aab0 __tcf_1=0x08fd6220 _ZGVZNK15CDiagParameters9parameterEt11EDiagAccessE7missing=0x09d79f80 _ZZNK15CDiagParameters9parameterEt11EDiagAccessE7missing=0x09d7aac8 __tcf_2=0x08fd623c _ZGVZN15CDiagParameters9parameterEt11EDiagAccessE10outOfRange=0x09d79f78 _ZZN15CDiagParameters9parameterEt11EDiagAccessE10outOfRange=0x09d7aae0 __tcf_3=0x08fd6258 _ZGVZN15CDiagParameters9parameterEt11EDiagAccessE5value=0x09d79f70 _ZZN15CDiagParameters9parameterEt11EDiagAccessE5value=0x09d7aaf8 __tcf_4=0x08fd6274 _ZGVZN15CDiagParameters9parameterEt11EDiagAccessE7missing=0x09d79f68 _ZZN15CDiagParameters9parameterEt11EDiagAccessE7missing=0x09d7ab10 __tcf_5=0x08fd6290 */
#include "CDiagParameters.h"

const CDiagParameter &CDiagParameters::parameter(unsigned short index, EDiagAccess access) const
{
    unsigned count = m_list.count();
    if (access == DIAG_RAW) {
        if (index >= count) {
            static CDiagParameter outOfRange;
            return outOfRange;
        }
        return m_list.at(index);
    }
    unsigned short i = 0;
    unsigned short position = 0;
    unsigned short offset = 0;
    while (position < index && i < count) {
        if (m_list.at(i).type() != DIAG_UINT8_PTR) {
            i++;
            position++;
            offset = 0;
        } else {
            unsigned length = m_list.at(i).length();
            offset = index - position;
            if (offset < length)
                position += offset;
            else {
                position += length;
                i++;
                offset = index - position;
            }
        }
    }
    if (i < count) {
        if (m_list.at(i).type() != DIAG_UINT8_PTR)
            return m_list.at(i);
        static CDiagParameter value;
        value = CDiagParameter(m_list.at(i).shared()[offset]);
        return value;
    }
    static CDiagParameter missing;
    return missing;
}

CDiagParameter &CDiagParameters::parameter(unsigned short index, EDiagAccess access)
{
    unsigned count = m_list.count();
    if (access == DIAG_RAW) {
        if (index >= count) {
            static CDiagParameter outOfRange;
            return outOfRange;
        }
        return m_list.at(index);
    }
    unsigned short i = 0;
    unsigned short position = 0;
    unsigned short offset = 0;
    while (position < index && i < count) {
        if (m_list.at(i).type() != DIAG_UINT8_PTR) {
            i++;
            position++;
            offset = 0;
        } else {
            unsigned length = m_list.at(i).length();
            offset = index - position;
            if (offset < length)
                position += offset;
            else {
                position += length;
                i++;
                offset = index - position;
            }
        }
    }
    if (i < count) {
        if (m_list.at(i).type() != DIAG_UINT8_PTR)
            return m_list.at(i);
        static CDiagParameter value;
        value = CDiagParameter(m_list.at(i).shared()[offset]);
        return value;
    }
    static CDiagParameter missing;
    return missing;
}

