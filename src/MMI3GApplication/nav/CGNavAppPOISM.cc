/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavAppPoiStateD1Ev=0x0813fdd4 _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD2Ev=0x08140008 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppPOISM.h"

extern const char s_couldNotProcessPOIAddCharacterIsBusyAt[] __asm__("s_093f7dfc");
extern const char s_format[] __asm__("s_093f7e38");
extern const char s_format2[] __asm__("s_093f7e3c");
extern const char s_couldNotProcessPOISelectInputIsBusyAt[] __asm__("s_093f7e40");
extern const char s_couldNotProcessPOIRequestValueListIsBusyAt[] __asm__("s_093f7e78");
extern const char s_couldNotProcessPOISetSortOrderIsBusyAt[] __asm__("s_093f7eb8");
extern const char s_enteringRequestDetailsLd[] __asm__("s_093f7f14");
extern const char s_type[] __asm__("s_093f7f34");
extern const char s_category[] __asm__("s_093f7f3c");
extern const char s_empty[] __asm__("s_093f7f4c");
extern const char s_geopos[] __asm__("s_093f7f50");
extern const char s_enteringSpell[] __asm__("s_093f7f5c");
extern const char s_format3[] __asm__("s_093f7f70");
extern const char s_format4[] __asm__("s_093f7f78");
extern const char s_cGNavAppPOISMDestroyed[] __asm__("s_093f7fa4");
extern const char s_requestValueListByDevCtrlLd[] __asm__("s_093f7f80");
extern const CHBTraceInfo traceStatemachinePOI __asm__("d_09a6db10");

static inline int differs(const CHBString &text, const CHBString &other)
{
    return (text == other) ^ 1;
}

void CGNavAppPOISM::addCharacter(const CHBString &character)
{
    CHBTrace trace(&traceStatemachinePOI);
    if (m_state.m_isBusy) {
        trace.warning(s_couldNotProcessPOIAddCharacterIsBusyAt);
        m_ctrl->sendPOI_Result(37, 1);
        return;
    }
    m_requestId = 37;
    if (m_state.m_isActive && m_state.m_isSpellable && m_state.m_validCharacters.find(character) != m_state.m_validCharacters.end()) {
        startRequest(37);
        int isWildcard = m_isWildcardEnabled && character == s_format && m_state.m_availableCharacters.find(s_format2) != m_state.m_availableCharacters.end();
        if (isWildcard)
            m_state.m_input += s_format2;
        else
            m_state.m_input += character;
        spell();
    } else {
        m_ctrl->sendPOI_Result(37, 1);
    }
}

void CGNavAppPOISM::selectInput(int refine)
{
    CHBTrace trace(&traceStatemachinePOI);
    if (m_state.m_isBusy) {
        trace.warning(s_couldNotProcessPOISelectInputIsBusyAt);
        m_ctrl->sendPOI_Result(38, 1);
        return;
    }
    m_requestId = 38;
    startRequest(38);
    if (!selectCurrentInput(refine)) {
        setIsBusy(0);
        m_ctrl->sendPOI_Result(38, 1);
    } else {
        finishRequest();
    }
}

void CGNavAppPOISM::requestValueList(const CHBString &anchor, int nextPage, int jumpToTopOfList)
{
    CHBTrace trace(&traceStatemachinePOI);
    if (m_state.m_isBusy) {
        trace.warning(s_couldNotProcessPOIRequestValueListIsBusyAt);
        m_ctrl->sendPOI_Result(45, 1);
        return;
    }
    m_requestId = 45;
    if (m_state.m_isActive) {
        startRequest(45);
        if (jumpToTopOfList)
            requestFirstValueList(m_state.m_input, nextPage);
        else
            requestFirstValueList(anchor, nextPage);
    } else {
        m_ctrl->sendPOI_Result(45, 1);
    }
}

void CGNavAppPOISM::setSortOrder(int sortOrder)
{
    CHBTrace trace(&traceStatemachinePOI);
    if (m_state.m_isBusy) {
        trace.warning(s_couldNotProcessPOISetSortOrderIsBusyAt);
        m_ctrl->sendPOI_Result(66, 1);
        return;
    }
    m_requestId = 66;
    startRequest(66);
    if (m_state.m_sortOrder != sortOrder) {
        m_state.m_sortOrder = sortOrder;
        m_ctrl->setPOI_SortOrder(sortOrder);
    }
    finishRequest();
}

void CGNavAppPOISM::requestFirstValueList(const CHBString &anchor, int nextPage)
{
    CHBTrace trace(&traceStatemachinePOI);
    m_receivedPages = 0;
    m_nextPage = nextPage;
    requestValueListByDevCtrl(anchor, nextPage, m_pageSize);
}

void CGNavAppPOISM::requestDetails(const CNavLocation &location)
{
    CHBTrace trace(&traceStatemachinePOI);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRequestDetailsLd, location.toString().c_str());
    m_isDetailsRequested = 1;
    m_detailLocation = location;
    m_ctrl->getNav()->requestLI_GetDetails(this, location);
}

