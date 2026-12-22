/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c */
#include "LiPoiAh.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceLiPoiTriggers __asm__("d_09ce1490");
extern const char *const lipoiStateNames[] __asm__("d_095799ec");
extern const char sFile[] __asm__("s_095794dc");
extern const char sStateInit[] __asm__("s_09578ed0");
extern const char sStateIdle[] __asm__("s_09578edc");
extern const char sStateLiDeleteAllCharacters[] __asm__("s_09578eec");
extern const char sStateLiAddCharacter[] __asm__("s_09578f0c");
extern const char sStateLiRequestValueList[] __asm__("s_09578f24");
extern const char sStateLiSelectInput[] __asm__("s_09578f40");
extern const char sStateLiSelectListItem[] __asm__("s_09578f58");
extern const char sStateLiSetInput[] __asm__("s_09578f70");
extern const char sStateLiUndoCharacter[] __asm__("s_09578f84");
extern const char sStateLiCancelSpeller[] __asm__("s_09578f9c");
extern const char sStateLiRestoreState[] __asm__("s_09578fcc");
extern const char sStateLiSetCurrentLd[] __asm__("s_09578fe4");
extern const char sStateLiStartMultiCriteriaSpeller[] __asm__("s_09578ffc");
extern const char sStateLiStartSpeller[] __asm__("s_09579020");
extern const char sStateLiSetInputSetCurrentLd[] __asm__("s_09579104");
extern const char sStateLiSetInputSetCurrentLd2[] __asm__("s_09579148");
extern const char sStatePoiTop[] __asm__("s_09579190");
extern const char sStatePoiIdle[] __asm__("s_095791b8");
extern const char sStatePoiSetCurrentLd[] __asm__("s_095792bc");
extern const char sStateLiSetCurrentLdAfterRestore[] __asm__("s_0957930c");
extern const char sTriggerCalled[] __asm__("s_09579550");
extern const char sTriggerName[] __asm__("s_09579910");
extern const char sIllegalCall[] __asm__("s_09579590");
extern const char sClassName[] __asm__("s_095795c4");
extern const char sNotProcessed[] __asm__("s_095795d0");
extern const char sTransition[] __asm__("s_09579510");
extern const char sEmpty[] __asm__("s_09579928");

