/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dsi */
/* asmtree-syms: _ZN14CSmsGenFSMBaseC2Ev=0x08973d34 _ZN7CIdListC1Ev=0x08099b5c _ZN14CSmsGenOAIfFSMC1EP18CSmsGenOAIfActions=0x08973e24 _ZTV14CSmsGenOAIfFSM=0x096f1d2c */
#include "CSmsGenObjectAccess.h"

CSmsGenOAIfFSM::CSmsGenOAIfFSM(CSmsGenOAIfActions *actions)
    : m_actions(actions), m_state(23), m_inAction(0), m_objectType(0), m_complexType(0), m_148(0)
{
    m_targets[0] = 21;
    m_targets[1] = 23;
    m_targets[2] = 5;
    m_targets[3] = 23;
    m_targets[4] = 23;
    m_targets[5] = 23;
    m_targets[6] = 23;
    m_targets[7] = 8;
    m_targets[8] = 23;
    m_targets[9] = 23;
    m_targets[10] = 23;
    m_targets[11] = 23;
    m_targets[12] = 23;
    m_targets[13] = 14;
    m_targets[14] = 23;
    m_targets[15] = 23;
    m_targets[16] = 23;
    m_targets[17] = 18;
    m_targets[18] = 23;
    m_targets[19] = 23;
    m_targets[20] = 23;
    m_targets[21] = 23;
    m_targets[22] = 23;
    m_targets[23] = 23;
    registerTrace();
}
