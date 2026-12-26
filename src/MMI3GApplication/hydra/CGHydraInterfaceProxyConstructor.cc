/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN16CHBProxyEndpointC2EPKcS1_iPKvPiS4_=0x080936c8 _ZN21CGHydraInterfaceProxyC1EPKcS1_=0x08c89af8 _ZTV21CGHydraInterfaceProxy=0x0980aaa0 _ZN7CHBListI11CGLayerInfoEC1Ev=0x08c87b04 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListI15SGElementHandleEC1Ev=0x080af630 _ZN7CHBListI13SGElementTextEC1Ev=0x08c89ae4 */
#include "CGHydraInterfaceProxy.h"

enum { HydraAttributeAmount = 29 };

CGHydraInterfaceProxy::CGHydraInterfaceProxy(const char *client, const char *server)
    : CHBProxyEndpoint(client, server, HydraAttributeAmount, getHydraInterfaceDescription(), &m_layersState, m_604)
{
}
