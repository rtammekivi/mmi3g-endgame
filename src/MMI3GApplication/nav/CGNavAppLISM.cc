/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CGNavAppLISM=0x093fa324 _ZTV12CGNavLIState=0x093fa314 _ZN10CGNavAppSMC2EP12CGNavAppBase=0x08150b8c _ZN10CGNavAppSMD2Ev=0x08150ba4 _ZN19CGNavAppLIInterfaceC2Ev=0x08146fec _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN20CNavHouseNumberRangeC1Ev=0x08146ebc _ZN20CNavHouseNumberRangeC1ERK9CHBStringS2_=0x08146ed4 _ZN20CNavHouseNumberRangeD1Ev=0x08146fc4 _ZN7CHBListI12CNavLocationEC1Ev=0x08148e04 _ZN7CHBListI12CNavLocationED1Ev=0x08106e98 _ZN7CHBListI12CNavLocationEixEi=0x08149668 _ZN7CHBListI12CNavLocationE6removeEii=0x081496e4 _ZN7CHBListI12CNavLocationE5clearEv=0x0814d0a0 _ZN7CHBListI12CNavLocationE6appendERKS0_=0x0814d244 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiED1Ev=0x0804d504 _ZN7CHBListIiEaSERKS0_=0x080d6bd4 _ZN7CHBListIiEixEi=0x0806baf8 _ZN7CHBListIiE6appendERKi=0x0806bec8 _ZN7CHBListIiE6resizeEiRKi=0x0814b1e0 _ZN12CGNavLIStateC1Ev=0x0814aef0 _ZN12CGNavLIStateD1Ev=0x08148ed8 _ZN12CGNavAppLISMC1EP12CGNavAppBaseiiiiiiiii=0x0814b5f0 _ZN12CGNavAppLISMD1Ev=0x08149084 _ZN12CGNavAppLISMD0Ev=0x08148f90 _ZdlPv=0x0807e414 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#define CHBLIST_CTOR_OUT_OF_LINE
#define CHBSTRING_IMPL
#include "CGNavAppLISM.h"
#include "CMostProperty.h"

extern template class CHBList<int>;
extern template class CHBList<CNavLocation>;

extern const CHBTraceInfo s_trace __asm__("d_09a6db28");
extern const char s_Could_not_process_LI_SP_AddCharacter_Busy_at_the[] __asm__("s_093fa468");
extern const char s_format_[] __asm__("s_093fa4a4");
extern const char s_format[] __asm__("s_093fa4a8");
extern const char s_Could_not_process_LI_SP_CancelSpeller_Busy_at_th[] __asm__("s_093fa4ac");
extern const char s_Could_not_process_LI_SP_SelectInput_Busy_at_the[] __asm__("s_093fa4e8");
extern const char s_Could_not_process_LI_SP_RequestValueList_Busy_at[] __asm__("s_093fa520");
extern const char s_Entering_spell_requestList[] __asm__("s_093fa560");
extern const char s_concatCharacters_s1_s2_returning[] __asm__("s_093fa580");
extern const char s_zipCode[] __asm__("s_093fa6b4");
extern const char s_town[] __asm__("s_093fa6c0");
extern const char s_street[] __asm__("s_093fa6c8");
extern const char s_junction[] __asm__("s_093fa6d4");
extern const char s_housenumber[] __asm__("s_093fa6e0");
extern const char s_retrieve_value_list_for_ambiguous_multi_criteria[] __asm__("s_093fa714");
extern const char s_requestValueList_ld[] __asm__("s_093fa75c");
extern const char s_format__[] __asm__("s_093fa774");
extern const char s_Entering_requestExpandStreetName[] __asm__("s_093fa778");
extern const char s_Could_not_expand_street_name_value_list_already[] __asm__("s_093fa79c");
extern const char s_CGNavAppLISM_destroyed[] __asm__("s_093fa7d8");
extern const char s_Could_not_process_LI_SP_SelectListItem_Busy_at_t[] __asm__("s_093fa7f0");
extern const char s_Set_mSpellerLD_to_mMultiCriteriaLD1[] __asm__("s_093fa82c");
extern const char s_Could_not_process_LI_SP_UndoCharacter_Busy_at_th[] __asm__("s_093fa850");
extern const char s_Could_not_process_LI_SetCurrentLD_Busy_at_the_mo[] __asm__("s_093fba9c");
extern const char s_CGNavAppLISM_created_mNarrowList[] __asm__("s_093fbad4");
extern const char s_updateValidCharacters_validCharacters_isFullMatc[] __asm__("s_093fbafc");
extern const char s_mSP_UndoCharacterStack_size[] __asm__("s_093fbb4c");
extern const char s_Do_not_auto_fill_house_numbers[] __asm__("s_093fbb70");
extern const char s_Could_not_process_LI_SP_SetInput_Busy_at_the_mom[] __asm__("s_093fbb90");
extern const char s_Could_not_process_LI_SP_DeleteAllCharacters_Busy[] __asm__("s_093fbbc8");
extern const char s_Could_not_process_LI_StartMultiCriteriaSpeller_B[] __asm__("s_093fbc08");
extern const char s_mMultiCriteriaLD1[] __asm__("s_093fbc4c");
extern const char s_mMultiCriteriaLD2[] __asm__("s_093fbc64");
extern const char s_Could_not_process_LI_StartSpeller_Busy_at_the_mo[] __asm__("s_093fbc7c");
extern const char s_Could_not_process_LI_RestoreState_Busy_at_the_mo[] __asm__("s_093fbcb4");

#define LI_RESULT(operation, result) \
    m_app->onInputResult(operation, result); \
    NAV_UPDATE(m_state.m_isBusy, 0, onInputBusyChanged)

#define LI_CHECK_BUSY(operation, text) \
    if (m_state.m_isBusy) { \
        trace.warning(text); \
        LI_RESULT(operation, 1) \
        return; \
    } \
    m_operation = operation;

static inline CNavLocationEntry &lastEntry(CNavLocation &location) { return location.entry(location.size() - 1); }

