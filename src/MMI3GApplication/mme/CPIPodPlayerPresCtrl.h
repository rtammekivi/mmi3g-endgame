#ifndef CPIPODPLAYERPRESCTRL_H
#define CPIPODPLAYERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

class CIPodEntryID {
public:
    int offset() const __asm__("FUN_0878bd78");

private:
    long long m_id;
};

class CPIPodPlayerPresCtrl : public C_095fb50c_0, public C_095fb50c_32 {
public:
    virtual void requestSkip(const int &mode) __asm__("FUN_08785a04");

private:
    int playbackState() __asm__("FUN_0878494c");
    void setPlaybackOffset(int offset) __asm__("FUN_08785010");
    void skipFolder(int stop, int previous) __asm__("FUN_087857e8");
    int isShuffleRestart() __asm__("FUN_08785130");
    int isMixedMode() __asm__("FUN_087857ac");

    int m_36[(0x468 - 36) / 4];
    CIPodEntryID m_entryID;
    int m_position;
    int m_isSkipping;
    int m_478[(0x4a0 - 0x478) / 4];
    CHBString m_fileName;
    CHBString m_folderName;
    int m_entryCount;
    int m_4ac[2];
    int m_isShufflePending;
    int m_4b8[(0x4ec - 0x4b8) / 4];
    int m_folderSkipState;
    int m_4f0[(0x608 - 0x4f0) / 4];
    int m_pendingOffset;
    int m_isSkipPending;
    int m_skipBuffer;
};

#endif
