/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: strcat=0x0804a8ec strlen=0x0804cc08 sprintf=0x0804bf58 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZN14CDiagParameterC1Eh=0x08fd5a54 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZTV17CDiagParameterSet=0x095d0f04 _ZTV15CDiagParameters=0x0996f980 _ZN18CDiagParameterListC1ERKS_=0x08fd47cc _ZN15CDiagParametersC1ERKS_=0x08fd62fc _ZNK15CDiagParameters8toStringEv=0x08fd63b0 */
#include "CDiagParameters.h"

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

void CDiagParameters::append(unsigned count, const unsigned char *bytes)
{
    if (bytes) {
        for (unsigned short i = 0; i < count; i++)
            append(CDiagParameter(bytes[i]));
    }
}
