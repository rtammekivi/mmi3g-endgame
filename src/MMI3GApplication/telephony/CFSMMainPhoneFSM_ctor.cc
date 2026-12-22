/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CFSMMainPhoneFSM=0x0950c864 _ZN16CFSMMainPhoneFSMC1EP23CMainPhoneActionHandler=0x08419fd0 */
#include "CGTelephonyDevCtrl.h"

CFSMMainPhoneFSM::CFSMMainPhoneFSM(CMainPhoneActionHandler *handler) : m_handler(handler), m_state(0)
{
    m_subStates[0] = 1;
    m_subStates[1] = 2;
    m_subStates[2] = NO_SUBSTATE;
    m_subStates[3] = NO_SUBSTATE;
    m_subStates[4] = 5;
    m_subStates[5] = NO_SUBSTATE;
    m_subStates[6] = 7;
    m_subStates[7] = NO_SUBSTATE;
    m_subStates[8] = 9;
    m_subStates[9] = NO_SUBSTATE;
    m_subStates[10] = 11;
    m_subStates[11] = NO_SUBSTATE;
    m_subStates[12] = NO_SUBSTATE;
    m_subStates[13] = NO_SUBSTATE;
    m_subStates[17] = NO_SUBSTATE;
    m_subStates[14] = NO_SUBSTATE;
    m_subStates[15] = NO_SUBSTATE;
    m_subStates[16] = NO_SUBSTATE;
}
