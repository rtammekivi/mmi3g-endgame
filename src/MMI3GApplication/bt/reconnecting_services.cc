/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CReconnectElementC1Ev=0x08809d7c _ZN7CHBListI17CReconnectElementEC1Ev=0x0880f6a8 _ZN7CHBListI17CReconnectElementED1Ev=0x0880f79c _ZN7CHBListI17CReconnectElementEixEi=0x0880f930 _ZNK7CHBListI17CReconnectElementEixEi=0x0880fe00 _ZN7CHBListI17CReconnectElementE6removeEii=0x08810390 _Z10hbListCopyI17CReconnectElementEvPT_PKS1_i=0x08810878 _ZN7CHBListI17CReconnectElementE7reserveEi=0x088108f4 _ZN7CHBListI17CReconnectElementE6resizeEiRKS0_=0x088109c0 _ZN7CHBListI17CReconnectElementE5clearEv=0x08810a44 _ZN7CHBListI17CReconnectElementE6insertEiiPKS0_=0x08810c40 _ZN7CHBListI17CReconnectElementE6appendERKS0_=0x08810da8 _ZN7CHBListI25CBTConnectionHistoryEntryEC1Ev=0x0847fc84 _ZN7CHBListI25CBTConnectionHistoryEntryEixEi=0x0880fc38 _ZN7CHBListI15CBTPairedDeviceEC1Ev=0x087f5a18 _ZN7CHBListI15CBTPairedDeviceEixEi=0x087f87b4 _ZTV21CReconnectListHandler=0x09650c4c _ZN21CReconnectListHandlerC1Ev=0x0880f8b4 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

extern const CHBTraceInfo traceFetchReconnectingServices __asm__("d_09cfc204");
extern const char msgFetchServices[] __asm__("s_09650fb4");

template <> CReconnectElement &CHBList<CReconnectElement>::operator[](int i);

int CReconnectListHandler::fetchReconnectingServices()
{
    unsigned services = 0;
    CHBTrace trace(&traceFetchReconnectingServices);
    for (int i = 0; i < mList1.count(); i++)
        services |= mList1[i].service;
    for (int i = 0; i < mList2.count(); i++)
        services |= mList2[i].service;
    for (int i = 0; i < mList31.count(); i++)
        services |= mList31[i].service;
    for (int i = 0; i < mList32.count(); i++)
        services |= mList32[i].service;
    trace.info(msgFetchServices, services);
    return services;
}
