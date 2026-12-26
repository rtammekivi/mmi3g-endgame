/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV18CGNavAppPoiInputSM=0x093f7c9c _ZTV18CGNavPoiInputState=0x093f7c8c _ZN10CGNavAppSMC2EP12CGNavAppBase=0x08150b8c _ZN10CGNavAppSMD2Ev=0x08150ba4 _ZN22CGNavPoiInputInterfaceC2Ev=0x0813ed48 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListC1ERKS_=0x08140af0 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN18CGNavAppPoiInputSMC2EP12CGNavAppBaseiiiiiRK9CHBStringi=0x08141738 _ZN18CGNavAppPoiInputSMC1EP12CGNavAppBaseiiiiiRK9CHBStringi=0x0814194c _ZN18CGNavPoiInputStateC1Ev=0x081416a0 _ZN18CGNavPoiInputStateD1Ev=0x0813fdd4 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CGNavAppPoiInputSM.h"
#include "CMostProperty.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db10");
extern const char s_Type_t_2[] __asm__("s_093f7f34");
extern const char s_Category_t_20[] __asm__("s_093f7f3c");
extern const char s_format[] __asm__("s_093f7f4c");
extern const char s_Geopos_t_16[] __asm__("s_093f7f50");
extern const char s_t[] __asm__("s_093f7f70");
extern const char s_t_[] __asm__("s_093f7f78");
extern const char s_Entering_internalSelectInput_refine[] __asm__("s_093f7fbc");
extern const char s_Could_not_process_POI_RequestValueListByIndex_Is[] __asm__("s_093f7fe8");
extern const char s_Could_not_process_POI_GetDetails_IsBusy_at_the_m[] __asm__("s_093f802c");
extern const char s_Could_not_process_POI_UndoCharacter_IsBusy_at_th[] __asm__("s_093f8064");
extern const char s_CGNavAppPOISM_created_mNarrowList_mEnableValueCo[] __asm__("s_093f898c");
extern const char s_Entering_quitSpeller[] __asm__("s_093f89e0");
extern const char s_Received_error_restoring_original_attributes[] __asm__("s_093f89f8");
extern const char s_Selecting_single_list_item_automatically[] __asm__("s_093f8a28");
extern const char s_format_[] __asm__("s_093f8a54");
extern const char s_t__[] __asm__("s_093f8a58");
extern const char s_Request_completed[] __asm__("s_093f8a5c");
extern const char s_Could_not_process_POI_SetInput_IsBusy_at_the_mom[] __asm__("s_093f8a70");
extern const char s_Could_not_process_POI_SelectListItem_IsBusy_at_t[] __asm__("s_093f8aa8");
extern const char s_Could_not_process_POI_DeleteAllCharacters_IsBusy[] __asm__("s_093f8ae4");
extern const char s_radius[] __asm__("s_093f8b24");
extern const char s_Could_not_process_POI_EnterBySurrounding_IsBusy[] __asm__("s_093f8b30");
extern const char s_r[] __asm__("s_093f8b70");
extern const char s_1[] __asm__("s_093f8b78");
extern const char s_Could_not_process_POI_EnterByRoute_IsBusy_at_the[] __asm__("s_093f8b7c");
extern const char s_format__[] __asm__("s_093f8bb8");
extern const char s_3000[] __asm__("s_093f8bbc");
extern const char s_10000[] __asm__("s_093f8bc4");
extern const char s_Could_not_process_POI_EnterByPhonenumber_IsBusy[] __asm__("s_093f8bcc");
extern const char s_PhoneNumber_t_9[] __asm__("s_093f8c0c");
extern const char s_Could_not_process_POI_EnterByName_IsBusy_at_the[] __asm__("s_093f8c1c");
extern const char s_Could_not_process_POI_EnterByLD_IsBusy_at_the_mo[] __asm__("s_093f8c54");
extern const char s_Could_not_process_POI_EnterByGeoIndex_IsBusy_at[] __asm__("s_093f8c8c");
extern const char s_Could_not_process_POI_Enter_IsBusy_at_the_moment[] __asm__("s_093f8cc8");
extern const char s_Could_not_process_POI_RestoreState_IsBusy_at_the[] __asm__("s_093f8cfc");
extern const char s_updateValidCharacters_validCharacters_isFullMatc[] __asm__("s_093f8d38");

#define POI_CHECK_BUSY(operation, text) \
    if (m_state.m_isBusy) { \
        trace.warning(text); \
        m_app->onPoiResult(operation, 1); \
        return; \
    } \
    m_operation = operation;

#define POI_UPDATE_TEXT(member, value, notify) \
    if (isChanged(member, value)) { \
        (member) = (value); \
        m_app->notify(value); \
    }

static inline int isChanged(const CHBString &member, const CHBString &value) { return (member == value) ^ 1; }
static inline CNavLocationEntry &lastEntry(CNavLocation &location) { return location.entry(location.size() - 1); }

static inline void setLastName(CNavLocation &location, const CHBString &name) { location.entry(location.size() - 1).setName(name); }

static inline void addEmptyEntry(CNavLocation &location)
{
    if (lastEntry(location).getCriterion() == NAV_LD_CRITERION)
        location.addValue(CHBString());
    else
        location.addCriterion(CHBString());
}

CGNavPoiInputState::CGNavPoiInputState()
    : m_isBusy(0), m_criterion(0), m_isActive(0), m_isFullMatch(0), m_isSpellable(0), m_isUndoAvailable(0), m_isValidDestination(0), m_mode(0), m_sortOrder(1), m_valueCount(0)
{
}

