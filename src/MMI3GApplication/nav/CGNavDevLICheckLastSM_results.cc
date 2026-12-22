/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN19CGNavDevDetailInfosC1Ei=0x08d97e60 _ZN19CGNavDevDetailInfosD1Ev=0x08d97e04 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLICheckLastSM.h"

extern const char s_receivedLIValueSpellGetUniqueCharactersValidCharactersFullMa[] __asm__("s_0984a868");
extern const char s_receivedProcessValueListGet[] __asm__("s_0984aa38");
extern const char s_element[] __asm__("s_0984aa58");
extern const char s_detailinfoPoiData[] __asm__("s_0984aa70");
extern const char s_canTParseValueListResultElement[] __asm__("s_0984aa98");
extern const char s_notValid[] __asm__("s_0984a900");
extern const char s_valid[] __asm__("s_0984a90c");
extern const char s_refinementNecessary[] __asm__("s_0984a914");
extern const char s_fullMatchExtendable[] __asm__("s_0984a92c");
extern const char s_fullMatch[] __asm__("s_0984a940");
extern const char s_writeResultFMValidEmpListRefEmpBigErrComplResult[] __asm__("s_0984a94c");
extern const CHBTraceInfo traceTopicLICheckLastLocationDescriptor __asm__("d_09d0f824");

void CGNavDevLICheckLastSM::processValueSpellGet(CGNavDevValueSpellGet *command)
{
    CHBTrace trace(&traceTopicLICheckLastLocationDescriptor);
    CGNavDevSpellerData *data = command->result();
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIValueSpellGetUniqueCharactersValidCharactersFullMa, data->m_uniqueCharacters.c_str(), data->m_validCharacters.c_str(), data->m_isFullMatch);
    m_isFullMatch = data->m_isFullMatch;
    m_hasNoValidCharacters = data->m_validCharacters.isEmpty();
    const int isDifferent = (int)(m_location.entry(m_location.size() - 1).getValue() == data->m_uniqueCharacters) ^ 1;
    if (isDifferent)
        m_isIncomplete = 1;
    if (state() == STATE_WAITING_FOR_LIST_AND_SPELLER)
        setState(STATE_WAITING_FOR_LIST);
    if (state() == STATE_WAITING_FOR_SPELLER)
        writeResult();
}

void CGNavDevLICheckLastSM::processValueListGet(CGNavDevValueListGet *command)
{
    CHBTrace trace(&traceTopicLICheckLastLocationDescriptor);
    if (trace.isEnabled(64))
        trace.debug(s_receivedProcessValueListGet);
    int i;
    const CGNavDevValueList *values = command->result();
    for (i = 0; i < values->m_texts.count(); i++) {
        if (trace.isEnabled(64)) {
            const int count = values->m_texts.size();
            const char *element = values->m_texts.at(i).c_str();
            const int attribute = values->m_attributes.at(i);
            trace.debug(s_element, i, count, element, attribute);
        }
    }
    m_isListEmpty = values->m_texts.count() <= 0;
    m_isListAmbiguous = values->m_texts.count() > 1;
    m_isRefinementNecessary = 0;
    if (values->m_texts.count() > 0) {
        CGNavDevDetailInfos details(10);
        CHBString name;
        if (navParseDetails(values->m_texts.at(0), name, details)) {
            for (i = 0; i < details.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(s_detailinfoPoiData, i, navCriterionName(details.at(i).criterion()), details.at(i).criterion(), details.at(i).isPoi(), details.at(i).data().c_str());
                if (details.at(i).criterion() == NAV_LD_DETAIL || details.at(i).criterion() == 0x500)
                    m_isRefinementNecessary = 1;
            }
        } else {
            trace.error(s_canTParseValueListResultElement, values->m_texts.at(0).c_str());
        }
    }
    if (state() == STATE_WAITING_FOR_LIST_AND_SPELLER)
        setState(STATE_WAITING_FOR_SPELLER);
    if (state() == STATE_WAITING_FOR_LIST)
        writeResult();
}

void CGNavDevLICheckLastSM::writeResult()
{
    CHBTrace trace(&traceTopicLICheckLastLocationDescriptor);
    int result = RESULT_ERROR;
    if (!m_hasError) {
        if (m_isFullMatch == 1 && !m_isListEmpty) {
            if (m_isListAmbiguous == 1 && !m_hasNoValidCharacters)
                result = RESULT_EXTENDABLE;
            else
            result = RESULT_COMPLETE;
            if (m_isRefinementNecessary == 1)
                result = RESULT_REFINEMENT_NECESSARY;
        } else if (m_isListAmbiguous == 1 && !m_hasNoValidCharacters) {
            result = RESULT_AMBIGUOUS;
        }
        if (m_isIncomplete == 1)
            result = RESULT_AMBIGUOUS;
    }
    CHBString text;
    switch (result) {
    case RESULT_ERROR:
        text = s_notValid;
        break;
    case RESULT_AMBIGUOUS:
        text = s_valid;
        break;
    case RESULT_REFINEMENT_NECESSARY:
        text = s_refinementNecessary;
        break;
    case RESULT_EXTENDABLE:
        text = s_fullMatchExtendable;
        break;
    case RESULT_COMPLETE:
        text = s_fullMatch;
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(s_writeResultFMValidEmpListRefEmpBigErrComplResult, m_isFullMatch, m_hasNoValidCharacters, m_isRefinementNecessary, m_isListEmpty, m_isListAmbiguous, m_hasError, m_isIncomplete, text.c_str());
    controller()->responseLI_CheckLastLocationDescriptorResult(result);
    setState(STATE_IDLE);
}
