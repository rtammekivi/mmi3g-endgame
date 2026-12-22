/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c */
#include "LiPoiAh.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceLiPoiTriggers __asm__("d_09ce1490");
extern const char *const lipoiStateNames[] __asm__("d_095799ec");
extern const char sFile[] __asm__("s_095794dc");
extern const char sStateRoot[] __asm__("s_09578ec8");
extern const char sStatePoiTop[] __asm__("s_09579190");
extern const char sStatePoiAddCharacter[] __asm__("s_095791a0");
extern const char sStatePoiIdle[] __asm__("s_095791b8");
extern const char sStatePoiDeleteAllCharacters[] __asm__("s_095791c8");
extern const char sStatePoiRequestValueList[] __asm__("s_095791e8");
extern const char sStatePoiSelectInput[] __asm__("s_09579204");
extern const char sStatePoiSelectListItem[] __asm__("s_0957921c");
extern const char sStatePoiSetInput[] __asm__("s_09579238");
extern const char sStatePoiUndoCharacter[] __asm__("s_0957924c");
extern const char sStatePoiSelectSelectionCriteria[] __asm__("s_09579264");
extern const char sStateLiSetCurrentLdAfterRestore[] __asm__("s_0957930c");
extern const char sStatePoiSetSortOrder[] __asm__("s_09579330");
extern const char sStateSetSortOrderAfterRestoreState[] __asm__("s_09579348");
extern const char sStatePoiEnterCurrentLd[] __asm__("s_095793b8");
extern const char sStateTopEnterRouteClass[] __asm__("s_095793d4");
extern const char sStateTopEnterChildCategory[] __asm__("s_095793f0");
extern const char sStateTopEnterChildName[] __asm__("s_09579410");
extern const char sStateTopEnterClass[] __asm__("s_09579448");
extern const char sStateTopEnterCategory[] __asm__("s_09579460");
extern const char sStateTopEnterName[] __asm__("s_09579478");
extern const char sStateTopEnterPhone[] __asm__("s_0957948c");
extern const char sStateTopEnterTopPoi[] __asm__("s_095794a4");
extern const char sTriggerCalled[] __asm__("s_09579550");
extern const char sTriggerName[] __asm__("s_09579680");
extern const char sIllegalCall[] __asm__("s_09579590");
extern const char sClassName[] __asm__("s_095795c4");
extern const char sNotProcessed[] __asm__("s_095795d0");
extern const char sTransition[] __asm__("s_09579510");

