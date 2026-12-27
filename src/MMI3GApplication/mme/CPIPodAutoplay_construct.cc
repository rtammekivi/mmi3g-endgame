/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CPIPodAutoplayStrategy=0x095f50e0 _ZN17CAutoplayListenerC1EP22CPIPodAutoplayStrategyjMS0_FvvE=0x0878c5b8 _ZN15CAutoplayLevelsC1Ev=0x0878c4d8 _ZN22CPIPodAutoplayStrategyC1EP13SAutoplayDataP13CIPodExplorer=0x0878c764 .LC0=0x095f5174 .LC1=0x095f517c .LC2=0x095f5184 .LC3=0x095f518c .LC4=0x095f5194 .LC5=0x095f519c .LC6=0x095f51a4 .LC7=0x095f51ac .LC8=0x095f51b4 .LC9=0x095f51bc .LC10=0x095f51c4 */
#include "CPIPodAutoplay.h"

enum { ON_RESPONSE = 0x80000000, ON_ENTERED, ON_INFO, ON_SESSION };

typedef CPIPodAutoplayStrategy Strategy;

CPIPodAutoplayStrategy::CPIPodAutoplayStrategy(SAutoplayData *const data, CIPodExplorer *explorer)
    : m_folderEntriesListener(this, ON_INFO, &Strategy::onFolderEntriesReceived),
      m_entriesListener(this, ON_INFO, &Strategy::onFolderInfo),
      m_childListener(this, ON_ENTERED, &Strategy::onChildFolderEntered),
      m_parentListener(this, ON_ENTERED, &Strategy::onParentFolderEntered),
      m_firstTrackListener(this, ON_RESPONSE, &Strategy::onFirstTrackStrategyStarted),
      m_lastModeSessionListener(this, ON_RESPONSE, &Strategy::onLastModeStrategyStarted),
      m_lastModeFolderListener(this, ON_ENTERED, &Strategy::onLastModeFolderEntered),
      m_lastModeListener(this, ON_INFO, &Strategy::onGetPlaybackEntryTitleInfo),
      m_musicRootListener(this, ON_ENTERED, &Strategy::onMusicRootEntered),
      m_lastModeTitleListener(this, ON_INFO, &Strategy::onLastModeTitleInfo),
      m_optimisticListener(this, ON_RESPONSE, &Strategy::onStartOptimisticLastMode),
      m_sessionListener(this, ON_SESSION, 0), m_explorer(explorer), m_observer(0), m_data(data), m_state(0), m_session(0)
{
}