CGNavAppLISM::CGNavAppLISM(CGNavAppBase *app, int isListNarrowed, int isValueCountUsed, int isWildcardUsed, int isZipCodeExpanded, int isCriteriaChecked, int isHouseNumberManual, int isHouseNumberRangeUsed, int isStreetNameExpanded, int pageSize)
    : CGNavAppSM(app), m_isListNarrowed(isListNarrowed), m_isValueCountUsed(isValueCountUsed), m_isWildcardUsed(isWildcardUsed), m_isZipCodeExpanded(isZipCodeExpanded), m_isCriteriaChecked(isCriteriaChecked), m_isHouseNumberManual(isHouseNumberManual), m_isHouseNumberRangeUsed(isHouseNumberRangeUsed), m_isStreetNameExpanded(isStreetNameExpanded), m_operation(0), m_isInitial(1), m_isCriteriaPending(0), m_isAbbreviationPending(0), m_isSetAbbreviationPending(0), m_isSpellerDataPending(0), m_isValueListPending(0), m_isValueCountPending(0), m_isZipCodePending(0), m_isDetailsPending(0), m_isStreetNamePending(0), m_result(0), m_isInputSelected(0), m_criteriaRequestCount(0), m_pageSize(pageSize), m_valueListRequestCount(0), m_direction(0), m_isFirstFullMatch(0), m_isFirstRequest(0)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_CGNavAppLISM_created_mNarrowList, m_isListNarrowed));
    m_state.m_criteria.append(LD_COUNTRY_SET);
    m_state.m_criteria.append(LD_COUNTRY);
    m_app->onSelectionCriteriaChanged(m_state.m_criteria);
    m_app->onInputBusyChanged(m_state.m_isBusy);
    m_app->onCurrentLDChanged(m_state.m_currentLD);
    m_app->onStreetInCountryChanged(m_state.m_isStreetInCountry);
    m_app->onStreetInCityChanged(m_state.m_isStreetInCity);
    m_app->onNavigableChanged(m_state.m_isNavigable);
    m_app->onExtendableByStreetChanged(m_state.m_isExtendableByStreet);
    m_app->onExtendableByTownChanged(m_state.m_isExtendableByTown);
    m_app->onDetailAvailableChanged(m_state.m_isDetailAvailable);
    m_app->onInputChanged(m_state.m_shownInput);
    m_app->onSpellerCriterionChanged(m_state.m_criterion);
    m_app->onFullMatchChanged(m_state.m_isFullMatch);
    m_app->onSpellerActiveChanged(m_state.m_isSpellerActive);
    m_app->onUndoAvailableChanged(m_state.m_isUndoAvailable);
    m_app->onFirstCriterionChanged(m_state.m_criterion1);
    m_app->onSecondCriterionChanged(m_state.m_criterion2);
    m_app->onMultiCriteriaChanged(m_state.m_isMultiCriteria);
    m_app->onAmbiguousChanged(m_state.m_isAmbiguous);
    m_app->onHouseNumberRangeChanged(m_state.m_houseNumberRange);
}

CGNavAppLISM::~CGNavAppLISM()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_CGNavAppLISM_destroyed));
}

CGNavLIState::CGNavLIState()
    : m_isBusy(0), m_isDetailAvailable(0), m_isStreetInCountry(0), m_isStreetInCity(0), m_isNavigable(0), m_isExtendableByStreet(0), m_isExtendableByTown(0), m_isSpellerActive(0), m_criterion(0), m_isFullMatch(0), m_isUndoAvailable(0), m_valueCount(0), m_criterion1(0), m_criterion2(0), m_isMultiCriteria(0), m_isAmbiguous(0), m_hasValueList(0)
{
}

CGNavLIState &CGNavLIState::operator=(const CGNavLIState &other)
{
    m_spellerLD = other.m_spellerLD;
    m_multiCriteriaLD1 = other.m_multiCriteriaLD1;
    m_multiCriteriaLD2 = other.m_multiCriteriaLD2;
    m_undoStack = other.m_undoStack;
    m_validCharacters = other.m_validCharacters;
    m_input = other.m_input;
    m_isBusy = other.m_isBusy;
    m_currentLD = other.m_currentLD;
    m_criteria = other.m_criteria;
    m_isDetailAvailable = other.m_isDetailAvailable;
    m_isStreetInCountry = other.m_isStreetInCountry;
    m_isStreetInCity = other.m_isStreetInCity;
    m_isNavigable = other.m_isNavigable;
    m_isExtendableByStreet = other.m_isExtendableByStreet;
    m_isExtendableByTown = other.m_isExtendableByTown;
    m_isSpellerActive = other.m_isSpellerActive;
    m_shownInput = other.m_shownInput;
    m_criterion = other.m_criterion;
    m_isFullMatch = other.m_isFullMatch;
    m_isUndoAvailable = other.m_isUndoAvailable;
    m_shownCharacters = other.m_shownCharacters;
    m_valueCount = other.m_valueCount;
    m_values = other.m_values;
    m_houseNumberRange = other.m_houseNumberRange;
    m_criterion1 = other.m_criterion1;
    m_criterion2 = other.m_criterion2;
    m_isMultiCriteria = other.m_isMultiCriteria;
    m_isAmbiguous = other.m_isAmbiguous;
    m_hasValueList = other.m_hasValueList;
    return *this;
}

CHBString concatCharacters(const CHBString &first, const CHBString &second)
{
    CHBTrace trace(&s_trace);
    CHBString result(first);
    CHBStringIterator it = second.begin();
    for (; it != second.end(); it++) {
        if (result.find(second.mid(it, 1)) == result.end())
            result += second.mid(it, 1);
    }
    TRACE_DEBUG((s_concatCharacters_s1_s2_returning, first.c_str(), second.c_str(), result.c_str()));
    return result;
}

