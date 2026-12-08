/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderSel __asm__("d_09cf9e50");

class CPMMEPlayerFolderCtrlSel {
public:
    void select(int arg) __asm__("FUN_087bfffc");
    void selectFirst(int arg) __asm__("FUN_087b9270");
    void selectNext(char *list, int arg) __asm__("FUN_087bfe64");

    char m_pad0[0x3a8];
    int m_current;
    char m_list[4];
};

void CPMMEPlayerFolderCtrlSel::select(int arg)
{
    CHBTrace trace(&traceFolderSel);
    if (m_current == 0)
        selectFirst(arg);
    else
        selectNext(m_list, arg);
}