CGNavPoiInputState &CGNavPoiInputState::operator=(const CGNavPoiInputState &other)
{
    m_undoStack = other.m_undoStack;
    m_validCharacters = other.m_validCharacters;
    m_input = other.m_input;
    m_isBusy = other.m_isBusy;
    m_currentLD = other.m_currentLD;
    m_shownInput = other.m_shownInput;
    m_criterion = other.m_criterion;
    m_selectedLD = other.m_selectedLD;
    m_selectedDetails = other.m_selectedDetails;
    m_isActive = other.m_isActive;
    m_isFullMatch = other.m_isFullMatch;
    m_isSpellable = other.m_isSpellable;
    m_isUndoAvailable = other.m_isUndoAvailable;
    m_isValidDestination = other.m_isValidDestination;
    m_mode = other.m_mode;
    m_sortOrder = other.m_sortOrder;
    m_shownCharacters = other.m_shownCharacters;
    m_values = other.m_values;
    m_valueCount = other.m_valueCount;
    return *this;
}

CGNavAppPoiInputSM::CGNavAppPoiInputSM(CGNavAppBase *app, int isListNarrowed, int isValueCountUsed, int isNameRotated, int isListItemAutoSelected, int isCategoryUsed, const CHBString &wildcard, int pageSize)
    : CGNavAppSM(app), m_isListNarrowed(isListNarrowed), m_isValueCountUsed(isValueCountUsed), m_isNameRotated(isNameRotated), m_operation(0), m_isSpellerDataPending(0), m_isValueListPending(0), m_isValueCountPending(0), m_isDetailsPending(0), m_isListItemSelected(0), m_result(0), m_isInputSelected(0), m_isInputRefined(0), m_isListItemAutoSelected(isListItemAutoSelected), m_isCategoryUsed(isCategoryUsed), m_isNameSearch(0), m_wildcard(wildcard), m_pageSize(pageSize), m_valueListRequestCount(0), m_direction(0)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_CGNavAppPOISM_created_mNarrowList_mEnableValueCo, m_isListNarrowed, m_isValueCountUsed, m_isNameRotated));
    m_app->onPoiBusyChanged(m_state.m_isBusy);
    m_app->onPoiInputChanged(m_state.m_shownInput);
    m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
    m_app->onPoiCriterionChanged(m_state.m_criterion);
    m_app->onPoiSelectedLDChanged(m_state.m_selectedLD);
    m_app->onPoiActiveChanged(m_state.m_isActive);
    m_app->onPoiFullMatchChanged(m_state.m_isFullMatch);
    m_app->onPoiSpellableChanged(m_state.m_isSpellable);
    m_app->onPoiUndoAvailableChanged(m_state.m_isUndoAvailable);
    m_app->onPoiValidDestinationChanged(m_state.m_isValidDestination);
    m_app->onPoiModeChanged(m_state.m_mode);
    m_app->setPoiSortOrder(m_state.m_sortOrder);
    m_app->onPoiValidCharactersChanged(m_state.m_shownCharacters);
    m_app->onPoiValueListChanged(m_state.m_values);
    m_app->onPoiValueCountChanged(m_state.m_valueCount);
}

int CGNavAppPoiInputSM::selectCurrentInput(int isRefined)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Entering_internalSelectInput_refine, isRefined));
    if (m_state.m_isActive && m_state.m_values.count() > 0) {
        NAV_UPDATE(m_state.m_isValidDestination, m_state.m_values[0].isNavigable(), onPoiValidDestinationChanged)
        if (m_state.m_values[0].m_criterion > 0) {
            CHBString suffix;
            suffix.format(s_t, m_state.m_values[0].m_criterion);
            setLastName(m_state.m_currentLD, m_state.m_values[0].getText() + suffix);
        } else if (m_state.m_values[0].m_hasId) {
            CHBString suffix;
            suffix.format(s_t_, m_state.m_values[0].m_id);
            setLastName(m_state.m_currentLD, m_state.m_values[0].getText() + suffix);
        } else {
            setLastName(m_state.m_currentLD, m_state.m_values[0].getText());
        }
        if (!m_state.m_isValidDestination || (isRefined && m_state.m_values[0].hasDetail())) {
            m_state.m_input = s_format;
            addEmptyEntry(m_state.m_currentLD);
            spell();
        } else {
            m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
            requestDetails(m_state.m_currentLD);
            quitSpeller();
            checkDone();
        }
        return 1;
    }
    return 0;
}

void CGNavAppPoiInputSM::requestValueListByIndex(unsigned index, int direction, int isInputUsed)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_REQUEST_VALUE_LIST_BY_INDEX, s_Could_not_process_POI_RequestValueListByIndex_Is)
    if (m_state.m_isActive) {
        if (isInputUsed) {
            beginOperation(POI_REQUEST_VALUE_LIST_BY_INDEX);
            requestFirstValueList(m_state.m_input, direction);
        } else if (index < m_state.m_values.count()) {
            beginOperation(POI_REQUEST_VALUE_LIST_BY_INDEX);
            CHBString text(m_state.m_values[index].getText());
            if (m_state.m_values[index].m_hasId) {
                CHBString suffix;
                suffix.format(s_t_, m_state.m_values[index].m_id);
                text = text + suffix;
            } else if (m_state.m_values[index].m_criterion > 0) {
                CHBString suffix;
                suffix.format(s_t, m_state.m_values[index].m_criterion);
                text = text + suffix;
            }
            requestFirstValueList(text, direction);
        } else {
            m_app->onPoiResult(POI_REQUEST_VALUE_LIST_BY_INDEX, 1);
        }
    } else {
        m_app->onPoiResult(POI_REQUEST_VALUE_LIST_BY_INDEX, 1);
    }
}

void CGNavAppPoiInputSM::getDetails(int index)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_GET_DETAILS, s_Could_not_process_POI_GetDetails_IsBusy_at_the_m)
    if (m_state.m_isActive && m_state.m_values.count() > index && m_state.m_values[index].isNavigable()) {
        beginOperation(POI_GET_DETAILS);
        CNavLocation location(m_state.m_currentLD);
        if (m_state.m_values[index].m_criterion > 0) {
            CHBString suffix;
            suffix.format(s_t, m_state.m_values[index].m_criterion);
            setLastName(location, m_state.m_values[index].getText() + suffix);
        } else if (m_state.m_values[index].m_hasId) {
            CHBString suffix;
            suffix.format(s_t_, m_state.m_values[index].m_id);
            setLastName(location, m_state.m_values[index].getText() + suffix);
        } else {
            setLastName(location, m_state.m_values[index].getText());
        }
        requestDetails(location);
    } else {
        NAV_UPDATE(m_state.m_isBusy, 0, onPoiBusyChanged)
        m_app->onPoiDetails(1, CNavLocationDetails());
    }
}