int isCityLD(const CNavLocation &location)
{
    int hasTown = 0;
    for (int i = 0; i < location.size(); i++) {
        if (location.at(i).getCriterion() != LD_COUNTRY_SET && location.at(i).getCriterion() != LD_COUNTRY && location.at(i).getCriterion() != LD_COUNTRY_ABBREVIATION && location.at(i).getCriterion() != LD_ZIP_CODE && location.at(i).getCriterion() != LD_TOWN && location.at(i).getCriterion() != LD_DETAIL && location.at(i).getCriterion() != 768)
            return 0;
        if (location.at(i).getCriterion() == LD_TOWN)
            hasTown = 1;
    }
    return hasTown;
}

int isCountryLD(const CNavLocation &location)
{
    for (int i = 0; i < location.size(); i++) {
        if (location.at(i).getCriterion() != LD_COUNTRY_SET && location.at(i).getCriterion() != LD_COUNTRY && location.at(i).getCriterion() != LD_COUNTRY_ABBREVIATION)
            return 0;
    }
    return 1;
}

int isCompleteLD(const CNavLocation &location)
{
    for (int i = 0; i < location.size(); i++) {
        if (location.at(i).getSubtype() == 1 && location.at(i).getValue().isEmpty())
            return 0;
    }
    return 1;
}

void replaceWildcard(const CHBString &text, CHBString &result)
{
    result = text;
    CHBStringIterator it = text.find(s_format);
    if (it != text.end())
        result = result.replace(it, 1, s_format_);
}

int removeEmptyPosition(CNavLocation &location)
{
    int index = location.indexOf(NAV_LD_GEO_POS);
    if (index < 0)
        return 0;
    if (index + 1 < location.size() && location.entry(index + 1).getCriterion() == LD_HOUSE_NUMBER && location.entry(index + 1).getValue().isEmpty())
        location.removeAt(index + 1);
    location.removeAt(index);
    return 1;
}

CNavLocation CGNavAppLISM::withCriterion(const CNavLocation &location, int criterion, const CHBString &input)
{
    CNavLocation result(location);
    result.removeFirst(criterion);
    if (criterion == LD_STREET_SECTION) {
        result.removeFirst(LD_STREET);
    } else if (criterion == LD_HOUSE_NUMBER) {
        result.removeFirst(LD_JUNCTION);
    } else if (criterion == LD_JUNCTION) {
        result.removeFirst(LD_HOUSE_NUMBER);
    } else if (criterion == LD_ZIP_CODE) {
        result.removeFirst(LD_STREET);
        result.removeFirst(LD_TOWN);
    }
    result.set(criterion, input);
    return result;
}

int CGNavAppLISM::hasCriterion(int criterion, CHBList<int> &criteria)
{
    for (int i = 0; i < criteria.count(); i++) {
        if (criteria[i] == criterion)
            return 1;
    }
    return 0;
}

void CGNavAppLISM::addCriterion(int criterion, CHBList<int> &criteria)
{
    for (int i = 0; i < criteria.count(); i++) {
        if (criteria[i] == criterion)
            return;
    }
    criteria.append(criterion);
}

void CGNavAppLISM::addCharacter(const CHBString &character)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_ADD_CHARACTER, s_Could_not_process_LI_SP_AddCharacter_Busy_at_the)
    if (m_state.m_isSpellerActive && m_state.m_shownCharacters.find(character) != m_state.m_shownCharacters.end()) {
        beginOperation(LI_ADD_CHARACTER);
        int isWildcard = m_isWildcardUsed && character == s_format_ && m_state.m_validCharacters.find(s_format) != m_state.m_validCharacters.end();
        if (isWildcard)
            m_state.m_input += s_format;
        else
            m_state.m_input += character;
        spell(1);
    } else {
        LI_RESULT(LI_ADD_CHARACTER, 1)
    }
}

void CGNavAppLISM::cancelSpeller()
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_CANCEL_SPELLER, s_Could_not_process_LI_SP_CancelSpeller_Busy_at_th)
    if (m_state.m_isSpellerActive) {
        beginOperation(LI_CANCEL_SPELLER);
        clearSpeller();
        endOperation(0);
    } else {
        LI_RESULT(LI_CANCEL_SPELLER, 1)
    }
}

void CGNavAppLISM::selectInput()
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_SELECT_INPUT, s_Could_not_process_LI_SP_SelectInput_Busy_at_the)
    beginOperation(LI_SELECT_INPUT);
    if (!selectFirstItem()) {
        LI_RESULT(LI_SELECT_INPUT, 1)
    }
}

void CGNavAppLISM::getValueList(const CHBString &text, int direction, int isInputUsed)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_REQUEST_VALUE_LIST, s_Could_not_process_LI_SP_RequestValueList_Busy_at)
    if (m_state.m_isSpellerActive && (!m_state.m_isAmbiguous || m_state.m_hasValueList)) {
        beginOperation(LI_REQUEST_VALUE_LIST);
        if (isInputUsed)
            requestValueList(m_state.m_input, direction, m_pageSize);
        else
            requestValueList(text, direction, m_pageSize);
    } else {
        LI_RESULT(LI_REQUEST_VALUE_LIST, 1)
    }
}

void CGNavAppLISM::requestSpellerData(int isFirst)
{
    m_isSpellerDataPending = 1;
    if (m_state.m_isMultiCriteria && m_state.m_isAmbiguous) {
        if (isFirst) {
            m_isFirstRequest = 1;
            m_app->navDevCtrl()->requestLI_GetSpellerData(this, m_state.m_multiCriteriaLD1);
        } else {
            m_isFirstRequest = 0;
            m_app->navDevCtrl()->requestLI_GetSpellerData(this, m_state.m_multiCriteriaLD2);
        }
    } else {
        m_app->navDevCtrl()->requestLI_GetSpellerData(this, m_state.m_spellerLD);
    }
}

void CGNavAppLISM::requestValueCount()
{
    if (m_isValueCountUsed) {
        m_isValueCountPending = 1;
        if (m_state.m_isMultiCriteria && m_state.m_isAmbiguous && m_state.m_hasValueList)
            m_app->navDevCtrl()->requestLI_GetValueCount(this, m_state.m_multiCriteriaLD1);
        else
            m_app->navDevCtrl()->requestLI_GetValueCount(this, m_state.m_spellerLD);
    }
}

