/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceSetPlaybackOffset __asm__("d_09cf8770");
extern const char sNoPrefix[] __asm__("s_095f060c");
extern const char sNoTitleInfo[] __asm__("s_095f08a4");

void CPIPodPlayerPresCtrl::setPlaybackOffset(int offset)
{
    CHBString title;
    int kind;
    int folder;
    int index;
    m_iPod.mapper().split(m_model->folderPath().last().m_id, kind, folder, index);
    m_entryID = m_iPod.mapper().entryID(offset, index, 0);
    m_position = 0;
    getFileName(m_entryID, CHBString(sNoPrefix), m_fileName);
    if (!m_iPod.getTitleInfo(m_entryID, title, m_folderName)) {
        CHBTrace trace(&traceSetPlaybackOffset);
        trace.warning(sNoTitleInfo, m_entryID);
    }
}
