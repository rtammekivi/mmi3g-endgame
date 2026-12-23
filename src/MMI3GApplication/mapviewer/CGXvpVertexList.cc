/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI11CGXvpVertexEC1Ei=0x08d5dfa4 _ZN7CHBListI11CGXvpVertexE7reserveEi=0x08d5d3a0 _Z10hbListCopyI11CGXvpVertexEvPT_PKS1_i=0x08d05600 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGXvpPicture.h"

template <> CHBList<CGXvpVertex>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new CGXvpVertex[m_capacity])), m_default()
{
}

template void CHBList<CGXvpVertex>::reserve(int n);