void CGNavAppLISM::spell(int isListRequested)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Entering_spell_requestList, isListRequested));
    if (!m_state.m_isAmbiguous) {
        lastEntry(m_state.m_spellerLD).setName(m_state.m_input);
    } else {
        lastEntry(m_state.m_multiCriteriaLD1).setName(m_state.m_input);
        lastEntry(m_state.m_multiCriteriaLD2).setName(m_state.m_input);
    }
    requestSpellerData(1);
    if (!m_state.m_isAmbiguous) {
        if (isListRequested) {
            requestValueList(CHBString(), 1, m_pageSize);
            requestValueCount();
        }
    }
}

void CGNavAppLISM::requestExpandStreetName()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Entering_requestExpandStreetName));
    if (!m_isValueListPending) {
        m_isStreetNamePending = 1;
        CNavLocation location(m_state.m_currentLD);
        location.set(LD_TOWN, s_format__);
        m_app->navDevCtrl()->requestLI_GetValueList(this, location, 1, 0, 0, 0, CHBString(), 20);
    } else {
        trace.warning(s_Could_not_expand_street_name_value_list_already);
    }
}

void CGNavAppLISM::requestNextSelectionCriteria()
{
    m_isCriteriaPending = 1;
    const CNavLocation &first = m_criteriaLDs[0];
    m_criteriaLD = first;
    const CNavLocation &location = m_criteriaLDs[0];
    m_app->navDevCtrl()->requestLI_GetAvailableSelectionCriteria(this, location);
    m_criteriaLDs.remove(0, 0);
}

void CGNavAppLISM::undoCharacter()
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_UNDO_CHARACTER, s_Could_not_process_LI_SP_UndoCharacter_Busy_at_th)
    if (m_state.m_isSpellerActive && m_state.m_undoStack.count() > 1) {
        beginOperation(LI_UNDO_CHARACTER);
        m_state.m_input = m_state.m_undoStack.at(m_state.m_undoStack.count() - 2);
        m_state.m_undoStack.remove(m_state.m_undoStack.count() - 1, m_state.m_undoStack.count() - 1);
        m_state.m_undoStack.remove(m_state.m_undoStack.count() - 1, m_state.m_undoStack.count() - 1);
        if (m_state.m_isMultiCriteria)
            m_state.m_isAmbiguous = 1;
        spell(1);
    } else {
        LI_RESULT(LI_UNDO_CHARACTER, 1)
    }
}

void CGNavAppLISM::saveState(int isSaved)
{
    CHBTrace trace(&s_trace);
    CMostPayload stream;
    if (isSaved)
        stream << m_savedState;
    else
        stream << m_state;
    m_app->onStateSaved(stream);
}

void CGNavAppLISM::beginOperation(int operation)
{
    NAV_UPDATE(m_state.m_isBusy, 1, onInputBusyChanged)
    m_savedState = m_state;
    m_operation = operation;
    m_result = 0;
}

void CGNavAppLISM::setInput(const CHBString &input, int isSelected)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_SET_INPUT, s_Could_not_process_LI_SP_SetInput_Busy_at_the_mom)
    if (m_state.m_isSpellerActive) {
        beginOperation(LI_SET_INPUT);
        m_state.m_undoStack.clear();
        NAV_UPDATE(m_state.m_isUndoAvailable, 0, onUndoAvailableChanged)
        m_state.m_input = input;
        spell(1);
        m_isInputSelected = isSelected;
    } else {
        LI_RESULT(LI_SET_INPUT, 1)
    }
}

void CGNavAppLISM::deleteAllCharacters()
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_DELETE_ALL_CHARACTERS, s_Could_not_process_LI_SP_DeleteAllCharacters_Busy)
    if (m_state.m_isSpellerActive) {
        beginOperation(LI_DELETE_ALL_CHARACTERS);
        if (m_state.m_shownInput.length()) {
            NAV_UPDATE(m_state.m_isUndoAvailable, 0, onUndoAvailableChanged)
            m_state.m_undoStack.clear();
            m_state.m_input = s_format__;
            if (m_state.m_isMultiCriteria)
                m_state.m_isAmbiguous = 1;
            spell(1);
        } else {
            endOperation(0);
        }
    } else {
        LI_RESULT(LI_DELETE_ALL_CHARACTERS, 1)
    }
}

void CGNavAppLISM::updateValidCharacters(const CHBString &characters, int isFullMatch, const CHBString &input)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_updateValidCharacters_validCharacters_isFullMatc, characters.c_str(), isFullMatch, input.c_str()));
    TRACE_DEBUG((s_mSP_UndoCharacterStack_size, m_state.m_undoStack.count()));
    if (m_isHouseNumberManual && m_state.m_criterion == LD_HOUSE_NUMBER && ((m_operation == LI_START_SPELLER && !input.isEmpty()) || (m_operation == LI_UNDO_CHARACTER && !input.isEmpty() && m_state.m_undoStack.count() == 0))) {
        TRACE_DEBUG((s_Do_not_auto_fill_house_numbers));
        m_state.m_validCharacters = input.left(1);
        m_state.m_isFullMatch = 0;
        m_state.m_input = s_format__;
    } else {
        m_state.m_validCharacters = characters;
        m_state.m_isFullMatch = isFullMatch;
        m_state.m_input = input;
    }
    if (m_isWildcardUsed) {
        replaceWildcard(m_state.m_validCharacters, m_state.m_shownCharacters);
        replaceWildcard(m_state.m_input, m_state.m_shownInput);
    } else {
        m_state.m_shownCharacters = m_state.m_validCharacters;
        m_state.m_shownInput = m_state.m_input;
    }
    m_state.m_undoStack.append(m_state.m_input);
    NAV_UPDATE(m_state.m_isUndoAvailable, m_state.m_undoStack.count() > 1, onUndoAvailableChanged)
    m_app->onValidCharactersChanged(m_state.m_shownCharacters);
    m_app->onFullMatchChanged(m_state.m_isFullMatch);
    m_app->onInputChanged(m_state.m_shownInput);
}