int isCategorySelection(const CNavLocation &location)
{
    return location.size() > 1 && location.at(location.size() - 2).getCriterion() == NAV_LD_CRITERION
        && (location.at(location.size() - 2).getValue() == s_type || location.at(location.size() - 2).getValue() == s_category)
        && location.at(location.size() - 1).getCriterion() == NAV_LD_VALUE && location.at(location.size() - 1).getValue() == s_empty;
}

int CGNavAppPOISM::getValueListSortOrder()
{
    if (m_state.m_mode == 5 || m_state.m_mode == 6 || isCategorySelection(m_state.m_currentLD))
        return m_state.m_sortOrder;
    return 0;
}

int isGeoPositionSelection(const CNavLocation &location)
{
    return location.size() > 1 && location.at(location.size() - 2).getCriterion() == NAV_LD_CRITERION
        && location.at(location.size() - 2).getValue() == s_geopos && location.at(location.size() - 1).getCriterion() == NAV_LD_VALUE
        && location.at(location.size() - 1).getValue() == s_empty;
}

int CGNavAppPOISM::isSpellable()
{
    return (!getValueListSortOrder() || isCategorySelection(m_state.m_currentLD))
        && m_state.m_currentLD.entry(m_state.m_currentLD.size() - 1).getCriterion() == NAV_LD_VALUE
        && !isGeoPositionSelection(m_state.m_currentLD);
}

void CGNavAppPOISM::spell()
{
    CHBTrace trace(&traceStatemachinePOI);
    if (trace.isEnabled(64))
        trace.debug(s_enteringSpell);
    int criterion = m_state.m_currentLD.entry(m_state.m_currentLD.size() - 1).getCriterion();
    if (m_state.m_criterion != criterion) {
        m_state.m_criterion = criterion;
        m_ctrl->setPOI_CurrentSelectioCriterion(criterion);
    }
    m_state.m_currentLD.entry(m_state.m_currentLD.size() - 1).setText(m_state.m_input);
    if (isSpellable()) {
        setIsSpellable(1);
        requestSpellResult();
    } else {
        setIsUndoAvailable(0);
        if (differs(m_state.m_validCharacters, s_empty)) {
            m_state.m_validCharacters = s_empty;
            m_ctrl->setPOI_ValidCharacters(s_empty);
        }
        m_state.m_input = s_empty;
        if (differs(m_state.m_currentInput, s_empty)) {
            m_state.m_currentInput = s_empty;
            m_ctrl->setPOI_CurrentInput(s_empty);
        }
        setIsSpellable(0);
        setIsFullMatch(0);
        setIsValidDestination(0);
    }
    requestFirstValueList(s_empty, 1);
    if (isValueListAvailable())
        requestValueListCount();
    else
        setValueListCount(0);
}

CHBString CGNavAppListEntryText::toString() const
{
    if (m_count > 0) {
        CHBString count;
        count.format(s_format3, m_count);
        return m_text + count;
    }
    if (m_hasIndex) {
        CHBString index;
        index.format(s_format4, m_index);
        return m_text + index;
    }
    return m_text;
}

void normalizeCharacters(const CHBString &characters, CHBString &result)
{
    result = characters;
    CHBStringIterator wildcard = characters.find(s_format2);
    if (wildcard != characters.end())
        result = result.replace(wildcard, 1, s_format);
}

int hasCriterionEntry(const CNavLocation &location)
{
    for (int i = 0; i < location.size(); i++) {
        if (location.at(i).getCriterion() == NAV_LD_CRITERION)
            return 1;
    }
    return 0;
}

int areValuesFilled(const CNavLocation &location)
{
    for (int i = 0; i < location.size(); i++) {
        if (location.at(i).getFormat() == 1 && location.at(i).getValue().isEmpty())
            return 0;
    }
    return 1;
}

CGNavAppPOISM::~CGNavAppPOISM()
{
    CHBTrace trace(&traceStatemachinePOI);
    if (trace.isEnabled(64))
        trace.debug(s_cGNavAppPOISMDestroyed);
}

void CGNavAppPOISM::requestValueListByDevCtrl(const CHBString &anchor, int nextPage, int count)
{
    CHBTrace trace(&traceStatemachinePOI);
    m_isListRequested = 1;
    CNavLocation location;
    location = m_state.m_currentLD;
    if (!anchor.isEmpty())
        location.entry(location.size() - 1).setText(anchor);
    if (trace.isEnabled(64))
        trace.debug(s_requestValueListByDevCtrlLd, location.toString().c_str());
    if (m_isRefined && !m_state.m_input.isEmpty())
        location.set(513, m_state.m_input);
    int sortOrder = m_state.m_input.isEmpty() ? getValueListSortOrder() : 0;
    int size = count;
    m_ctrl->getNav()->requestLI_GetValueList(this, location, nextPage, sortOrder, 1, 0, m_anchor, count ? size : 20);
    m_receivedPages++;
}
