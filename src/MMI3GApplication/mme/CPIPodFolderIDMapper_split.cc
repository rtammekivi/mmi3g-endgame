/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceSplit __asm__("d_09cf8aac");
extern const char msgSplit[] __asm__("s_095f4f58");

void CPIPodFolderIDMapper::split(const long long &id, int &offset, int &parent, int &sequence)
{
    CHBTrace trace(&traceSplit);
    offset = id & 0xffffff;
    parent = (id >> 24) & 0xffffff;
    sequence = 0;
    for (int i = 0; i < m_folders.count(); i++) {
        if (m_folders[i].m_id == id)
            sequence = m_folders[i].m_sequence;
    }
    trace.info(msgSplit, id, offset, parent, sequence);
}