void CGNavAppPoiInputSM::undoCharacter()
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_UNDO_CHARACTER, s_Could_not_process_POI_UndoCharacter_IsBusy_at_th)
    if (m_state.m_isActive && m_state.m_undoStack.count() > 1 && m_state.m_isSpellable) {
        beginOperation(POI_UNDO_CHARACTER);
        m_state.m_input = m_state.m_undoStack.at(m_state.m_undoStack.count() - 2);
        m_state.m_undoStack.remove(m_state.m_undoStack.count() - 1, m_state.m_undoStack.count() - 1);
        m_state.m_undoStack.remove(m_state.m_undoStack.count() - 1, m_state.m_undoStack.count() - 1);
        spell();
    } else {
        m_app->onPoiResult(POI_UNDO_CHARACTER, 1);
    }
}

void CGNavAppPoiInputSM::quitSpeller()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Entering_quitSpeller));
    POI_UPDATE_TEXT(m_state.m_shownInput, s_format, onPoiInputChanged)
    NAV_UPDATE(m_state.m_criterion, 0, onPoiCriterionChanged)
    NAV_UPDATE(m_state.m_isActive, 0, onPoiActiveChanged)
    NAV_UPDATE(m_state.m_isSpellable, 0, onPoiSpellableChanged)
    NAV_UPDATE(m_state.m_isFullMatch, 0, onPoiFullMatchChanged)
    NAV_UPDATE(m_state.m_isUndoAvailable, 0, onPoiUndoAvailableChanged)
    NAV_UPDATE(m_state.m_mode, 0, onPoiModeChanged)
    POI_UPDATE_TEXT(m_state.m_shownCharacters, s_format, onPoiValidCharactersChanged)
    CNavValueList values;
    NAV_UPDATE(m_state.m_values, values, onPoiValueListChanged)
    NAV_UPDATE(m_state.m_valueCount, 0, onPoiValueCountChanged)
}

void CGNavAppPoiInputSM::saveState(int isSaved)
{
    CHBTrace trace(&s_trace);
    CMostPayload stream;
    if (isSaved)
        stream << m_savedState;
    else
        stream << m_state;
    m_app->onPoiStateSaved(stream);
}

void CGNavAppPoiInputSM::checkDone()
{
    CHBTrace trace(&s_trace);
    if (!m_isSpellerDataPending && !m_isValueListPending && !m_isValueCountPending && !m_isDetailsPending && m_state.m_isBusy) {
        if (m_result) {
            TRACE_DEBUG((s_Received_error_restoring_original_attributes));
            m_isNameSearch = 0;
            m_state.m_undoStack = m_savedState.m_undoStack;
            m_state.m_validCharacters = m_savedState.m_validCharacters;
            m_state.m_input = m_savedState.m_input;
        NAV_UPDATE(m_state.m_shownInput, m_savedState.m_shownInput, onPoiInputChanged)
        NAV_UPDATE(m_state.m_criterion, m_savedState.m_criterion, onPoiCriterionChanged)
        NAV_UPDATE(m_state.m_currentLD, m_savedState.m_currentLD, onPoiCurrentLDChanged)
        NAV_UPDATE(m_state.m_selectedLD, m_savedState.m_selectedLD, onPoiSelectedLDChanged)
        NAV_UPDATE(m_state.m_selectedDetails, m_savedState.m_selectedDetails, onPoiSelectedDetailsChanged)
        NAV_UPDATE(m_state.m_mode, m_savedState.m_mode, onPoiModeChanged)
        NAV_UPDATE(m_state.m_isValidDestination, m_savedState.m_isValidDestination, onPoiValidDestinationChanged)
        NAV_UPDATE(m_state.m_isFullMatch, m_savedState.m_isFullMatch, onPoiFullMatchChanged)
        NAV_UPDATE(m_state.m_isActive, m_savedState.m_isActive, onPoiActiveChanged)
        NAV_UPDATE(m_state.m_isUndoAvailable, m_savedState.m_isUndoAvailable, onPoiUndoAvailableChanged)
        NAV_UPDATE(m_state.m_isSpellable, m_savedState.m_isSpellable, onPoiSpellableChanged)
        if (m_state.m_sortOrder != m_savedState.m_sortOrder) {
                m_state.m_sortOrder = m_savedState.m_sortOrder;
                m_app->setPoiSortOrder(m_savedState.m_sortOrder);
            }
            m_state.m_values = m_savedState.m_values;
            CNavValueList values(m_state.m_values);
            if (m_isNameRotated) {
                for (int i = 0; i < values.count(); i++)
                    rotateName(m_state.m_values[i].getText(), (CHBString &)values[i].getText());
            }
            m_app->onPoiValueListChanged(values);
            NAV_UPDATE(m_state.m_shownCharacters, m_savedState.m_shownCharacters, onPoiValidCharactersChanged)
            NAV_UPDATE(m_state.m_valueCount, m_savedState.m_valueCount, onPoiValueCountChanged)
        } else if (m_operation == POI_SET_INPUT && m_isInputSelected) {
            m_isInputSelected = 0;
            selectCurrentInput(m_isInputRefined);
            m_isInputRefined = 0;
            checkDone();
            return;
        } else if (m_isListItemSelected) {
            TRACE_DEBUG((s_Selecting_single_list_item_automatically));
            m_isListItemSelected = 0;
            if (m_state.m_values[0].m_criterion > 0) {
                CHBString count;
                count.format(s_format_, m_state.m_values[0].m_criterion);
                setCurrentName(m_state.m_values[0].getText() + CHBString(s_t__) + count);
            } else {
                setCurrentName(m_state.m_values[0].getText());
            }
            m_state.m_input = s_format;
            POI_UPDATE_TEXT(m_state.m_shownInput, s_format, onPoiInputChanged)
            addEmptyEntry(m_state.m_currentLD);
            m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
            spell();
            return;
        }
        TRACE_DEBUG((s_Request_completed));
        m_isNameSearch = 0;
        NAV_UPDATE(m_state.m_isBusy, 0, onPoiBusyChanged)
        if (m_operation == POI_GET_DETAILS) {
            CNavLocationDetails details(m_detailsLD, CHBString(s_format));
            details.setDetails(m_details);
            m_app->onPoiDetails(m_result, details);
        } else {
            m_app->onPoiResult(m_operation, m_result);
        }
        m_result = 0;
    }
}

