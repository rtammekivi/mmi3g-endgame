/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CPIPodCtrl.h"

extern const CHBTraceInfo traceSkipFolderState __asm__("d_09cf9db0");
extern const char msgSkipFolderState[] __asm__("s_0960d90c");
extern const char nameSkipFolderOn[] __asm__("s_0960d8fc");
extern const char nameSkipFolderOff[] __asm__("s_0960d904");

void skipFolderClearList(void *list) __asm__("FUN_087b635c");
void skipFolderClearPlaylist(void *playlist) __asm__("FUN_087781e0");

struct CPIPodSkipFolderSub {
    char m_pad0[12];
    CPIPodMapper *m_mapper;
    int m_16;
    int m_state;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    long long m_40;
};

struct CPIPodSkipFolderState {
    void reset() __asm__("FUN_087b6398");
    void setState(int state) __asm__("FUN_087b6414");

    char m_pad0[36];
    char m_entry[124 - 36];
    CPIPodSkipFolderSub m_sub;
    char m_playlist[0xd4 - 0xac];
    char m_list[4];
};

void CPIPodSkipFolderState::reset()
{
    m_sub.m_16 = 0;
    skipFolderClearList(m_list);
    m_sub.m_40 = 0;
    m_sub.m_28 = 0;
    m_sub.m_24 = 0;
    skipFolderClearPlaylist(m_playlist);
    if (m_sub.m_36 == 3) {
        m_sub.m_36 = 2;
        m_sub.m_mapper->detach(m_entry, &m_sub.m_32);
    }
}

void CPIPodSkipFolderState::setState(int state)
{
    if (m_sub.m_state != state) {
        CHBTrace trace(&traceSkipFolderState);
        trace.info(msgSkipFolderState, state == 1 ? nameSkipFolderOn : nameSkipFolderOff);
        m_sub.m_state = state;
        if (!state)
            reset();
    }
}
