/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CDiagParameterSetC2Ei=0x08fd5958 _ZN18CDiagParameterListC1Ev=0x08fd619c _ZN15CDiagParametersC1EiPK15CDiagDataBlocks=0x08fd6ec8 strcat=0x0804a8ec strlen=0x0804cc08 sprintf=0x0804bf58 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZN14CDiagParameterC1Eh=0x08fd5a54 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZTV17CDiagParameterSet=0x095d0f04 _ZTV15CDiagParameters=0x0996f980 _ZN18CDiagParameterListC1ERKS_=0x08fd47cc _ZN15CDiagParametersC1ERKS_=0x08fd62fc _ZNK15CDiagParameters8toStringEv=0x08fd63b0 */
#include "CDiagDataBlocks.h"

extern char parametersText[] __asm__("d_09d7a798");

extern const char sText[] __asm__("d_0996f998");
extern const char sOverride[] __asm__("s_0996fa48");
extern const char sText2[] __asm__("s_0996fa54");
extern const char sParamSizeD[] __asm__("s_0996fa5c");
extern const char sText3[] __asm__("d_0996fa74");
extern const char sText4[] __asm__("d_0996fa78");

void CDiagParameters::setByteOrder(EDiagByteOrder order)
{
    m_order = CDiagByteOrder(order);
}

CDiagParameters::CDiagParameters(const CDiagParameters &other)
    : CDiagParameterSet(other), m_list(other.m_list), m_44(0), m_48(0), m_order(other.m_order)
{
}

const char *CDiagParameters::toString() const
{
    int count = m_list.count();
    sprintf(parametersText, sParamSizeD, count, isOverride() ? sOverride : sText);
    for (unsigned short i = 0; i != m_list.count(); i++) {
        const char *text = m_list.at(i).toString();
        unsigned length = strlen(text);
        if (strlen(parametersText) + length + 2 > 760) {
            strcat(parametersText, sText2);
            return parametersText;
        }
        strcat(parametersText, text);
        strcat(parametersText, sText3);
    }
    strcat(parametersText, sText4);
    return parametersText;
}

void CDiagParameters::serialize(unsigned char *to, const CDiagByteOrder &order) const
{
    for (unsigned short i = 0; i != m_list.count(); i++)
        to = m_list.at(i).serialize(to, order);
}

int CDiagParameters::valueCount() const
{
    unsigned values = 0;
    unsigned count = m_list.count();
    for (unsigned i = 0; i < count; i++) {
        if (m_list.at(i).type() == DIAG_UINT8_PTR)
            values += m_list.at(i).length();
        else
            values++;
    }
    return values;
}

int CDiagParameters::skip(int count)
{
    if (!count)
        return 0;
    int skipped = 0;
    if (count > 0) {
        while (skipped < count && m_list.count() > 0) {
            if (m_list.at(0).type() == DIAG_UINT8_PTR) {
                int rest = count - skipped;
                unsigned length = m_list.at(0).length();
                if ((unsigned)rest < length) {
                    m_list.at(0).skip(rest);
                    skipped += rest;
                } else {
                    skipped += length;
                    m_list.remove(0, 0);
                }
            } else {
                m_list.remove(0, 0);
                skipped++;
            }
        }
    } else if (count < 0) {
        while (skipped > count && m_list.count() > 0) {
            int last = m_list.count() - 1;
            int rest = skipped - count;
            if (m_list.at(last).type() == DIAG_UINT8_PTR) {
                unsigned length = m_list.at(last).length();
                if ((unsigned)rest < length) {
                    m_list.at(last).skip(-rest);
                    skipped -= rest;
                } else {
                    skipped -= length;
                    m_list.removeLast();
                }
            } else {
                m_list.removeLast();
                skipped--;
            }
        }
    }
    return skipped;
}

static inline int both(int first, int second)
{
    return first & second;
}

int CDiagParameters::clip(int first, int last)
{
    int valid = 1;
    int count = valueCount();
    if (both(first >= 0, first < count) && both(last >= first, last < count))
        last = last - count + 1;
    else if (both(first >= 0, last < 0) && first - last <= count)
        last = last + 1;
    else if (both(first < 0, last < 0) && last >= first && absValue(first) <= count) {
        first += count;
        last = last + 1;
    } else if (both(first < 0, last >= 0) && last < count && last - first <= count) {
        first += count;
        last = last - count + 1;
    } else
        valid = 0;
    if (valid) {
        skip(first);
        skip(last);
    }
    return valid;
}

void CDiagParameters::append(unsigned count, const unsigned char *bytes)
{
    if (bytes) {
        for (unsigned short i = 0; i < count; i++)
            append(CDiagParameter(bytes[i]));
    }
}

CDiagParameters::CDiagParameters(int override, const CDiagDataBlocks *blocks)
    : CDiagParameterSet(override), m_44(0), m_48(0), m_order(DIAG_LITTLE_ENDIAN)
{
    if (blocks) {
        unsigned count = blocks->count();
        for (unsigned i = 0; i < count; i++) {
            if (blocks->isCopied(i))
                append(blocks->size(i), blocks->data(i));
            else
                append(blocks->size(i), blocks->data(i), DIAG_SHARE_DATA);
        }
    }
}
