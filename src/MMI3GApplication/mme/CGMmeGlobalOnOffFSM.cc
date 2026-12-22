/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGMmeGlobalOnOffFSMC1EP23CGMmeGlobalOnOffActions=0x083d4c08 _ZTV19CGMmeGlobalOnOffFSM=0x094f8eb4 _ZN15CHBStateMachineC2Ev=0x083d4be4 */
#include "CGMmeGlobalOnOffFSM.h"

CGMmeGlobalOnOffFSM::CGMmeGlobalOnOffFSM(CGMmeGlobalOnOffActions *actions)
    : m_actions(actions), m_state(UNDEFINED), m_isRunning(0), m_restartMode(SHUTDOWN), m_76(0)
{
    m_isInitial = 1;
    m_history[0] = UNDEFINED;
    m_history[1] = UNDEFINED;
    m_history[2] = UNDEFINED;
    m_history[3] = UNDEFINED;
    m_history[4] = UNDEFINED;
    m_history[5] = UNDEFINED;
    m_history[6] = UNDEFINED;
    m_history[7] = UNDEFINED;
    m_history[8] = UNDEFINED;
    m_history[9] = UNDEFINED;
    subscribe();
}
