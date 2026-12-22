/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CGNavDevValueC1Ev=0x0833ca18 _ZN13CGNavDevValueD1Ev=0x0833caf4 _ZN14CGNavDevValuesC1Ev=0x08106ef0 _ZN14CGNavDevValuesD1Ev=0x08100ca8 _ZN17CGNavDevValueListC1ERKS_=0x08d9df10 _ZN17CGNavDevValueListD1Ev=0x08d9d2e4 _ZN19CGNavDevDetailInfosC1Ei=0x08d97e60 _ZN19CGNavDevDetailInfosD1Ev=0x08d97e04 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevETCSM.h"

extern const char s_receivedErrorInETCValueListGet[] __asm__("s_0984b7f0");
extern const char s_startGetCriteriaTranslationCalled[] __asm__("s_0984bcdc");
extern const char s_startGetCriteriaTranslationCalledWithEmptyListAbord[] __asm__("s_0984bd00");
extern const char s_kategorie2[] __asm__("s_0984bac4");
extern const char s_getCritTransGetListfromentry[] __asm__("s_0984bad4");
extern const char s_calledSortListToOriginalOrder[] __asm__("s_0984bd3c");
extern const char s_sortListToOriginalOrderCrit0xNotFoundInList[] __asm__("s_0984bd5c");
extern const char s_detailinfoPoiData[] __asm__("s_0984bd94");
extern const char s_canTParseValueListResultElement[] __asm__("s_0984bdbc");
extern const char s_receivedETCProcessValueListGet[] __asm__("s_0984ba88");
extern const char s_element[] __asm__("s_0984baac");
extern const char s_eTCProcessValueListGetSucsessfull[] __asm__("s_0984baf8");
extern const char s_eTCProcessValueListGetNotAllCritreriasFound[] __asm__("s_0984bb20");
extern const CHBTraceInfo traceNavigationTopicETC __asm__("d_09d0f83c");

void CGNavDevETCSM::processValueListGetError(CGNavDevValueListGet *)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_receivedErrorInETCValueListGet);
    controller()->responseETC_getCriteriaTranslation(2, CGNavDevValues(), 0);
    setState(state() & ~(1 << STATE_TRANSLATING_CRITERIA));
}

void CGNavDevETCSM::translateCriteria(const CGNavDevIntList &criteria, const int &isSorted)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_startGetCriteriaTranslationCalled);
    m_criteria = criteria;
    m_isSorted = isSorted;
    m_248 = 0;
    m_values.clear();
    if (m_criteria.count() <= 0) {
        if (trace.isEnabled(64))
            trace.debug(s_startGetCriteriaTranslationCalledWithEmptyListAbord);
        controller()->responseETC_getCriteriaTranslation(2, m_values, 0);
    } else {
        {
            CNavLocation location;
            location.set(NAV_LD_GEO_POS, m_position);
            location.addCriterion(CHBString(s_kategorie2));
            location.addValue(CHBString());
            m_valueListGet.set(location, 0, 1, 20);
            if (trace.isEnabled(64))
                trace.debug(s_getCritTransGetListfromentry, location.toString().c_str());
            controller()->enqueueCommand(m_valueListGet, 0);
        }
        setState(state() | (1 << STATE_TRANSLATING_CRITERIA));
    }
}

void CGNavDevETCSM::sortToOriginalOrder()
{
    CHBTrace trace(&traceNavigationTopicETC);
    CGNavDevValues sorted;
    if (trace.isEnabled(64))
        trace.debug(s_calledSortListToOriginalOrder);
    for (int i = 0; i < m_criteria.count(); i++) {
        bool isFound = false;
        for (int j = 0; j < m_values.count() && !isFound; j++) {
            if (m_values.at(j).m_criterion == m_criteria.at(i)) {
                sorted.append(m_values.at(j));
                isFound = true;
            }
        }
        if (!isFound)
            trace.error(s_sortListToOriginalOrderCrit0xNotFoundInList, m_criteria.at(i), m_criteria.at(i));
    }
    m_values = sorted;
}

void CGNavDevETCSM::collectCriteria(const CGNavDevValueList &list)
{
    CHBTrace trace(&traceNavigationTopicETC);
    for (int index = 0; index < list.m_texts.count(); index++) {
        CGNavDevDetailInfos details(10);
        CGNavDevValue value;
        CHBString name;
        if (navParseDetails(list.m_texts.at(index), name, details)) {
            for (int i = 0; i < details.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(s_detailinfoPoiData, i, navCriterionName(details.at(i).criterion()), details.at(i).criterion(), details.at(i).isPoi(), details.at(i).data().c_str());
                if (details.at(i).isPoi() == 1) {
                    const int criterion = details.at(i).criterion();
                    if (m_criteria.indexOf(criterion) >= 0) {
                        value.m_criterion = details.at(i).criterion();
                        value.m_name = name;
                        m_values.append(value);
                    }
                }
            }
        } else {
            trace.error(s_canTParseValueListResultElement, list.m_texts.at(index).c_str());
        }
    }
}

void CGNavDevETCSM::processValueListGet(CGNavDevValueListGet *command)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_receivedETCProcessValueListGet);
    int i;
    CGNavDevValueList list(*command->result());
    for (i = 0; i < list.m_texts.count(); i++) {
        if (trace.isEnabled(64)) {
            const int count = list.m_texts.size();
            const char *element = list.m_texts.at(i).c_str();
            const int attribute = list.m_attributes.entry(i);
            trace.debug(s_element, i, count, element, attribute);
        }
    }
    const int isEntryRepeated = (list.m_flags & 0x40) > 0;
    const int hasNextPage = (list.m_flags & 0x20) > 0;
    if (isEntryRepeated == 1)
        list.m_texts.remove(0, 0);
    collectCriteria(list);
    if (hasNextPage == 1 && m_criteria.count() > m_values.count()) {
        CNavLocation location;
        location.set(NAV_LD_GEO_POS, m_position);
        location.addCriterion(CHBString(s_kategorie2));
        location.addValue(CHBString(list.m_texts.at(list.m_texts.count() - 1).c_str()));
        m_valueListGet.set(location, 0, 1, 20);
        if (trace.isEnabled(64))
            trace.debug(s_getCritTransGetListfromentry, location.toString().c_str());
        controller()->enqueueCommand(m_valueListGet, 0);
    } else if (m_criteria.count() == m_values.count()) {
        if (trace.isEnabled(64))
            trace.debug(s_eTCProcessValueListGetSucsessfull);
        if (!m_isSorted)
            sortToOriginalOrder();
        controller()->responseETC_getCriteriaTranslation(0, m_values, 1);
        setState(state() & ~(1 << STATE_TRANSLATING_CRITERIA));
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_eTCProcessValueListGetNotAllCritreriasFound);
        controller()->responseETC_getCriteriaTranslation(0, m_values, 0);
        setState(state() & ~(1 << STATE_TRANSLATING_CRITERIA));
    }
}
