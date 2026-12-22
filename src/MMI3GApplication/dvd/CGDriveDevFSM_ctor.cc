/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGDriveDevFSMC1EP17CGDriveFsmHandler=0x083cb458 _ZTV13CGDriveDevFSM=0x094f62e0 */
#include "CGDriveImpl.h"

CGDriveDevFSM::CGDriveDevFSM(CGDriveFsmHandler *handler) : m_handler(handler), m_state(10), m_inTrigger(0)
{
    m_states[0] = 9;
    m_states[1] = 4;
    m_states[2] = 10;
    m_states[3] = 10;
    m_states[4] = 10;
    m_states[5] = 6;
    m_states[6] = 10;
    m_states[7] = 10;
    m_states[8] = 10;
    m_states[9] = 10;
    m_states[10] = 10;
}
