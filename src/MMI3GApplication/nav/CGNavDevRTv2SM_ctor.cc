/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN12CGNavDevRTSMC2ERK9CHBStringP19CGNavDevApplication=0x08d70974 _ZN12CGNavDevRTSMD2Ev=0x08d6d124 _ZTV14CGNavDevRTv2SM=0x0983d1e8 _ZN15CGRouteTreeNodeC1Ei=0x08d878a8 _ZN15CGRouteTreeNodeD1Ev=0x08d878cc _ZN25CGNavDevUpdateNodeCommandC1EP26CGNavDevUpdateNodeListener=0x08d8e1f0 _ZN25CGNavDevUpdateNodeCommandD1Ev=0x08d8e1ac _ZN24CGNavDevDetailGetCommandC1EP25CGNavDevDetailGetListener=0x08d8d7f0 _ZN24CGNavDevDetailGetCommandD1Ev=0x08d8d748 _ZN7CHBListI24CGNavDevDetailGetCommandEC1Ev=0x08d69b7c _ZN7CHBListI24CGNavDevDetailGetCommandED1Ev=0x08d6997c _ZN7CHBListI10CGRouteJobEC1Ev=0x08d69360 _ZN7CHBListI10CGRouteJobED1Ev=0x08d699dc _ZN14CGNavDevRTv2SMC1EP19CGNavDevApplicationi=0x08d69b9c _ZN14CGNavDevRTv2SMD1Ev=0x08d69adc _ZN14CGNavDevRTv2SMD0Ev=0x08d69a34 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGNavDevRTv2SM.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4d4");
extern const char s_name[] __asm__("s_0983d8ac");

template <> CHBList<CGNavDevDetailGetCommand>::CHBList();
template <> CHBList<CGNavDevDetailGetCommand>::~CHBList();
template <> CHBList<CGRouteJob>::CHBList();
template <> CHBList<CGRouteJob>::~CHBList();

CGNavDevRTv2SM::CGNavDevRTv2SM(CGNavDevApplication *application, int options)
    : CGNavDevRTSM(CHBString(s_name), application), m_tree(-1), m_updateCommand(this), m_subtreeCommand(this), m_detailCommand(this),
      m_options(options)
{
    CHBTrace trace(&traceInfo);
}

CGNavDevRTv2SM::~CGNavDevRTv2SM()
{
}
