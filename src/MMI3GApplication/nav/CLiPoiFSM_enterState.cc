/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c */
#include "LiPoiAh.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceLiPoiStates __asm__("d_09ce149c");
extern const char *const lipoiStateNames[] __asm__("d_095799ec");
extern const char sFile[] __asm__("s_095794dc");
extern const char sEnteringState[] __asm__("s_095794fc");
extern const char sUndefinedState[] __asm__("s_095794ec");

void CLiPoiFSM::enterState(int state)
{
    CHBTrace trace(&traceLiPoiStates);
    trace.info(sEnteringState, lipoiStateNames[state]);
    switch (state) {
    case STATE_LI_DELETE_ALL_CHARACTERS:
        m_handler->requestDeleteAllCharacters(LIPOI_MODE_LI);
        break;
    case STATE_LI_ADD_CHARACTER:
        m_handler->requestAddCharacter(LIPOI_MODE_LI, m_316);
        break;
    case STATE_LI_REQUEST_VALUE_LIST:
        m_handler->requestRequestValueList(LIPOI_MODE_LI, m_324, m_328);
        break;
    case STATE_LI_SELECT_INPUT:
        m_handler->requestSelectInput(LIPOI_MODE_LI);
        break;
    case STATE_LI_SELECT_LIST_ITEM:
        m_handler->requestSelectListItem(LIPOI_MODE_LI, m_336);
        break;
    case STATE_LI_SET_INPUT:
        m_handler->requestSetInput(LIPOI_MODE_LI, m_312, m_320);
        break;
    case STATE_LI_UNDO_CHARACTER:
        m_handler->requestUndoCharacter(LIPOI_MODE_LI);
        break;
    case STATE_LI_CANCEL_SPELLER:
        m_handler->requestCancelSpeller();
        break;
    case STATE_LI_LI_GET_DETAILS:
        m_handler->requestLI_GetDetails(m_348);
        break;
    case STATE_LI_RESTORE_STATE:
        m_handler->requestLI_RestoreState(m_category);
        break;
    case STATE_LI_SET_CURRENT_LD:
        m_handler->requestLI_SetCurrentLD(m_348);
        break;
    case STATE_LI_START_MULTI_CRITERIA_SPELLER:
        m_handler->requestStartMultiCriteriaSpeller(m_768[0], m_768[1], m_776, m_784, m_780, m_788);
        break;
    case STATE_LI_START_SPELLER:
        m_handler->requestLI_StartSpeller(m_768[0], m_776, m_784, m_780, m_788);
        break;
    case STATE_LI_GET_LOCATION_DESCRIPTION_TRANSFORM:
        m_handler->requestLI_GetLocationDescriptionTransform(m_444, 1);
        break;
    case STATE_LI_GET_DETAILS_FOR_ZIP_STREET: {
        CNavLocation source;
        m_handler->requestLI_GetDetailsForCurrentLD(0, source);
        break;
    }
    case STATE_LI_GET_COUTRY_ABBREVIATION_AFTER_TRANSFORM:
        m_handler->requestETC_GetCountryAbbreviation(m_252);
        break;
    case STATE_LI_GET_COUNTRY_ABBREVIATION:
        m_handler->requestETC_GetCountryAbbreviation(m_260);
        break;
    case STATE_LI_GET_DETAILS_STREET_FIRST_WITH_TOWN_REFINEMENT: {
        CNavLocation source;
        m_handler->requestLI_GetDetailsForCurrentLD(0, source);
        break;
    }
    case STATE_LI_SET_INPUT_SET_CURRENT_LD:
        m_handler->requestLI_SetCurrentLDWithGetDetailsResult(m_584);
        break;
    case STATE_LI_GET_DETAILS_FOR_SET_CURRENT_LD:
        m_handler->requestLI_GetDetailsForCurrentLD(1, m_736);
        break;
    case STATE_LI_SET_INPUT_SET_CURRENT_LD2:
        m_handler->requestLI_SetCurrentLDWithGetDetailsResult(m_584);
        break;
    case STATE_LI_LANGUAGE_SPELLABLE_CHARACTERS:
        m_handler->requestLI_GetDetails(m_348);
        break;
    case STATE_POI_TOP:
        break;
    case STATE_POI_ADD_CHARACTER:
        m_handler->requestAddCharacter(LIPOI_MODE_POI, m_316);
        break;
    case STATE_POI_IDLE:
        break;
    case STATE_POI_DELETE_ALL_CHARACTERS:
        m_handler->requestDeleteAllCharacters(LIPOI_MODE_POI);
        break;
    case STATE_POI_REQUEST_VALUE_LIST:
        m_handler->requestRequestValueList(LIPOI_MODE_POI, m_324, m_328);
        break;
    case STATE_POI_SELECT_INPUT:
        m_handler->requestSelectInput(LIPOI_MODE_POI);
        break;
    case STATE_POI_SELECT_LIST_ITEM:
        m_handler->requestSelectListItem(LIPOI_MODE_POI, m_336);
        break;
    case STATE_POI_SET_INPUT:
        m_handler->requestSetInput(LIPOI_MODE_POI, m_312, m_320);
        break;
    case STATE_POI_UNDO_CHARACTER:
        m_handler->requestUndoCharacter(LIPOI_MODE_POI);
        break;
    case STATE_POI_SELECT_SELECTION_CRITERIA:
        m_handler->requestSelectListItem(LIPOI_MODE_POI, m_336);
        break;
    case STATE_POI_POI_RESTORE_STATE:
        m_handler->requestPOI_RestoreState(m_category);
        break;
    case STATE_POI_LI_GET_DETAILS:
        m_handler->requestLI_GetDetails(m_348);
        break;
    case STATE_POI_SET_CURRENT_LD:
        m_handler->requestLiSetCurrentLDWithReducedPOIDetail(m_672, m_520);
        break;
    case STATE_POI_GET_LOCATION_DESCRIPTION_TRANSFORM_AFTER_SET_INPUT:
        m_handler->requestLI_GetLocationDescriptionTransform(m_672, 1);
        break;
    case STATE_LI_SET_CURRENT_LD_AFTER_RESTORE:
        m_handler->requestLI_SetCurrentLD(m_348);
        break;
    case STATE_POI_SET_SORT_ORDER:
        m_handler->requestPOI_SetSortOrder(m_332);
        break;
    case STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE:
        m_handler->requestPOI_SetSortOrder(m_332);
        break;
    case STATE_POI_SET_INPUT_GET_COUNTRY_ABBREV:
        m_handler->requestETC_GetCountryAbbreviation(m_252);
        break;
    case STATE_POI_LANGUAGE_SPELLABLE_CHARACTERS:
        m_handler->requestLI_GetDetails(m_348);
        break;
    case STATE_POI_ENTER_CURRENT_LD:
        m_handler->requestPOI_EnterByCurrentLDWithUpdatedGeoPos();
        break;
    case STATE_TOP_ENTER_ROUTE_CLASS:
        m_handler->requestPOI_EnterByRoute(m_284, m_280);
        break;
    case STATE_TOP_ENTER_CHILD_CATEGORY:
        m_handler->requestPOI_EnterByLDForChildCategory(m_380);
        break;
    case STATE_TOP_ENTER_CHILD_NAME:
        m_handler->requestPOI_EnterByLDForChildName(m_380);
        break;
    case STATE_TOP_INIT_POISPELLER:
        break;
    case STATE_TOP_ENTER_CLASS:
        m_handler->requestPOI_EnterByLDOrSurrounding(m_348, m_380);
        break;
    case STATE_TOP_ENTER_CATEGORY:
        m_handler->requestPOI_EnterByLDOrSurroundingStartedByCategory(m_348, m_380);
        break;
    case STATE_TOP_ENTER_NAME:
        m_handler->requestPOI_EnterByName(m_348);
        break;
    case STATE_TOP_ENTER_PHONE:
        m_handler->requestPOI_EnterByPhonenumber(m_348);
        break;
    case STATE_TOP_ENTER_TOP_POI:
        m_handler->requestPOI_EnterByTopPoi(m_348, m_380);
        break;
    case STATE_NONE:
        hbErrorMsg(3241, sFile, sUndefinedState);
        break;
    }
    if (m_history[state] == STATE_NONE)
        m_state = state;
    else
        enterState(m_history[state]);
}
