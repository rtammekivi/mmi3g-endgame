/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetMode __asm__("d_09cf9c84");
extern const char nameModeOn[] __asm__("s_0960c56c");
extern const char nameModeOff[] __asm__("s_0960c574");
extern const char msgSetModeA[] __asm__("s_0960cf80");
extern const char msgSetModeB[] __asm__("s_0960cfac");
extern const char msgSetModeC[] __asm__("s_0960cfe0");

struct CPMMEFolderModeSub {
    char m_pad0[32];
    int m_mode;
};

struct CPMMEFolderModeArea {
    void reset() __asm__("FUN_087b4814");

    char m_pad0[52];
    int m_flag;
};

class CPMMEPlayerFolderCtrlSetMode {
public:
    void setMode(int mode) __asm__("FUN_087b50ec");
    void prepare() __asm__("FUN_087b2b1c");
    void start() __asm__("FUN_087b4ecc");

    char m_pad0[124];
    CPMMEFolderModeSub m_sub;
    char m_pad164[0xa4 - 124 - sizeof(CPMMEFolderModeSub)];
    CPMMEFolderModeArea m_area;
};

void CPMMEPlayerFolderCtrlSetMode::setMode(int mode)
{
    CHBTrace trace(&traceSetMode);
    trace.info(msgSetModeA, mode ? nameModeOn : nameModeOff);
    if (mode != m_sub.m_mode) {
        m_sub.m_mode = mode;
        if (mode == 1) {
            trace.info(msgSetModeB);
            prepare();
            m_area.m_flag = mode;
            start();
        } else {
            CPMMEFolderModeArea *area = &m_area;
            area->reset();
            area->m_flag = 0;
            trace.info(msgSetModeC);
        }
    }
}