void CGNavAppPoiInputSM::beginOperation(int operation)
{
    NAV_UPDATE(m_state.m_isBusy, 1, onPoiBusyChanged)
    m_savedState = m_state;
    m_operation = operation;
    m_result = 0;
}

void CGNavAppPoiInputSM::setInput(const CHBString &input, int isSelected, int isRefined)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_SET_INPUT, s_Could_not_process_POI_SetInput_IsBusy_at_the_mom)
    if (m_state.m_isActive) {
        beginOperation(POI_SET_INPUT);
        m_state.m_undoStack.clear();
        NAV_UPDATE(m_state.m_isUndoAvailable, 0, onPoiUndoAvailableChanged)
        m_state.m_input = input;
        spell();
        m_isInputSelected = isSelected;
        m_isInputRefined = isRefined;
    } else {
        m_app->onPoiResult(POI_SET_INPUT, !m_state.m_isActive);
    }
}

void CGNavAppPoiInputSM::selectListItem(int index, int isRefined)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_SELECT_LIST_ITEM, s_Could_not_process_POI_SelectListItem_IsBusy_at_t)
    if (m_state.m_isActive && m_state.m_values.count() > index) {
        beginOperation(POI_SELECT_LIST_ITEM);
        NAV_UPDATE(m_state.m_isValidDestination, m_state.m_values[index].isNavigable(), onPoiValidDestinationChanged)
        if (m_state.m_values[index].m_criterion > 0) {
            CHBString suffix;
            suffix.format(s_t, m_state.m_values[index].m_criterion);
            setLastName(m_state.m_currentLD, m_state.m_values[index].getText() + suffix);
        } else if (m_state.m_values[index].m_hasId) {
            CHBString suffix;
            suffix.format(s_t_, m_state.m_values[index].m_id);
            setLastName(m_state.m_currentLD, m_state.m_values[index].getText() + suffix);
        } else {
            setLastName(m_state.m_currentLD, m_state.m_values[index].getText());
        }
        m_state.m_undoStack.clear();
        NAV_UPDATE(m_state.m_isUndoAvailable, 0, onPoiUndoAvailableChanged)
        if (!m_state.m_isValidDestination || (isRefined && m_state.m_values[index].hasDetail())) {
            m_state.m_input = s_format;
            POI_UPDATE_TEXT(m_state.m_shownInput, s_format, onPoiInputChanged)
            addEmptyEntry(m_state.m_currentLD);
            m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
            spell();
        } else {
            m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
            requestDetails(m_state.m_currentLD);
            quitSpeller();
            checkDone();
        }
    } else {
        m_app->onPoiResult(POI_SELECT_LIST_ITEM, 1);
    }
}

void CGNavAppPoiInputSM::deleteAllCharacters()
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_DELETE_ALL_CHARACTERS, s_Could_not_process_POI_DeleteAllCharacters_IsBusy)
    if (m_state.m_isActive && m_state.m_isSpellable) {
        if (m_state.m_shownInput.length()) {
            beginOperation(POI_DELETE_ALL_CHARACTERS);
            NAV_UPDATE(m_state.m_isUndoAvailable, 0, onPoiUndoAvailableChanged)
            m_state.m_undoStack.clear();
            m_state.m_input = s_format;
            m_state.m_shownInput = s_format;
            spell();
        } else {
            m_app->onPoiResult(POI_DELETE_ALL_CHARACTERS, 0);
        }
    } else {
        m_app->onPoiResult(POI_DELETE_ALL_CHARACTERS, 1);
    }
}

void CGNavAppPoiInputSM::enterBySurrounding(const CNavGeoPos &position, const int &origin, const unsigned &radius, const CNavLocation &selection)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_radius, radius));
    CNavLocation location;
    switch (origin) {
    case POI_AT_POSITION:
        location.set(NAV_LD_GEO_POS, position);
        break;
    case POI_AT_VEHICLE: {
        CNavGeoPos vehicle;
        m_app->positionCtrl()->getPosition(vehicle);
        location.set(NAV_LD_GEO_POS, vehicle);
        break;
    }
    case POI_AT_NEXT_DESTINATION:
        if (m_app->guidanceCtrl()->isActive()) {
            const CNavRoute &route = m_app->guidanceCtrl()->getRoute();
            CNavGeoPos destination;
            if (route.at(0).m_details.getLocation().get(NAV_LD_GEO_POS, destination)) {
                location.set(NAV_LD_GEO_POS, destination);
            } else {
                m_app->onPoiResult(POI_ENTER_BY_SURROUNDING, 1);
                return;
            }
        } else {
            m_app->onPoiResult(POI_ENTER_BY_SURROUNDING, 1);
            return;
        }
        break;
    case POI_AT_FINAL_DESTINATION:
        if (m_app->guidanceCtrl()->isActive()) {
            const CNavRoute &route = m_app->guidanceCtrl()->getRoute();
            CNavGeoPos destination;
            if (route.at(route.size() - 1).m_details.getLocation().get(NAV_LD_GEO_POS, destination)) {
                location.set(NAV_LD_GEO_POS, destination);
            } else {
                m_app->onPoiResult(POI_ENTER_BY_SURROUNDING, 1);
                return;
            }
        } else {
            m_app->onPoiResult(POI_ENTER_BY_SURROUNDING, 1);
            return;
        }
        break;
    }
    POI_CHECK_BUSY(POI_ENTER_BY_SURROUNDING, s_Could_not_process_POI_EnterBySurrounding_IsBusy)
    beginOperation(POI_ENTER_BY_SURROUNDING);
    NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
    m_state.m_undoStack.clear();
    CNavLocation current(location);
    if (radius > 9) {
        CHBString text;
        text.format(s_format_, radius / 10);
        trace.info(s_r, text.c_str());
        current.set(NAV_LD_RADIUS, text);
    } else if (radius) {
        current.set(NAV_LD_RADIUS, CHBString(s_1));
    }
    if (selection.size() > 0) {
        current.append(selection);
        addEmptyEntry(current);
    } else {
        if (m_isCategoryUsed)
            current.addCriterion(CHBString(s_Category_t_20));
        else
            current.addCriterion(CHBString(s_Type_t_2));
        current.addValue(CHBString());
    }
    m_state.m_currentLD = current;
    m_state.m_input = s_format;
    m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
    {
        CNavLocation selected;
        NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
        CNavLocationDetails details;
        NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
    }
    NAV_UPDATE(m_state.m_mode, POI_MODE_SURROUNDING, onPoiModeChanged)
    spell();
}