void CGNavAppLISM::restoreState(CHBInputStream &state)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_RESTORE_STATE, s_Could_not_process_LI_RestoreState_Busy_at_the_mo)
    state >> m_state;
    NAV_UPDATE(m_state.m_isBusy, 1, onInputBusyChanged)
    m_app->onSelectionCriteriaChanged(m_state.m_criteria);
    m_app->onCurrentLDChanged(m_state.m_currentLD);
    m_app->onStreetInCountryChanged(m_state.m_isStreetInCountry);
    m_app->onStreetInCityChanged(m_state.m_isStreetInCity);
    m_app->onNavigableChanged(m_state.m_isNavigable);
    m_app->onExtendableByStreetChanged(m_state.m_isExtendableByStreet);
    m_app->onExtendableByTownChanged(m_state.m_isExtendableByTown);
    m_app->onDetailAvailableChanged(m_state.m_isDetailAvailable);
    m_app->onInputChanged(m_state.m_shownInput);
    m_app->onSpellerCriterionChanged(m_state.m_criterion);
    m_app->onFullMatchChanged(m_state.m_isFullMatch);
    m_app->onSpellerActiveChanged(m_state.m_isSpellerActive);
    m_app->onUndoAvailableChanged(m_state.m_isUndoAvailable);
    m_app->onValueListChanged(m_state.m_values);
    m_app->onValidCharactersChanged(m_state.m_shownCharacters);
    m_app->onValueCountChanged(m_state.m_valueCount);
    m_app->onFirstCriterionChanged(m_state.m_criterion1);
    m_app->onSecondCriterionChanged(m_state.m_criterion2);
    m_app->onMultiCriteriaChanged(m_state.m_isMultiCriteria);
    m_app->onAmbiguousChanged(m_state.m_isAmbiguous);
    LI_RESULT(LI_RESTORE_STATE, 0)
}

void CGNavAppLISM::requestSelectionCriteria()
{
    if (m_isCriteriaChecked) {
        m_state.m_isStreetInCountry = 0;
        m_state.m_isStreetInCity = 0;
        int isTownLast = 0;
        if (m_state.m_currentLD.containsId(LD_STREET) && m_state.m_currentLD.containsId(LD_TOWN))
            isTownLast = m_state.m_currentLD.indexOf(LD_STREET) < m_state.m_currentLD.indexOf(LD_TOWN);
        m_isCriteriaPending = 1;
        m_state.m_criteria.resize(0, 0);
        m_criteriaLDs.clear();
        m_criteriaLDs.append(m_state.m_currentLD);
        if (m_state.m_currentLD.containsId(LD_STREET)) {
            CNavLocation location(m_state.m_currentLD);
            location.removeFirst(LD_STREET);
            m_criteriaLDs.append(location);
        }
        if (m_state.m_currentLD.containsId(LD_JUNCTION)) {
            CNavLocation location(m_state.m_currentLD);
            location.removeFirst(LD_JUNCTION);
            m_criteriaLDs.append(location);
        }
        if (m_state.m_currentLD.containsId(LD_HOUSE_NUMBER)) {
            CNavLocation location(m_state.m_currentLD);
            location.removeFirst(LD_HOUSE_NUMBER);
            m_criteriaLDs.append(location);
        }
        if (m_state.m_currentLD.containsId(LD_TOWN) && !isTownLast) {
            CNavLocation location(m_state.m_currentLD);
            location.removeFirst(LD_TOWN);
            m_criteriaLDs.append(location);
        }
        if (m_state.m_currentLD.containsId(LD_STREET_SECTION)) {
            CNavLocation location(m_state.m_currentLD);
            location.removeFirst(LD_STREET_SECTION);
            m_criteriaLDs.append(location);
        }
        if (m_state.m_currentLD.containsId(LD_ZIP_CODE)) {
            CNavLocation location(m_state.m_currentLD);
            location.removeFirst(LD_ZIP_CODE);
            m_criteriaLDs.append(location);
        }
        m_criteriaRequestCount = m_criteriaLDs.count();
        requestNextSelectionCriteria();
    }
}

static inline int isStreetCriterion(int criterion) { return criterion == LD_STREET || criterion == LD_JUNCTION || criterion == LD_HOUSE_NUMBER || criterion == LD_DETAIL; }
void CGNavAppLISM::setCurrentLD(const CNavLocation &ld, const int &isCriteriaUpdated, const int &isValueListRequested)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_SET_CURRENT_LD, s_Could_not_process_LI_SetCurrentLD_Busy_at_the_mo)
    CNavLocation location(ld);
    removeEmptyPosition(location);
    if (isCompleteLD(location)) {
        m_isInitial = 0;
        beginOperation(LI_SET_CURRENT_LD);
        if (location == m_state.m_currentLD && !m_state.m_isSpellerActive) {
            endOperation(0);
            return;
        }
        NAV_UPDATE(m_state.m_currentLD, location, onCurrentLDChanged)
        NAV_UPDATE(m_state.m_isDetailAvailable, 0, onDetailAvailableChanged)
        NAV_UPDATE(m_state.m_isNavigable, 0, onNavigableChanged)
        NAV_UPDATE(m_state.m_isExtendableByStreet, 0, onExtendableByStreetChanged)
        NAV_UPDATE(m_state.m_isExtendableByTown, 0, onExtendableByTownChanged)
        clearSpeller();
        if (location.size() > 0) {
            if (isValueListRequested)
                requestSelectionCriteria();
            if (location.containsId(LD_COUNTRY)) {
                CHBString abbreviation;
                if (!location.getCountryAbbreviation(abbreviation))
                    requestCountryAbbreviation();
            }
            if (location.containsId(LD_COUNTRY_SET)) {
                CHBString abbreviation;
                if (!location.getCountrySetAbbreviation(abbreviation))
                    requestCountrySetAbbreviation();
            }
            if (isCriteriaUpdated)
                requestValueList(CHBString(), 1, 1);
            checkDone();
            return;
        }
        m_state.m_criteria.resize(0, 0);
        m_state.m_criteria.append(LD_COUNTRY_SET);
        m_state.m_criteria.append(LD_COUNTRY);
        m_app->onSelectionCriteriaChanged(m_state.m_criteria);
        checkDone();
        return;
    }
    if (!m_state.m_isBusy) {
        LI_RESULT(LI_SET_CURRENT_LD, 1)
    }
}

