/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN16CProfileItemTimeD1Ev=0x08084da2 */
#include "CAudioPersistencyMapper.h"

void CAudioPersistencyMapper::storeDefaults()
{
    if (m_client) {
        CHBByteStream stream;
        store(stream, m_volume);
        store(stream, m_bass);
        store(stream, m_treble);
        store(stream, m_balance);
        store(stream, m_fader);
        store(stream, m_inputGain);
        store(stream, m_volEntNav);
        store(stream, m_volEntAps);
        store(stream, m_subwoofer);
        store(stream, m_surrLevel);
        store(stream, m_soundSet);
        store(stream, m_dynSndCtrl);
        store(stream, m_onVolPlayMin);
        store(stream, m_onVolPlayMax);
        store(stream, m_volLevel);
        store(stream, m_subActivity);
        store(stream, m_surroundMode);
    }
}