void CGNavAppPoiInputSM::enterByRoute(const unsigned &corridor, const unsigned &radius, const CNavLocation &selection, const int &isPoiPosition)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_ENTER_BY_ROUTE, s_Could_not_process_POI_EnterByRoute_IsBusy_at_the)
    if (m_app->guidanceCtrl()->isActive()) {
        beginOperation(POI_ENTER_BY_ROUTE);
        NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
        m_state.m_undoStack.clear();
        CNavLocation location;
        if (corridor) {
            CHBString text;
            text.format(s_format__, corridor / 10);
            location.set(198, text);
        } else {
            location.set(198, CHBString(s_3000));
        }
        if (radius) {
            CHBString text;
            text.format(s_format__, radius / 10);
            location.set(NAV_LD_RADIUS, text);
        } else {
            location.set(NAV_LD_RADIUS, CHBString(s_10000));
        }
        CNavGeoPos position;
        m_app->positionCtrl()->getPosition(position);
        location.set(isPoiPosition ? NAV_LD_POI_GEO_POS : NAV_LD_GEO_POS, position);
        if (selection.isEmpty()) {
            if (m_isCategoryUsed)
                location.addCriterion(CHBString(s_Category_t_20));
            else
                location.addCriterion(CHBString(s_Type_t_2));
            location.addValue(CHBString());
        } else {
            location.append(selection);
            addEmptyEntry(location);
        }
        m_state.m_currentLD = location;
        m_state.m_input = s_format;
        m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
        {
            CNavLocation selected;
            NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
            CNavLocationDetails details;
            NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
        }
        NAV_UPDATE(m_state.m_mode, POI_MODE_ROUTE, onPoiModeChanged)
        spell();
    } else {
        m_app->onPoiResult(POI_ENTER_BY_ROUTE, 1);
    }
}

void CGNavAppPoiInputSM::enterByPhoneNumber(const CNavLocation &selection)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_ENTER_BY_PHONE_NUMBER, s_Could_not_process_POI_EnterByPhonenumber_IsBusy)
    if (arePoiValuesFilled(selection)) {
        beginOperation(POI_ENTER_BY_PHONE_NUMBER);
        NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
        m_state.m_undoStack.clear();
        CNavLocation location;
        {
            CNavGeoPos position;
            m_app->positionCtrl()->getPosition(position);
            location.set(NAV_LD_POI_GEO_POS, position);
        }
        location.append(selection);
        location.addCriterion(CHBString(s_PhoneNumber_t_9));
        location.addValue(CHBString());
        m_state.m_currentLD = location;
        m_state.m_input = s_format;
        m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
        {
            CNavLocation selected;
            NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
            CNavLocationDetails details;
            NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
        }
        NAV_UPDATE(m_state.m_mode, POI_MODE_PHONE_NUMBER, onPoiModeChanged)
        spell();
    } else {
        m_app->onPoiResult(POI_ENTER_BY_NAME, 1);
    }
}

void CGNavAppPoiInputSM::enterByName(const CNavLocation &index, const CNavLocation &selection)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_ENTER_BY_NAME, s_Could_not_process_POI_EnterByName_IsBusy_at_the)
    if (arePoiValuesFilled(index)) {
        beginOperation(POI_ENTER_BY_NAME);
        NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
        m_state.m_undoStack.clear();
        CNavLocation location;
        {
            CNavGeoPos position;
            m_app->positionCtrl()->getPosition(position);
            location.set(NAV_LD_POI_GEO_POS, position);
        }
        location.append(index);
        location.append(selection);
        location.addCriterion(CHBString());
        m_state.m_currentLD = location;
        m_state.m_input = s_format;
        m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
        {
            CNavLocation selected;
            NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
            CNavLocationDetails details;
            NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
        }
        NAV_UPDATE(m_state.m_mode, POI_MODE_NAME, onPoiModeChanged)
        m_isNameSearch = 1;
        requestFirstValueList(CHBString(), 1);
    } else {
        m_app->onPoiResult(POI_ENTER_BY_NAME, 1);
    }
}

void CGNavAppPoiInputSM::enterByLD(const CNavLocation &index, const CNavLocation &selection)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_ENTER_BY_LD, s_Could_not_process_POI_EnterByLD_IsBusy_at_the_mo)
    beginOperation(POI_ENTER_BY_LD);
    NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
    m_state.m_undoStack.clear();
    if (!hasPoiCriterion(index)) {
        CNavLocation location;
        {
            CNavGeoPos position;
            m_app->positionCtrl()->getPosition(position);
            location.set(NAV_LD_POI_GEO_POS, position);
        }
        location.append(index);
        if (selection.isEmpty()) {
            if (m_isCategoryUsed)
                location.addCriterion(CHBString(s_Category_t_20));
            else
                location.addCriterion(CHBString(s_Type_t_2));
            location.addValue(CHBString());
        } else {
            location.append(selection);
            addEmptyEntry(location);
        }
        m_state.m_currentLD = location;
        m_state.m_input = s_format;
    } else {
        m_state.m_currentLD = index;
        m_state.m_input = index.at(index.size() - 1).getValue();
    }
    m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
    {
        CNavLocation selected;
        NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
        CNavLocationDetails details;
        NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
    }
    NAV_UPDATE(m_state.m_mode, POI_MODE_LD, onPoiModeChanged)
    spell();
}

