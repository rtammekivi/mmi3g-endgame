/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fstrict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBProxyEntryC2EPKc=0x0804c1d4 _ZN15CHBProxyAddressC1ERKS_=0x0804be1c _ZN10CHBChannelC1ERKS_=0x0804c9ca _ZN17CInterfaceVersionC1ERKS_=0x0805b35a _ZN21CHBProxySubscriptionsC1Eii=0x080721cc _ZN12CHBProxyBaseC1EPKcRK10CHBChanneliPK12CHBProxyInfoPiS8_=0x080721f4 _ZTV12CHBProxyBase=0x0807dc00 */
#include "CHBProxyBase.h"

extern const CInterfaceVersion hbNoVersion __asm__("d_0808073c");
extern const CHBChannel hbNoChannel __asm__("d_08080504");

CHBProxyBase::CHBProxyBase(const char *key, const CHBChannel &channel, int capacity, const CHBProxyInfo *info,
                           int *attributeStates, int *responseStates)
    : CHBProxyEntry(key), m_16(0), m_address(createAddress(key)), m_channel(channel), m_version(hbNoVersion),
      m_versionState(0), m_subscriptions(0, capacity), m_references(0), m_info(info),
      m_attributeStates(attributeStates), m_responseStates(responseStates), m_connected(0)
{
    if (!(m_channel != hbNoChannel))
        hbAssertFailed(50, "CHBProxyBase.cpp");
    setAllStates(0);
}
