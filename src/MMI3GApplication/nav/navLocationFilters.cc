/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8  */
#include "LiPoiAh.h"

extern const char sNational[] __asm__("s_095782e8");
extern const char sAlphabetic[] __asm__("s_095782ec");

void prependLocation(CNavLocation &location, const CNavLocation &source)
{
    for (unsigned short i = 0; i < source.size(); i++) {
        if (source.at(i).getCriterion() == NAV_LD_GEO_POS)
            location.append(location.size(), source.at(i));
        else
            location.append(0, source.at(i));
    }
}

void removeFollowingCriterion(CNavLocation &location, const int &criterion)
{
    int index = location.indexOf(criterion);
    if (index >= 0 && index < location.size() - 1) {
        if (location.entry(index + 1).getCriterion() != NAV_LD_DETAIL)
            location.removeFirst(location.entry(index + 1).getCriterion());
        else if (index < location.size() - 2)
            location.removeFirst(location.entry(index + 2).getCriterion());
    }
}

CNavLocation reducePoiDetail(const CNavLocation &location, const CNavLocation &detail)
{
    CNavLocation reduced(detail);
    reduced.removeDetails(3);
    for (int i = 0; i < reduced.size(); i++) {
        int criterion = reduced.entry(i).getCriterion();
        if (criterion >= 1 && criterion <= 3 && location.containsId(criterion)) {
            CHBString text;
            location.getText(criterion, text);
            reduced.setText(criterion, text);
            if (location.hasDetail(criterion) && !reduced.hasDetail(criterion)) {
                int index = reduced.indexOf(criterion);
                CHBString extra;
                location.getDetail(criterion, extra);
                reduced.insert(index + 1, NAV_LD_DETAIL, extra);
            }
        }
    }
    return reduced;
}

CNavLocation reduceToGeoPos(const CNavLocation &location)
{
    CNavLocation result(location);
    int i = 0;
    while (i < result.size()) {
        if (result.entry(i).getCriterion() != NAV_LD_GEO_POS)
            result.remove(result.entry(i).getCriterion());
        else
            i++;
    }
    return result;
}

CNavLocation reduceToPosition(const CNavLocation &location)
{
    CNavLocation result(location);
    int i = 0;
    while (i < result.size()) {
        if (result.entry(i).getCriterion() != NAV_LD_NAV_ID && result.entry(i).getCriterion() != NAV_LD_GEO_POS
            && result.entry(i).getCriterion() != 768)
            result.remove(result.entry(i).getCriterion());
        else
            i++;
    }
    return result;
}

CNavLocation reduceToAddress(const CNavLocation &location)
{
    CNavLocation result(location);
    int i = 0;
    while (i < result.size()) {
        if (isAddressCriterion(result.entry(i).getCriterion()) != 1)
            result.remove(result.entry(i).getCriterion());
        else
            i++;
    }
    return result;
}

inline int isCategoryType(int type)
{
    return type == 2 || type == 4098;
}

inline int isNameType(int type)
{
    return type == 1 || type == 16;
}

void getCategoryOrder(const CNavLocation &location, int &order, CHBString &format, int alphabetic)
{
    int size = location.size();
    order = -1;
    format = sNational;
    for (int i = 0; i < size; i++) {
        if (location.at(i).getCriterion() == NAV_LD_CRITERION) {
            int type = parseSelectionCriterion(location.at(i).getValue());
            if (type != 20) {
                if (isCategoryType(type)) {
                    order = 0;
                    format = sAlphabetic;
                } else if (isNameType(type)) {
                    order = 0;
                    if (alphabetic)
                        format = sAlphabetic;
                    else
                        format = sNational;
                }
            }
        }
    }
}
