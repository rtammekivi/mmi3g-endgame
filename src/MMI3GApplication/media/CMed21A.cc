/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CTracksessionMappingC1Ev=0x087aea00 _ZN7CHBListI20CTracksessionMappingEixEi=0x087af9f0 _ZNK7CHBListI20CTracksessionMappingEixEi=0x087afa28 _ZN7CHBListI20CTracksessionMappingE6removeEii=0x087b04ec */
#pragma interface
#include "CHBTrace.h"
#include "CPMMETracksessionManager.h"

extern const CHBTraceInfo t087b0564 __asm__("d_09cf9ac4");
extern const char m087b0564[] __asm__("s_0960aa5c");

template <> void CHBList<CTracksessionMapping>::remove(int first, int last);

enum { TOP_READY = 2 };

void CPMMETracksessionManager::pruneMappings()
{
    CHBTrace trace(&t087b0564);
    const unsigned long long &track = (const unsigned long long &)m_player->currentTrack();
    if (m_topState == TOP_READY && m_establishedMedium) {
        if (track > 0) {
            for (int i = 0; i < m_mappings.count();) {
                CTracksessionMapping &e = m_mappings[i];
                if (e.m_msid == m_establishedMedium && e.m_id != track && !m_manager->hasMedium(e.m_id)) {
                    trace.info(m087b0564, e.m_id, e.m_msid);
                    m_player->unselectMedium(e.m_id);
                    m_mappings.remove(i, i);
                } else
                    i++;
            }
        }
    }
}
