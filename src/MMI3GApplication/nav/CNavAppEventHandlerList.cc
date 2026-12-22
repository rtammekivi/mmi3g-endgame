/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CNavAppListenerC2Ev=0x08178e28 _ZN15CNavAppListenerD2Ev=0x08178e4c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN19CNavAppEventHandlerI18CNavPositionClientEC1EPS0_MS0_FvRK12CNavAppEventEi=0x08dc6ed4 _ZN19CNavAppEventHandlerI18CNavPositionClientED1Ev=0x08dc6f14 _ZN19CNavAppEventHandlerI18CNavPositionClientEC1Ev=0x08dc6fb4 _ZN19CNavAppEventHandlerI18CNavPositionClientED0Ev=0x08dc701c _ZN19CNavAppEventHandlerI18CNavPositionClientEaSERKS1_=0x08dc7dfc _Z10hbListCopyI19CNavAppEventHandlerI18CNavPositionClientEEvPT_PKS3_i=0x08dc7e1c _ZN7CHBListI19CNavAppEventHandlerI18CNavPositionClientEE6insertEiiPKS2_=0x08dc7e98 _ZTV19CNavAppEventHandlerI18CNavPositionClientE=0x09851234 */
#include "CNavAppEventHandler.h"
#include "CHBList.h"

void *operator new[](unsigned) throw();
void operator delete(void *);
void operator delete[](void *);

class CNavPositionClient;

template CNavAppEventHandler<CNavPositionClient>::CNavAppEventHandler();
template CNavAppEventHandler<CNavPositionClient>::CNavAppEventHandler(CNavPositionClient *target, Handler handler, int id);
template CNavAppEventHandler<CNavPositionClient>::~CNavAppEventHandler();
template void CNavAppEventHandler<CNavPositionClient>::operator=(const CNavAppEventHandler &other);
template void CHBList<CNavAppEventHandler<CNavPositionClient> >::insert(int index, int n, const CNavAppEventHandler<CNavPositionClient> *values);