void CLiPoiFSM::liResultReceived()
{
    CHBTrace trace(&traceLiPoiTriggers);
    trace.info(sTriggerCalled, sTriggerName);
    if (m_state == STATE_NONE) {
        hbAssertFailed(534, sFile);
    } else if (m_active) {
        CHBFormatString msg(sIllegalCall, sClassName, sTriggerName);
        hbErrorMsg(537, sFile, msg.c_str());
    } else {
        bool done = false;
        char text[256];
        do {
            m_active = 1;
            int processed = 1;
            if (isInState(STATE_POI_SET_CURRENT_LD)) {
                trace.info(sTransition, sStatePoiSetCurrentLd, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_POI_SET_CURRENT_LD);
                m_handler->responseLiCurrentStateWithOrigDetailAndPOIValueList(m_transformLocation);
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_LI_SET_CURRENT_LD_AFTER_RESTORE)) {
                trace.info(sTransition, sStateLiSetCurrentLdAfterRestore, sStatePoiIdle, sStatePoiTop);
                exitState(STATE_LI_SET_CURRENT_LD_AFTER_RESTORE);
                {
                    CNavLocation additionalInfo;
                    m_handler->responseLiCurrentStateWithOrigDetail(m_736, m_transformLocation, additionalInfo);
                }
                enterState(STATE_POI_IDLE);
                m_history[STATE_POI_TOP] = STATE_POI_IDLE;
            } else if (isInState(STATE_LI_ADD_CHARACTER)) {
                trace.info(sTransition, sStateLiAddCharacter, sStateIdle, sStateInit);
                exitState(STATE_LI_ADD_CHARACTER);
                m_handler->responseLIResults(1, 0, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_DELETE_ALL_CHARACTERS)) {
                trace.info(sTransition, sStateLiDeleteAllCharacters, sStateIdle, sStateInit);
                exitState(STATE_LI_DELETE_ALL_CHARACTERS);
                m_handler->responseLIResults(1, 0, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_REQUEST_VALUE_LIST)) {
                trace.info(sTransition, sStateLiRequestValueList, sStateIdle, sStateInit);
                exitState(STATE_LI_REQUEST_VALUE_LIST);
                m_handler->responseLIResults(0, 0, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_SELECT_INPUT)) {
                trace.info(sTransition, sStateLiSelectInput, sStateIdle, sStateInit);
                exitState(STATE_LI_SELECT_INPUT);
                m_handler->responseLIResults(0, 1, 0, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_SELECT_LIST_ITEM)) {
                trace.info(sTransition, sStateLiSelectListItem, sStateIdle, sStateInit);
                exitState(STATE_LI_SELECT_LIST_ITEM);
                m_handler->responseLIResults(0, 1, 0, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if ((!m_320 || !m_344) && isInState(STATE_LI_SET_INPUT)) {
                trace.info(sTransition, sStateLiSetInput, sStateIdle, sStateInit);
                exitState(STATE_LI_SET_INPUT);
                m_handler->responseLIResultsAfterSetInput(m_320);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_UNDO_CHARACTER)) {
                trace.info(sTransition, sStateLiUndoCharacter, sStateIdle, sStateInit);
                exitState(STATE_LI_UNDO_CHARACTER);
                m_handler->responseLIResults(1, 0, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_CANCEL_SPELLER)) {
                trace.info(sTransition, sStateLiCancelSpeller, sStateIdle, sStateInit);
                exitState(STATE_LI_CANCEL_SPELLER);
                m_handler->responseLIResults(0, 0, 0, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (!m_240 && isInState(STATE_LI_RESTORE_STATE)) {
                trace.info(sTransition, sStateLiRestoreState, sStateIdle, sStateInit);
                exitState(STATE_LI_RESTORE_STATE);
                m_handler->responseLIResults(1, 1, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (m_616 && m_644 && isInState(STATE_LI_SET_CURRENT_LD)) {
                trace.info(sTransition, sStateLiSetCurrentLd, sStateIdle, sStateInit);
                exitState(STATE_LI_SET_CURRENT_LD);
                m_handler->responseLiCurrentStateWithOrigDetail(m_736, m_transformLocation, m_412);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_START_MULTI_CRITERIA_SPELLER)) {
                trace.info(sTransition, sStateLiStartMultiCriteriaSpeller, sStateIdle, sStateInit);
                exitState(STATE_LI_START_MULTI_CRITERIA_SPELLER);
                m_handler->responseLIResults(1, 0, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (isInState(STATE_LI_START_SPELLER)) {
                trace.info(sTransition, sStateLiStartSpeller, sStateIdle, sStateInit);
                exitState(STATE_LI_START_SPELLER);
                m_handler->responseLIResults(1, 0, 1, 0);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if (m_240 && isInState(STATE_LI_RESTORE_STATE)) {
                trace.info(sTransition, sStateLiRestoreState, sStateLiSetCurrentLd, sStateInit);
                exitState(STATE_LI_RESTORE_STATE);
                m_handler->responseLIResults(1, 0, 1, 0);
                enterState(STATE_LI_SET_CURRENT_LD);
                m_history[STATE_INIT] = STATE_LI_SET_CURRENT_LD;
            } else if ((m_244 || m_344) && !m_272 && m_320 && isInState(STATE_LI_SET_INPUT)) {
                changeState(STATE_INIT, STATE_LI_SET_INPUT, STATE_LI_GET_DETAILS_FOR_ZIP_STREET);
            } else if (!m_244 && m_272 && m_320 && m_344 && isInState(STATE_LI_SET_INPUT)) {
                changeState(STATE_INIT, STATE_LI_SET_INPUT, STATE_LI_GET_DETAILS_STREET_FIRST_WITH_TOWN_REFINEMENT);
            } else if (isInState(STATE_LI_SET_INPUT_SET_CURRENT_LD)) {
                trace.info(sTransition, sStateLiSetInputSetCurrentLd, sStateIdle, sStateInit);
                exitState(STATE_LI_SET_INPUT_SET_CURRENT_LD);
                m_handler->responseLIResultsAfterSetInputWithTown(m_620, m_624, 0, CHBString(sEmpty), m_648, m_652);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
            } else if ((!m_616 || !m_644) && isInState(STATE_LI_SET_CURRENT_LD)) {
                changeState(STATE_INIT, STATE_LI_SET_CURRENT_LD, STATE_LI_GET_DETAILS_FOR_SET_CURRENT_LD);
            } else if (isInState(STATE_LI_SET_INPUT_SET_CURRENT_LD2)) {
                trace.info(sTransition, sStateLiSetInputSetCurrentLd2, sStateIdle, sStateInit);
                exitState(STATE_LI_SET_INPUT_SET_CURRENT_LD2);
                m_handler->responseLIResultsAfterSetInputWithTown(m_620, m_624, 1, m_276, m_648, m_652);
                enterState(STATE_IDLE);
                m_history[STATE_INIT] = STATE_IDLE;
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
