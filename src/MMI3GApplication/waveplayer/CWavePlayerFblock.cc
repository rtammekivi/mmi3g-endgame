/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
#include "CWavePlayerMethods.h"

void CWavePlayerFblock::init(unsigned char id, int alreadyRegistered)
{
    m_id = id;
    if (!alreadyRegistered)
        setRegistered(1);
    addMethod(&m_srcActivity);
    addMethod(&m_srcRouting);
    addMethod(&m_synDataInfo);
    addMethod(&m_setUp);
    addMethod(&m_wavePlay);
    addMethod(&m_synthesizer);
    setRoles(true, true, false);
}
