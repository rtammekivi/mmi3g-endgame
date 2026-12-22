/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CGNavDevDetailInfoC1Ev=0x08d88174 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevRequests.h"

extern const char s_string[] __asm__("s_09847788");
extern const char s_0123456789[] __asm__("s_09847794");
extern const char s_format[] __asm__("s_098477a4");
extern const char s_leftPart[] __asm__("s_098477a8");
extern const char s_leftPartNoAdditionalInfo[] __asm__("s_098477b8");
extern const char s_restOfStringToAnalyseIter[] __asm__("s_098477dc");
extern const char s_format2[] __asm__("s_09847808");
extern const char s_poiFoundIter[] __asm__("s_0984780c");
extern const char s_format3[] __asm__("s_09847824");
extern const char s_geoindexFoundIter[] __asm__("s_09847828");
extern const char s_iterCriteriaDirty[] __asm__("s_09847844");
extern const char s_removeOrCriteria[] __asm__("s_09847868");
extern const char s_format4[] __asm__("s_09847888");
extern const char s_removeCriteria[] __asm__("s_0984788c");
extern const char s_foundSelCriteriaMSelCriteriaIsPoiMGeoIndexMHasGeoIndex[] __asm__("s_098478a8");
extern const char s_mValueIter[] __asm__("s_09847900");
extern const char s_findNextTabIter[] __asm__("s_09847918");
extern const char s_iterOverTheTabIter[] __asm__("s_09847934");
extern const char s_restOfStringToAnalyseNextTurnIter[] __asm__("s_09847954");
extern const char s_parsingEnds[] __asm__("s_09847988");
extern const CHBTraceInfo traceBaseCGNavDevUtilParseValueListElement __asm__("d_09d0f788");

int hbStringToInt(const char *text, char **end, int base) __asm__("FUN_0804a400");

static inline int isBefore(const CHBStringIterator &position, const CHBStringIterator &end)
{
    return (position == end) ^ 1;
}

int navParseDetails(const CHBString &text, CHBString &name, CGNavDevDetailInfos &details)
{
    CHBTrace trace(&traceBaseCGNavDevUtilParseValueListElement);
    if (trace.isEnabled(64))
        trace.debug(s_string, text.c_str());
    details.clear();
    CHBString digits(s_0123456789);
    CHBStringIterator position;
    CHBStringIterator next;
    CHBString rest;
    position = text.find(CHBString(s_format));
    if (isBefore(position, text.end())) {
        name = text.left(position);
        ++position;
        rest = text.mid(position);
        if (trace.isEnabled(64))
            trace.debug(s_leftPart, name.c_str());
    } else {
        name = text;
        if (trace.isEnabled(64))
            trace.debug(s_leftPartNoAdditionalInfo, name.c_str());
        return 1;
    }
    CHBString criterion;
    CHBString value;
    position = rest.begin();
    while (isBefore(position, rest.end())) {
        if (trace.isEnabled(64))
            trace.debug(s_restOfStringToAnalyseIter, rest.c_str(), rest.mid(position, 1).c_str());
        int isPoi = 0;
        int hasNumber = 0;
        while (digits.end() != digits.find(rest.mid(position, 1))) {
            if (CHBString(s_format2) == rest.mid(position, 1)) {
                isPoi = 1;
                if (trace.isEnabled(64))
                    trace.debug(s_poiFoundIter, rest.mid(position, 1).c_str());
            }
            if (CHBString(s_format3) == rest.mid(position, 1)) {
                hasNumber = 1;
                if (trace.isEnabled(64))
                    trace.debug(s_geoindexFoundIter, rest.mid(position, 1).c_str());
            }
            ++position;
        }
        if (position == rest.begin())
            return 0;
        ++position;
        criterion = rest.left(position);
        if (trace.isEnabled(64))
            trace.debug(s_iterCriteriaDirty, rest.mid(position, 1).c_str(), criterion.c_str());
        if (isPoi || hasNumber)
            criterion = criterion.mid(criterion.length() - 1);
        if (trace.isEnabled(64))
            trace.debug(s_removeOrCriteria, criterion.c_str());
        if (criterion.mid(1) == CHBString(s_format4))
            criterion = criterion.left(criterion.length() - 1);
        if (trace.isEnabled(64))
            trace.debug(s_removeCriteria, criterion.c_str());
        CGNavDevDetailInfo detail;
        if (!hasNumber) {
            detail.m_criterion = hbStringToInt(criterion.c_str(), 0, 10);
            detail.m_isPoi = isPoi;
            detail.m_hasNumber = 0;
            detail.m_number = 0;
        } else {
            detail.m_criterion = 0;
            detail.m_number = hbStringToInt(criterion.c_str(), 0, 10);
            detail.m_hasNumber = 1;
            detail.m_isPoi = 0;
        }
        if (trace.isEnabled(64))
            trace.debug(s_foundSelCriteriaMSelCriteriaIsPoiMGeoIndexMHasGeoIndex, criterion.c_str(), detail.m_criterion, detail.m_isPoi, detail.m_number, detail.m_hasNumber);
        if (rest.mid(position, 1) == CHBString(s_format4))
            ++position;
        value = rest.mid(position);
        value = value.left(value.find(CHBString(s_format)));
        detail.m_data = value;
        if (trace.isEnabled(64))
            trace.debug(s_mValueIter, detail.m_data.c_str(), rest.mid(position, 1).c_str());
        position = rest.find(CHBString(s_format));
        if (trace.isEnabled(64))
            trace.debug(s_findNextTabIter, rest.mid(position, 1).c_str());
        details.append(detail);
        ++position;
        if (trace.isEnabled(64))
            trace.debug(s_iterOverTheTabIter, rest.mid(position, 1).c_str());
        rest = rest.mid(position);
        position = rest.begin();
        if (trace.isEnabled(64))
            trace.debug(s_restOfStringToAnalyseNextTurnIter, rest.c_str(), rest.mid(position, 1).c_str());
    }
    if (trace.isEnabled(64))
        trace.debug(s_parsingEnds);
    return 1;
}
