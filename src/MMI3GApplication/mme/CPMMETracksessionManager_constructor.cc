/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CPMMETracksessionManagerC1EP14CPMediaManagerRK9CHBStringP17CPMediaDriveModel=0x087af8d4 _ZN27CTracksessionPlayerListenerC2Ev=0x08463170 _ZN26CTracksessionDriveListenerC2Ev=0x084666e0 _ZN26CTracksessionTimerListenerC2Ev=0x0808581c _ZTV24CPMMETracksessionManager=0x09608e60 _ZN7CHBListI20CTracksessionMappingEC1Ev=0x087aea18 _ZN11CMediumInfoC1Ev=0x0918c44c _ZN13SQueuedMediumC1Ev=0x087ae694 _ZN18CTracksessionTimerC1EP26CTracksessionTimerListener=0x08094968 */
#include "CPMMETracksessionManager.h"

template <> CHBList<CTracksessionMapping>::CHBList();
template <> CHBList<CTracksessionMapping>::~CHBList();

CPMMEPlayer *lookupPlayer(const char *name) __asm__("FUN_08461f58");

CPMMETracksessionManager::CPMMETracksessionManager(CPMediaManager *manager, const CHBString &playerName,
                                                   CPMediaDriveModel *drive)
    : m_manager(manager), m_player(lookupPlayer(playerName.c_str())), m_drive(drive), m_ready(0), m_64(0),
      m_topState(0), m_sessionState(0), m_104(0), m_mediumId(0), m_establishedMedium(0), m_queuedSeamless(0),
      m_lastModeId(0), m_track(0), m_position(0), m_pendingTopState(0), m_timer(self()), m_trackChanging(0)
{
    m_medium.m_deviceType = 0;
    m_medium.m_key = 0;
    m_medium.m_fullId = 0;
    m_medium.m_mediaType = 0;
}
