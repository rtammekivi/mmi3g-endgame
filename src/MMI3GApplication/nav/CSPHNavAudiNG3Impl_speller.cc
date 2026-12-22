/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 */
#include "CSPHNavAudiNG3Impl.h"

void CSPHNavAudiNG3Impl::stopSpellerTask()
{
    int state = 0;
    m_speller->m_query.m_state = state;
    m_spellerTask.stop();
}
