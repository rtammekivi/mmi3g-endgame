#ifndef CPIPODAUTOPLAY_H
#define CPIPODAUTOPLAY_H

#pragma interface

#include "CHBTrace.h"
#include "CIPodExplorer.h"
#include "CPMediaSubCtrl.h"

struct SAutoplayLevel {
    int m_offset;
    int m_childCount;
    int m_nextChild;
    int m_12;
    CPlaylistEntry m_entry;
};

class CAutoplayLevels {
public:
    SAutoplayLevel &last() __asm__("FUN_0878c9f0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[13];
};

struct SAutoplayData {
    char m_0[0x70];
    int m_session;
};

class CPIPodAutoplayStrategy {
public:
    void onParentFolderEntered() __asm__("FUN_0878ca08");
    void onFirstTrackStrategyStarted() __asm__("FUN_0878eaf0");

private:
    int isAborted() __asm__("FUN_0878c498");
    void abort() __asm__("FUN_0878c620");
    void enterMusicRoot() __asm__("FUN_0878e978");

    char m_0[0x24];
    char m_entriesListener[0x164 - 0x24];
    char m_sessionListener[0x184 - 0x164];
    CIPodExplorer *m_explorer;
    int m_188;
    SAutoplayData *m_data;
    int m_190;
    CAutoplayLevels m_levels;
    int m_session;
};

#endif