void CGNavAppLISM::startSpeller(const int &criterion, const CHBString &input, const int &isZipCodeIgnored, const int &isTownIgnored, const int &isStreetIgnored, const int &isForced)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_START_SPELLER, s_Could_not_process_LI_StartSpeller_Busy_at_the_mo)
    if (isForced || !m_isCriteriaChecked || (hasCriterion(criterion, m_state.m_criteria) && (criterion != LD_STREET || (isTownIgnored && m_state.m_isStreetInCountry) || (!isTownIgnored && isCityLD(m_state.m_currentLD) && m_state.m_isStreetInCity) || (!isTownIgnored && !isCityLD(m_state.m_currentLD))))) {
        beginOperation(LI_START_SPELLER);
        NAV_UPDATE(m_state.m_isSpellerActive, 1, onSpellerActiveChanged)
        NAV_UPDATE(m_state.m_isMultiCriteria, 0, onMultiCriteriaChanged)
        NAV_UPDATE(m_state.m_isAmbiguous, 0, onAmbiguousChanged)
        NAV_UPDATE(m_state.m_criterion, criterion, onSpellerCriterionChanged)
        m_state.m_undoStack.clear();
        CNavLocation location;
        createSpellerLD(criterion, input, isZipCodeIgnored, isTownIgnored, isStreetIgnored, isForced, location);
        m_state.m_spellerLD = location;
        m_state.m_input = input;
        spell(1);
        if (criterion == LD_HOUSE_NUMBER && m_isHouseNumberRangeUsed)
            requestHouseNumberRange();
    } else {
        LI_RESULT(LI_START_SPELLER, 1)
    }
}

void CGNavAppLISM::startMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &input, const int &isZipCodeIgnored, const int &isTownIgnored, const int &isStreetIgnored, const int &hasValueList, const int &isForced)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_START_MULTI_CRITERIA_SPELLER, s_Could_not_process_LI_StartMultiCriteriaSpeller_B)
    if ((isForced || !m_isCriteriaChecked || (hasCriterion(criterion1, m_state.m_criteria) && hasCriterion(criterion2, m_state.m_criteria))) && criterion1 != criterion2) {
        beginOperation(LI_START_SPELLER);
        NAV_UPDATE(m_state.m_isSpellerActive, 1, onSpellerActiveChanged)
        NAV_UPDATE(m_state.m_isMultiCriteria, 1, onMultiCriteriaChanged)
        NAV_UPDATE(m_state.m_isAmbiguous, 1, onAmbiguousChanged)
        NAV_UPDATE(m_state.m_criterion1, criterion1, onFirstCriterionChanged)
        NAV_UPDATE(m_state.m_criterion2, criterion2, onSecondCriterionChanged)
        m_state.m_undoStack.clear();
        {
            CNavLocation location;
            createSpellerLD(criterion1, input, isZipCodeIgnored, isTownIgnored, isStreetIgnored, isForced, location);
            m_state.m_multiCriteriaLD1 = location;
            TRACE_DEBUG((s_mMultiCriteriaLD1, m_state.m_multiCriteriaLD1.toString().c_str()));
        }
        {
            CNavLocation location;
            createSpellerLD(criterion2, input, isZipCodeIgnored, isTownIgnored, isStreetIgnored, isForced, location);
            m_state.m_multiCriteriaLD2 = location;
            TRACE_DEBUG((s_mMultiCriteriaLD2, m_state.m_multiCriteriaLD2.toString().c_str()));
        }
        m_state.m_input = s_format__;
        m_state.m_hasValueList = hasValueList;
        requestSpellerData(1);
        return;
    }
    LI_RESULT(LI_START_MULTI_CRITERIA_SPELLER, 1)
}

#define LI_UPDATE(member, value, notify) \
    if (isChanged(member, value)) { \
        (member) = (value); \
        m_app->notify(value); \
    }

static inline int isChanged(const CHBString &member, const CHBString &value) { return (member == value) ^ 1; }
static inline int isChanged(const CNavHouseNumberRange &member, const CNavHouseNumberRange &value) { return (member == value) ^ 1; }

void CGNavAppLISM::clearSpeller()
{
    m_state.m_spellerLD.clear();
    m_state.m_multiCriteriaLD1.clear();
    m_state.m_multiCriteriaLD2.clear();
    m_state.m_undoStack.clear();
    NAV_UPDATE(m_state.m_isSpellerActive, 0, onSpellerActiveChanged)
    LI_UPDATE(m_state.m_shownInput, s_format__, onInputChanged)
    NAV_UPDATE(m_state.m_criterion, 0, onSpellerCriterionChanged)
    NAV_UPDATE(m_state.m_isFullMatch, 0, onFullMatchChanged)
    NAV_UPDATE(m_state.m_isUndoAvailable, 0, onUndoAvailableChanged)
    LI_UPDATE(m_state.m_shownCharacters, s_format__, onValidCharactersChanged)
    CNavValueList values;
    NAV_UPDATE(m_state.m_values, values, onValueListChanged)
    NAV_UPDATE(m_state.m_valueCount, 0, onValueCountChanged)
    NAV_UPDATE(m_state.m_criterion1, 0, onFirstCriterionChanged)
    NAV_UPDATE(m_state.m_criterion2, 0, onSecondCriterionChanged)
    NAV_UPDATE(m_state.m_isMultiCriteria, 0, onMultiCriteriaChanged)
    NAV_UPDATE(m_state.m_isAmbiguous, 0, onAmbiguousChanged)
    LI_UPDATE(m_state.m_houseNumberRange, CNavHouseNumberRange(), onHouseNumberRangeChanged)
}

