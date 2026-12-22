/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN20CHBProxySubscriptionC1EjiP16CHBProxyListener=0x08092ee4 _ZN24CHBProxySubscriptionListC1Ei=0x0809362c */
#include "CHBProxyBase.h"

CHBProxySubscriptionList::CHBProxySubscriptionList(int capacity)
    : CHBProxySubscriptionListBase(capacity), m_data(new CHBProxySubscription[m_capacity])
{
}