void CGNavAppPoiInputSM::enterByGeoIndex(const int &origin, const CNavGeoPos &position, const CNavLocation &index, const CNavLocation &selection)
{
    CHBTrace trace(&s_trace);
    CNavLocation location;
    switch (origin) {
    case POI_AT_POSITION:
        location.set(NAV_LD_POI_GEO_POS, position);
        break;
    case POI_AT_VEHICLE: {
        CNavGeoPos vehicle;
        m_app->positionCtrl()->getPosition(vehicle);
        location.set(NAV_LD_POI_GEO_POS, vehicle);
        break;
    }
    case POI_AT_NEXT_DESTINATION:
        if (m_app->guidanceCtrl()->isActive()) {
            const CNavRoute &route = m_app->guidanceCtrl()->getRoute();
            CNavGeoPos destination;
            if (route.at(0).m_details.getLocation().get(NAV_LD_GEO_POS, destination)) {
                location.set(NAV_LD_POI_GEO_POS, destination);
            } else {
                m_app->onPoiResult(POI_ENTER_BY_GEO_INDEX, 1);
                return;
            }
        } else {
            m_app->onPoiResult(POI_ENTER_BY_GEO_INDEX, 1);
            return;
        }
        break;
    case POI_AT_FINAL_DESTINATION:
        if (m_app->guidanceCtrl()->isActive()) {
            const CNavRoute &route = m_app->guidanceCtrl()->getRoute();
            CNavGeoPos destination;
            if (route.at(route.size() - 1).m_details.getLocation().get(NAV_LD_GEO_POS, destination)) {
                location.set(NAV_LD_POI_GEO_POS, destination);
            } else {
                m_app->onPoiResult(POI_ENTER_BY_GEO_INDEX, 1);
                return;
            }
        } else {
            m_app->onPoiResult(POI_ENTER_BY_GEO_INDEX, 1);
            return;
        }
        break;
    }
    POI_CHECK_BUSY(POI_ENTER_BY_GEO_INDEX, s_Could_not_process_POI_EnterByGeoIndex_IsBusy_at)
    beginOperation(POI_ENTER_BY_GEO_INDEX);
    NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
    m_state.m_undoStack.clear();
    location.append(index);
    location.append(selection);
    location.addCriterion(CHBString(s_Geopos_t_16));
    location.addValue(CHBString());
    m_state.m_currentLD = location;
    m_state.m_input = s_format;
    m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
    {
        CNavLocation selected;
        NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
        CNavLocationDetails details;
        NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
    }
    NAV_UPDATE(m_state.m_mode, POI_MODE_GEO_INDEX, onPoiModeChanged)
    spell();
}

void CGNavAppPoiInputSM::enter(const CNavLocation &index)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_ENTER, s_Could_not_process_POI_Enter_IsBusy_at_the_moment)
    beginOperation(POI_ENTER);
    NAV_UPDATE(m_state.m_isActive, 1, onPoiActiveChanged)
    m_state.m_undoStack.clear();
    if (!hasPoiCriterion(index)) {
        CNavLocation location(index);
        if (m_isCategoryUsed)
            location.addCriterion(CHBString(s_Category_t_20));
        else
            location.addCriterion(CHBString(s_Type_t_2));
        location.addValue(CHBString());
        m_state.m_currentLD = location;
        m_state.m_input = s_format;
    } else {
        m_state.m_currentLD = index;
        m_state.m_input = index.at(index.size() - 1).getValue();
    }
    m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
    {
        CNavLocation selected;
        NAV_UPDATE(m_state.m_selectedLD, selected, onPoiSelectedLDChanged)
        CNavLocationDetails details;
        NAV_UPDATE(m_state.m_selectedDetails, details, onPoiSelectedDetailsChanged)
    }
    NAV_UPDATE(m_state.m_mode, POI_MODE_ALL, onPoiModeChanged)
    spell();
}

void CGNavAppPoiInputSM::restoreState(CHBInputStream &state)
{
    CHBTrace trace(&s_trace);
    POI_CHECK_BUSY(POI_RESTORE_STATE, s_Could_not_process_POI_RestoreState_IsBusy_at_the)
    state >> m_state;
    NAV_UPDATE(m_state.m_isBusy, 1, onPoiBusyChanged)
    m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
    m_app->onPoiInputChanged(m_state.m_shownInput);
    m_app->onPoiCriterionChanged(m_state.m_criterion);
    m_app->onPoiSelectedLDChanged(m_state.m_selectedLD);
    m_app->onPoiActiveChanged(m_state.m_isActive);
    m_app->onPoiFullMatchChanged(m_state.m_isFullMatch);
    m_app->onPoiSpellableChanged(m_state.m_isSpellable);
    m_app->onPoiUndoAvailableChanged(m_state.m_isUndoAvailable);
    m_app->onPoiValidDestinationChanged(m_state.m_isValidDestination);
    m_app->onPoiModeChanged(m_state.m_mode);
    m_app->setPoiSortOrder(m_state.m_sortOrder);
    CNavValueList values(m_state.m_values);
    if (m_isNameRotated) {
        for (int i = 0; i < values.count(); i++)
            rotateName(m_state.m_values[i].getText(), (CHBString &)values[i].getText());
    }
    m_app->onPoiValueListChanged(values);
    m_app->onPoiValidCharactersChanged(m_state.m_shownCharacters);
    m_app->onPoiValueCountChanged(m_state.m_valueCount);
    NAV_UPDATE(m_state.m_isBusy, 0, onPoiBusyChanged)
    m_app->onPoiResult(POI_RESTORE_STATE, 0);
}