void CGNavAppLISM::checkDone()
{
    if (m_isAbbreviationPending || m_isSetAbbreviationPending || m_isCriteriaPending || m_isSpellerDataPending || m_isValueListPending || m_isValueCountPending || m_isZipCodePending || m_isDetailsPending || m_isStreetNamePending || !m_state.m_isBusy)
        return;
    if (m_result) {
        m_state.m_spellerLD = m_savedState.m_spellerLD;
        m_state.m_undoStack = m_savedState.m_undoStack;
        m_state.m_validCharacters = m_savedState.m_validCharacters;
        m_state.m_input = m_savedState.m_input;
        NAV_UPDATE(m_state.m_criteria, m_savedState.m_criteria, onSelectionCriteriaChanged)
        NAV_UPDATE(m_state.m_currentLD, m_savedState.m_currentLD, onCurrentLDChanged)
        NAV_UPDATE(m_state.m_isStreetInCountry, m_savedState.m_isStreetInCountry, onStreetInCountryChanged)
        NAV_UPDATE(m_state.m_isStreetInCity, m_savedState.m_isStreetInCity, onStreetInCityChanged)
        NAV_UPDATE(m_state.m_isNavigable, m_savedState.m_isNavigable, onNavigableChanged)
        NAV_UPDATE(m_state.m_isExtendableByStreet, m_savedState.m_isExtendableByStreet, onExtendableByStreetChanged)
        NAV_UPDATE(m_state.m_isExtendableByTown, m_savedState.m_isExtendableByTown, onExtendableByTownChanged)
        NAV_UPDATE(m_state.m_isDetailAvailable, m_savedState.m_isDetailAvailable, onDetailAvailableChanged)
        NAV_UPDATE(m_state.m_shownInput, m_savedState.m_shownInput, onInputChanged)
        NAV_UPDATE(m_state.m_criterion, m_savedState.m_criterion, onSpellerCriterionChanged)
        NAV_UPDATE(m_state.m_isFullMatch, m_savedState.m_isFullMatch, onFullMatchChanged)
        NAV_UPDATE(m_state.m_isSpellerActive, m_savedState.m_isSpellerActive, onSpellerActiveChanged)
        NAV_UPDATE(m_state.m_isUndoAvailable, m_savedState.m_isUndoAvailable, onUndoAvailableChanged)
        NAV_UPDATE(m_state.m_values, m_savedState.m_values, onValueListChanged)
        NAV_UPDATE(m_state.m_shownCharacters, m_savedState.m_shownCharacters, onValidCharactersChanged)
        NAV_UPDATE(m_state.m_valueCount, m_savedState.m_valueCount, onValueCountChanged)
        NAV_UPDATE(m_state.m_criterion1, m_savedState.m_criterion1, onFirstCriterionChanged)
        NAV_UPDATE(m_state.m_criterion2, m_savedState.m_criterion2, onSecondCriterionChanged)
        NAV_UPDATE(m_state.m_isMultiCriteria, m_savedState.m_isMultiCriteria, onMultiCriteriaChanged)
        NAV_UPDATE(m_state.m_isAmbiguous, m_savedState.m_isAmbiguous, onAmbiguousChanged)
        NAV_UPDATE(m_state.m_houseNumberRange, m_savedState.m_houseNumberRange, onHouseNumberRangeChanged)
        m_state.m_hasValueList = m_savedState.m_hasValueList;
    } else if (m_operation == LI_SET_INPUT && m_isInputSelected) {
        m_isInputSelected = 0;
        if (selectFirstItem())
            return;
    }
    endOperation(m_result);
    m_result = 0;
}

int CGNavAppLISM::selectFirstItem()
{
    if (m_state.m_isSpellerActive && m_state.m_values.count() > 0 && m_state.m_isFullMatch) {
        NAV_UPDATE(m_state.m_isDetailAvailable, m_state.m_values[0].hasDetail(), onDetailAvailableChanged)
        NAV_UPDATE(m_state.m_isNavigable, m_state.m_values[0].isNavigable(), onNavigableChanged)
        lastEntry(m_state.m_spellerLD).setName(m_state.m_input);
        NAV_UPDATE(m_state.m_currentLD, m_state.m_spellerLD, onCurrentLDChanged)
        if (m_state.m_criterion == LD_COUNTRY)
            requestCountryAbbreviation();
        if (m_state.m_criterion == LD_COUNTRY_SET)
            requestCountrySetAbbreviation();
        int isZipCode = 0;
        if (m_isZipCodeExpanded && m_state.m_criterion == LD_ZIP_CODE) {
            expandZipCode();
            isZipCode = 1;
        } else {
            NAV_UPDATE(m_state.m_isExtendableByTown, 0, onExtendableByTownChanged)
            NAV_UPDATE(m_state.m_isExtendableByStreet, 0, onExtendableByStreetChanged)
        }
        if (m_isStreetNameExpanded && isStreetCriterion(m_state.m_criterion) && !m_state.m_currentLD.containsId(LD_TOWN))
            requestExpandStreetName();
        else if (!isZipCode)
            requestSelectionCriteria();
        clearSpeller();
        checkDone();
        return 1;
    }
    return 0;
}

