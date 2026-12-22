/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sscanf=0x0804b4d8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 */
#include "LiPoiAh.h"

extern const char sNumber[] __asm__("s_0957822c");
extern const char sRequestPOI_SelectListItem[] __asm__("s_09578230");
extern const char sHash[] __asm__("s_095782dc");
extern const char sInteger[] __asm__("s_095782e0");

extern "C" int sscanf(const char *text, const char *format, ...);

short LiPoiAh::findPoiCriterion(int criterion)
{
    CNavValueList list;
    int listState;
    list = m_proxy->getPOI_ValueList(listState);
    int valid = listState == NAV_STATE_VALID;
    int countState;
    unsigned count = m_proxy->getPOI_ValueListCount(countState);
    if (countState == NAV_STATE_VALID)
        valid &= 1;
    else
        valid = 0;
    if (valid) {
        CHBString text;
        text.format(sNumber, criterion);
        for (unsigned i = 0; i < count; i++) {
            if (list[i].m_criterion == criterion)
                return i;
        }
    }
    return -1;
}

void LiPoiAh::requestPOI_SelectListItem(const int &criterion)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestPOI_SelectListItem, (unsigned short)criterion);
    switch (criterion) {
    case 0x8001:
        m_proxy->requestPOI_SelectListItem(m_ctrl->navListener(), (unsigned short)findPoiCriterion(20), 0);
        break;
    case 0x8002:
        m_proxy->requestPOI_SelectListItem(m_ctrl->navListener(), (unsigned short)findPoiCriterion(2), 0);
        break;
    case 0x8009:
        m_proxy->requestPOI_SelectListItem(m_ctrl->navListener(), (unsigned short)findPoiCriterion(49), 0);
        break;
    }
}

int parseSelectionCriterion(const CHBString &text)
{
    int criterion = -1;
    CHBString number;
    CHBStringIterator hash = text.find(sHash);
    number = text.mid(hash + 1);
    if (!number.isEmpty())
        sscanf(number.c_str(), sInteger, &criterion);
    return criterion;
}

int getPoiIconCategory(const int &category)
{
    int icon = -1;
    if (category > 100) {
        if (category == 101)
            icon = 56;
        else if (category == 102)
            icon = 40;
        else if (category == 103)
            icon = 73;
        else if (category == 104)
            icon = 46;
        else if (category == 105)
            icon = 29;
        else if (category == 106)
            icon = 84;
        else if (category == 107)
            icon = 7;
        else if (category == 108)
            icon = 18;
        else if (category == 109)
            icon = 31;
        else if (category == 120)
            icon = 56;
        else if (category == 121)
            icon = 240;
        else if (category == 122)
            icon = 40;
        else if (category == 123)
            icon = 46;
        else if (category == 124)
            icon = 29;
        else if (category == 125)
            icon = 31;
        else if (category == 126)
            icon = 84;
        else if (category == 127)
            icon = 45;
        else if (category == 128)
            icon = 22;
        else if (category == 129)
            icon = 168;
    }
    return icon;
}

int isAddressCriterion(const int &criterion)
{
    return criterion == 1 || criterion == 263 || criterion == 2 || criterion == 16 || criterion == 3 || criterion == 5
        || criterion == 6 || criterion == 4 || criterion == 127;
}