void CGNavAppPoiInputSM::updateValidCharacters(const CHBString &characters, int isFullMatch, const CHBString &input)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_updateValidCharacters_validCharacters_isFullMatc, characters.c_str(), isFullMatch, input.c_str()));
    m_state.m_validCharacters = characters;
    m_state.m_isFullMatch = isFullMatch;
    m_state.m_input = input;
    if (m_isNameRotated) {
        rotateName(m_state.m_validCharacters, m_state.m_shownCharacters);
        rotateName(m_state.m_input, m_state.m_shownInput);
    } else {
        m_state.m_shownCharacters = m_state.m_validCharacters;
        m_state.m_shownInput = m_state.m_input;
    }
    m_state.m_undoStack.append(m_state.m_input);
    int isUndoAvailable = m_state.m_undoStack.count() > 1;
    NAV_UPDATE(m_state.m_isUndoAvailable, isUndoAvailable, onPoiUndoAvailableChanged)
    m_app->onPoiValidCharactersChanged(m_state.m_shownCharacters);
    m_app->onPoiFullMatchChanged(m_state.m_isFullMatch);
    m_app->onPoiInputChanged(m_state.m_shownInput);
}

extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetV[] __asm__("s_093f80b4");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LI[] __asm__("s_093f80fc");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa[] __asm__("s_093f8148");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN[] __asm__("s_093f8198");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa[] __asm__("s_093f81e8");
extern const char s_Received_unexpectd_LI_GetValueCountResult[] __asm__("s_093f8238");
extern const char s_Warning_Could_not_read_SGNav_ResultCode[] __asm__("s_093f8264");
extern const char s_Received_error_in_LI_GetValueCountResult[] __asm__("s_093f8290");
extern const char s_Warning_Could_not_read_SGNav_Count[] __asm__("s_093f82bc");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetS[] __asm__("s_093f82e4");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LI_[] __asm__("s_093f832c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_[] __asm__("s_093f8378");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_[] __asm__("s_093f83c8");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_[] __asm__("s_093f8418");
extern const char s_Received_unexpectd_LI_GetSpellerDataResult[] __asm__("s_093f8468");
extern const char s_Received_error_in_LI_GetSpellerDataResult[] __asm__("s_093f8494");
extern const char s_Warning_Could_not_read_SGNav_ValidCharacters[] __asm__("s_093f84c0");
extern const char s_Warning_Could_not_read_SGNav_IsFullMatch[] __asm__("s_093f84f0");
extern const char s_Warning_Could_not_read_SGNav_UniqueCharacters[] __asm__("s_093f851c");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetV_[] __asm__("s_093f854c");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LI__[] __asm__("s_093f8590");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa__[] __asm__("s_093f85d8");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN__[] __asm__("s_093f8628");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa__[] __asm__("s_093f8678");
extern const char s_Received_unexpectd_LI_GetValueListResult[] __asm__("s_093f86c8");
extern const char s_Received_error_in_LI_GetValueListResult[] __asm__("s_093f86f4");
extern const char s_Warning_Could_not_read_SGNav_Data[] __asm__("s_093f871c");
extern const char s_OriginalName_t_18[] __asm__("s_093f8740");
extern const char s_Name_t_1[] __asm__("s_093f8754");
extern const char s_Warning_Could_not_read_SGNav_HasNextPage[] __asm__("s_093f875c");
extern const char s_Warning_Could_not_read_SGNav_HasPrevPage[] __asm__("s_093f8788");
extern const char s_Set_mAutoSelectListItem_to_true[] __asm__("s_093f87b4");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetD[] __asm__("s_093f87d4");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LI___[] __asm__("s_093f8818");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa___[] __asm__("s_093f8860");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN___[] __asm__("s_093f88ac");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa___[] __asm__("s_093f88f8");
extern const char s_Received_unexpectd_LI_GetDetails[] __asm__("s_093f8944");
extern const char s_Warning_Could_not_read_SGNav_Ld[] __asm__("s_093f8968");
void CGNavAppPoiInputSM::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&s_trace);
    if (event.m_id == 0x80000008) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetV, s_Received_event_type_RESULT_INVALID_for_SGNav_LI, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa)
    }
    if (event.m_id == 0x80000008) {
        if (!m_isValueCountPending) {
            trace.warning(s_Received_unexpectd_LI_GetValueCountResult);
        } else {
        int state;
        int result = m_app->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode)
        if (state == NAV_STATE_VALID) {
        if (result) {
            trace.warning(s_Received_error_in_LI_GetValueCountResult);
            m_isValueCountPending = 0;
            m_result = 1;
            checkDone();
            return;
        }
        {
            int state;
            m_state.m_valueCount = m_app->navDevCtrl()->getLI_Count(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_Count)
            if (state == NAV_STATE_VALID)
                m_app->onPoiValueCountChanged(m_state.m_valueCount);
            m_isValueCountPending = 0;
            checkDone();
        }
        }
        }
        return;
    }
    if (event.m_id == 0x80000001) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetS, s_Received_event_type_RESULT_INVALID_for_SGNav_LI_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_)
    }
    if (event.m_id == 0x80000001) {
        if (!m_isSpellerDataPending) {
            trace.warning(s_Received_unexpectd_LI_GetSpellerDataResult);
        } else {
        int state;
        int result = m_app->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode)
        if (state == NAV_STATE_VALID) {
        if (result) {
            trace.warning(s_Received_error_in_LI_GetSpellerDataResult);
            m_isSpellerDataPending = 0;
            m_result = 1;
            checkDone();
            return;
        }
        {
            int state;
            m_state.m_validCharacters = m_app->navDevCtrl()->getLI_ValidCharacters(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ValidCharacters)
            if (state == NAV_STATE_VALID) {
                int state;
                m_state.m_isFullMatch = m_app->navDevCtrl()->getLI_IsFullMatch(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_IsFullMatch)
                if (state == NAV_STATE_VALID) {
                    int state;
                    m_state.m_input = m_app->navDevCtrl()->getLI_UniqueCharacters(state);
                    NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_UniqueCharacters)
                    if (state == NAV_STATE_VALID)
                        updateValidCharacters(m_state.m_validCharacters, m_state.m_isFullMatch, m_state.m_input);
                }
                m_isSpellerDataPending = 0;
            }
            checkDone();
        }
        }
        }
        return;
    }
    if (event.m_id == 0x80000000) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetV_, s_Received_event_type_RESULT_INVALID_for_SGNav_LI__, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa__, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN__, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa__)
    }
    if (event.m_id == 0x80000000) {
        if (!m_isValueListPending) {
            trace.warning(s_Received_unexpectd_LI_GetValueListResult);
        } else {
        int state;
        int result = m_app->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode)
        if (state == NAV_STATE_VALID) {
        if (result) {
            trace.warning(s_Received_error_in_LI_GetValueListResult);
            m_isValueListPending = 0;
            m_result = 1;
            checkDone();
            return;
        }
        m_isValueListPending = 0;
        if (m_operation == POI_ENTER_BY_NAME && m_isNameSearch) {
            m_isNameSearch = 0;
            int isOriginalName = 0;
            int isName = 0;
            int state;
            m_state.m_values = m_app->navDevCtrl()->getLI_Data(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_Data)
            if (state == NAV_STATE_VALID) {
                for (int i = 0; i < m_state.m_values.count(); i++) {
                    if (m_state.m_values[i].m_criterion == 1) {
                        isName = 1;
                        break;
                    }
                    if (m_state.m_values[i].m_criterion == 18) {
                        isOriginalName = 1;
                        break;
                    }
                }
            }
            CNavLocation location(m_state.m_currentLD);
            if (isOriginalName) {
                lastEntry(location).setName(CHBString(s_OriginalName_t_18));
            } else if (isName) {
                lastEntry(location).setName(CHBString(s_Name_t_1));
            } else {
                m_result = 1;
                checkDone();
                return;
            }
            location.addValue(CHBString());
            m_state.m_currentLD = location;
            m_app->onPoiCurrentLDChanged(m_state.m_currentLD);
            spell();
        } else {
            int state;
            const CNavValueListPage &page = m_app->navDevCtrl()->getLI_Data(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_Data)
            if (state == NAV_STATE_VALID) {
                int state;
                int hasNextPage = m_app->navDevCtrl()->getLI_HasNextPage(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_HasNextPage)
                if (state == NAV_STATE_VALID) {
                    int state;
                    int hasPrevPage = m_app->navDevCtrl()->getLI_HasPrevPage(state);
                    NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_HasPrevPage)
                    if (state == NAV_STATE_VALID) {
                        if (m_direction) {
                            if (m_valueListRequestCount == 1) {
                                m_state.m_values.m_hasPrevPage = hasPrevPage;
                                m_state.m_values = page;
                            } else {
                                for (int i = 1; i < page.count(); i++)
                                    m_state.m_values.append(page[i]);
                            }
                            if (m_state.m_values.count() < m_pageSize && hasNextPage) {
                                CHBString text(page[page.count() - 1].toString());
                                requestValues(text, m_direction, m_pageSize - m_state.m_values.count() + 1);
                                return;
                            }
                            m_state.m_values.m_hasNextPage = hasNextPage;
            if (!m_state.m_values.m_hasNextPage && !m_state.m_values.m_hasPrevPage && m_state.m_values.count() == 1 && !m_state.m_values[0].isNavigable() && m_state.m_criterion == NAV_LD_CRITERION && m_isListItemAutoSelected) {
                TRACE_DEBUG((s_Set_mAutoSelectListItem_to_true));
                m_isListItemSelected = 1;
            } else {
                m_app->onPoiValueListChanged(m_state.m_values);
            }
                        } else {
                            if (m_valueListRequestCount == 1) {
                                m_state.m_values.m_hasNextPage = hasNextPage;
                                m_state.m_values = page;
                            } else {
                                for (int i = page.count() - 2; i >= 0; i--)
                                    m_state.m_values.insert(0, 1, &page[i]);
                            }
                            if (m_state.m_values.count() < m_pageSize && hasPrevPage) {
                                CHBString text(page[0].toString());
                                requestValues(text, m_direction, m_pageSize - m_state.m_values.count() + 1);
                                return;
                            }
                            m_state.m_values.m_hasPrevPage = hasPrevPage;
            if (!m_state.m_values.m_hasNextPage && !m_state.m_values.m_hasPrevPage && m_state.m_values.count() == 1 && !m_state.m_values[0].isNavigable() && m_state.m_criterion == NAV_LD_CRITERION && m_isListItemAutoSelected) {
                TRACE_DEBUG((s_Set_mAutoSelectListItem_to_true));
                m_isListItemSelected = 1;
            } else {
                m_app->onPoiValueListChanged(m_state.m_values);
            }
                        }
                    }
                }
            }
        }
        checkDone();
        }
        }
        return;
    }
    if (event.m_id == 0x80000003) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetD, s_Received_event_type_RESULT_INVALID_for_SGNav_LI___, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa___, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN___, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa___)
    }
    if (event.m_id == 0x80000003) {
        if (!m_isDetailsPending) {
            trace.warning(s_Received_unexpectd_LI_GetDetails);
        } else {
        int state;
        int result = m_app->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode)
        if (state == NAV_STATE_VALID) {
        if (result) {
            trace.warning(s_Received_error_in_LI_GetValueListResult);
            m_isDetailsPending = 0;
            m_result = 1;
            checkDone();
        } else        {
            int state;
            m_details = m_app->navDevCtrl()->getLI_TransformResult(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_Ld)
            m_isDetailsPending = 0;
            if (m_operation != POI_GET_DETAILS) {
                m_state.m_selectedLD = m_details;
                m_app->onPoiSelectedLDChanged(m_state.m_selectedLD);
                {
                    CNavLocation empty;
                    setSelectedDetails(CNavLocationDetails(m_state.m_currentLD, m_state.m_selectedLD, empty, CHBString(s_format)));
                }
                m_app->onPoiSelectedDetailsChanged(m_state.m_selectedDetails);
            }
            checkDone();
        }
        }
        }
        return;
    }
}
