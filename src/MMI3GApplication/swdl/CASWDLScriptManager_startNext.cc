/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZNK7CHBListI11CSwdlScriptEixEi=0x086398e0 */
#include "CASWDLScriptManager.h"

int CASWDLScriptManager::startNext()
{
    const CHBList<CSwdlScript> *list = &m_preScripts;
    if (!m_pre)
        list = &m_postScripts;
    while (m_index < list->count()) {
        if (startScript((*list)[m_index]))
            goto started;
        m_index++;
    }
    goto done;
started:
    if (m_index < list->count())
        return 1;
done:
    return 0;
}
