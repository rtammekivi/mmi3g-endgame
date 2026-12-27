/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI13SGRouteChangeEC1Ei=0x08c99018 _ZN10SGMrdStateC1Ev=0x08c9908c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbMostRouteProvider.h"

template <> CHBList<SGRouteChange>::~CHBList();
template CHBList<SGRouteChange>::CHBList(int capacity);

SGMrdState::SGMrdState()
    : m_changes(4), m_option(0), m_isProcessing(0), m_isRequestPending(0), m_index(0), m_76(0), m_handle(0),
      m_timeouts(0), m_retries(0)
{
}