void CLiPoiFSM::poiResultReceived()
{
    CHBTrace trace(&traceLiPoiTriggers);
    trace.info(sTriggerCalled, sTriggerName);
    if (m_state == STATE_NONE) {
        hbAssertFailed(2221, sFile);
    } else if (m_active) {
        CHBFormatString msg(sIllegalCall, sClassName, sTriggerName);
        hbErrorMsg(2224, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_active = 1;
            int processed = 1;
            if (isInState(STATE_POI_REQUEST_VALUE_LIST)) {
                trace.info(sTransition, sStatePoiRequestValueList, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_REQUEST_VALUE_LIST);
                m_handler->responseRequestValueList(LIPOI_MODE_POI);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_SELECT_INPUT)) {
                trace.info(sTransition, sStatePoiSelectInput, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SELECT_INPUT);
                m_handler->responsePOIResultsAfterSelectInput();
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_SELECT_LIST_ITEM)) {
                trace.info(sTransition, sStatePoiSelectListItem, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SELECT_LIST_ITEM);
                m_handler->responsePOIResultsAfterSelectInput();
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (!m_320 && isInState(STATE_POI_SET_INPUT)) {
                trace.info(sTransition, sStatePoiSetInput, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SET_INPUT);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_ADD_CHARACTER)) {
                trace.info(sTransition, sStatePoiAddCharacter, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_ADD_CHARACTER);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_DELETE_ALL_CHARACTERS)) {
                trace.info(sTransition, sStatePoiDeleteAllCharacters, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_DELETE_ALL_CHARACTERS);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_UNDO_CHARACTER)) {
                trace.info(sTransition, sStatePoiUndoCharacter, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_UNDO_CHARACTER);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (m_320 && !m_340 && isInState(STATE_POI_SET_INPUT)) {
                trace.info(sTransition, sStatePoiSetInput, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SET_INPUT);
                m_handler->responsePOIResults(0, 0, 0, 1);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (m_320 && m_340 && isInState(STATE_POI_SET_INPUT)) {
                changeState(STATE_POI_TOP, STATE_POI_SET_INPUT, STATE_POI_GET_LOCATION_DESCRIPTION_TRANSFORM_AFTER_SET_INPUT);
            } else if (!m_positionReplaced && isInState(STATE_POI_SELECT_SELECTION_CRITERIA)) {
                trace.info(sTransition, sStatePoiSelectSelectionCriteria, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SELECT_SELECTION_CRITERIA);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_SET_SORT_ORDER)) {
                trace.info(sTransition, sStatePoiSetSortOrder, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SET_SORT_ORDER);
                m_handler->responsePOIResults(0, 0, 0, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_POI_POI_RESTORE_STATE)) {
                changeState(STATE_POI_TOP, STATE_POI_POI_RESTORE_STATE, STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE);
            } else if (m_240 && isInState(STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE)) {
                trace.info(sTransition, sStateSetSortOrderAfterRestoreState, sStateLiSetCurrentLdAfterRestore, sStatePoiTop);
                exitState(STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_LI_SET_CURRENT_LD_AFTER_RESTORE);
                m_history[STATE_POI_TOP] = STATE_LI_SET_CURRENT_LD_AFTER_RESTORE;
            } else if (!m_240 && isInState(STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE)) {
                trace.info(sTransition, sStateSetSortOrderAfterRestoreState, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_SET_SORT_ORDER_AFTER_RESTORE_STATE);
                m_handler->responsePOIResults(1, 1, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (m_positionReplaced && isInState(STATE_POI_SELECT_SELECTION_CRITERIA)) {
                changeState(STATE_POI_TOP, STATE_POI_SELECT_SELECTION_CRITERIA, STATE_POI_ENTER_CURRENT_LD);
            } else if (isInState(STATE_POI_ENTER_CURRENT_LD)) {
                trace.info(sTransition, sStatePoiEnterCurrentLd, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_ENTER_CURRENT_LD);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_TOP_ENTER_NAME)) {
                trace.info(sTransition, sStateTopEnterName, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_NAME);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_PHONE)) {
                trace.info(sTransition, sStateTopEnterPhone, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_PHONE);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_ROUTE_CLASS)) {
                trace.info(sTransition, sStateTopEnterRouteClass, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_ROUTE_CLASS);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_CLASS)) {
                trace.info(sTransition, sStateTopEnterClass, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_CLASS);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_CATEGORY)) {
                trace.info(sTransition, sStateTopEnterCategory, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_CATEGORY);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_CHILD_CATEGORY)) {
                trace.info(sTransition, sStateTopEnterChildCategory, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_CHILD_CATEGORY);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_CHILD_NAME)) {
                trace.info(sTransition, sStateTopEnterChildName, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_CHILD_NAME);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else if (isInState(STATE_TOP_ENTER_TOP_POI)) {
                trace.info(sTransition, sStateTopEnterTopPoi, sStatePoiTop, sStateRoot);
                exitState(STATE_TOP_ENTER_TOP_POI);
                m_handler->responsePOIResults(1, 0, 1, 0);
                enterState(STATE_POI_TOP);
                m_history[STATE_ROOT] = STATE_POI_TOP;
            } else {
                processed = 0;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(sNotProcessed, lipoiStateNames[m_state]);
            m_active = 0;
            done = true;
        } while (!done);
    }
}