void CGNavAppLISM::selectListItem(int index)
{
    CHBTrace trace(&s_trace);
    LI_CHECK_BUSY(LI_SELECT_LIST_ITEM, s_Could_not_process_LI_SP_SelectListItem_Busy_at_t)
    if (m_state.m_isSpellerActive && (!m_state.m_isAmbiguous || m_state.m_hasValueList) && m_state.m_values.count() > index) {
        beginOperation(LI_SELECT_LIST_ITEM);
        NAV_UPDATE(m_state.m_isDetailAvailable, m_state.m_values[index].hasDetail(), onDetailAvailableChanged)
        NAV_UPDATE(m_state.m_isNavigable, m_state.m_values[index].isNavigable(), onNavigableChanged)
        if (m_state.m_isAmbiguous && m_state.m_hasValueList) {
            TRACE_DEBUG((s_Set_mSpellerLD_to_mMultiCriteriaLD1));
            m_state.m_spellerLD = m_state.m_multiCriteriaLD1;
        }
        const CNavValueListEntry &item = m_state.m_values[index];
        lastEntry(m_state.m_spellerLD).setName(item.getText());
        NAV_UPDATE(m_state.m_currentLD, m_state.m_spellerLD, onCurrentLDChanged)
        if (m_state.m_criterion == LD_COUNTRY)
            requestCountryAbbreviation();
        if (m_state.m_criterion == LD_COUNTRY_SET)
            requestCountrySetAbbreviation();
        int isZipCode = 0;
        if (m_isZipCodeExpanded && m_state.m_criterion == LD_ZIP_CODE) {
            expandZipCode();
            isZipCode = 1;
        } else {
            NAV_UPDATE(m_state.m_isExtendableByTown, 0, onExtendableByTownChanged)
            NAV_UPDATE(m_state.m_isExtendableByStreet, 0, onExtendableByStreetChanged)
        }
        if (m_isStreetNameExpanded && isStreetCriterion(m_state.m_criterion) && !m_state.m_currentLD.containsId(LD_TOWN))
            requestExpandStreetName();
        else if (!isZipCode)
            requestSelectionCriteria();
        clearSpeller();
        checkDone();
    } else {
        LI_RESULT(LI_SELECT_LIST_ITEM, 1)
    }
}

void CGNavAppLISM::createSpellerLD(const int &criterion, const CHBString &input, int isZipCodeIgnored, int isTownIgnored, int isStreetIgnored, const int &isForced, CNavLocation &location)
{
    CHBTrace trace(&s_trace);
    location = m_state.m_currentLD;
    CNavLocation town;
    CNavLocation zipCode;
    CNavLocation street;
    CNavLocation junction;
    CNavLocation houseNumber;
    int isCountry = criterion == LD_COUNTRY || criterion == LD_COUNTRY_SET;
    if (isCountry) {
        isStreetIgnored = isTownIgnored = isZipCodeIgnored = 1;
    }
    if (criterion == LD_STREET)
        location.removeDetails(LD_STREET_SECTION);
    if (isZipCodeIgnored) {
        if ((criterion == LD_TOWN || criterion == LD_STREET) && location.containsId(LD_ZIP_CODE))
            location.removeDetails(LD_ZIP_CODE);
    } else {
        location.extract(LD_ZIP_CODE, zipCode);
    }
    if (isTownIgnored) {
        if (criterion == LD_STREET && location.containsId(LD_TOWN))
            location.removeDetails(LD_TOWN);
    } else {
        location.extract(LD_TOWN, town);
    }
    if (isStreetIgnored) {
        int isAreaChanged = criterion == LD_ZIP_CODE || criterion == LD_TOWN;
        if (isAreaChanged && location.containsId(LD_STREET)) {
            location.removeDetails(LD_STREET);
            location.removeDetails(LD_JUNCTION);
        }
    } else {
        location.extract(LD_STREET, street);
        location.extract(LD_JUNCTION, junction);
        location.extract(LD_HOUSE_NUMBER, houseNumber);
    }
    if (criterion == LD_DETAIL && m_state.m_isDetailAvailable) {
        location.set(LD_DETAIL, input);
    } else {
        location = withCriterion(location, criterion, input);
        if (!isZipCodeIgnored && zipCode.size() > 0 && !location.containsId(LD_ZIP_CODE)) {
            TRACE_DEBUG((s_zipCode, zipCode.toString().c_str()));
            for (int i = 0; i < zipCode.size(); i++)
                location.append(location.size() - 1, zipCode.entry(i));
        }
        if (!isTownIgnored && town.size() > 0 && !location.containsId(LD_TOWN)) {
            TRACE_DEBUG((s_town, town.toString().c_str()));
            for (int i = 0; i < town.size(); i++)
                location.append(location.size() - 1, town.entry(i));
        }
        if (!isStreetIgnored && street.size() > 0 && !location.containsId(LD_STREET)) {
            TRACE_DEBUG((s_street, street.toString().c_str()));
            int i;
            for (i = 0; i < street.size(); i++)
                location.append(location.size() - 1, street.entry(i));
            TRACE_DEBUG((s_junction, junction.toString().c_str()));
            for (i = 0; i < junction.size(); i++)
                location.append(location.size() - 1, junction.entry(i));
            TRACE_DEBUG((s_housenumber, houseNumber.toString().c_str()));
            for (i = 0; i < houseNumber.size(); i++)
                location.append(location.size() - 1, houseNumber.entry(i));
        }
    }
}

void CGNavAppLISM::requestValues(const CHBString &text, int direction, int count)
{
    CHBTrace trace(&s_trace);
    CNavLocation location;
    int criterion = m_state.m_criterion;
    m_isValueListPending = 1;
    if (m_state.m_isSpellerActive) {
        if (m_state.m_isMultiCriteria && m_state.m_isAmbiguous && m_state.m_hasValueList) {
            TRACE_DEBUG((s_retrieve_value_list_for_ambiguous_multi_criteria, m_state.m_criterion1));
            location = m_state.m_multiCriteriaLD1;
            criterion = m_state.m_criterion1;
            if (!text.isEmpty())
                lastEntry(location).setName(text);
        } else {
            location = m_state.m_spellerLD;
            if (!text.isEmpty())
                lastEntry(location).setName(text);
        }
    } else {
        location = m_state.m_currentLD;
    }
    TRACE_DEBUG((s_requestValueList_ld, location.toString().c_str()));
    if (m_isListNarrowed) {
        if (criterion != LD_HOUSE_NUMBER) {
            if (!m_state.m_input.isEmpty())
                location.set(LD_SPELLER_INPUT, m_state.m_input);
        }
    }
    int size = count;
    m_app->navDevCtrl()->requestLI_GetValueList(this, location, direction, 0, m_state.m_criterion == LD_COUNTRY_SET || m_state.m_criterion == LD_COUNTRY, 0, s_format__, count ? size : 20);
    m_valueListRequestCount++;
}
