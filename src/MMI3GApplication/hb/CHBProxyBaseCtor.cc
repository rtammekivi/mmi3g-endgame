/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fstrict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBProxyEntryC2EPKc=0x080724d8 _ZN10CHBChannelC1ERKS_=0x08073d42 _ZN17CInterfaceVersionC1ERKS_=0x08084d7e _ZN21CHBProxySubscriptionsC1Eii=0x080936a0 _ZN12CHBProxyBaseC1EPKcRK10CHBChanneliPK12CHBProxyInfoPiS8_=0x080936c8 _ZTV12CHBProxyBase=0x093d78b4 */
#include "CHBProxyBase.h"

extern const CInterfaceVersion hbNoVersion __asm__("d_09a6b5e8");
extern const CHBChannel hbNoChannel __asm__("d_09a6b3b0");
extern const char proxyFile[] __asm__("s_093d78d0");

CHBProxyBase::CHBProxyBase(const char *key, const CHBChannel &channel, int capacity, const CHBProxyInfo *info,
                           int *attributeStates, int *responseStates)
    : CHBProxyEntry(key), m_16(0), m_address(createAddress(key)), m_channel(channel), m_version(hbNoVersion),
      m_versionState(0), m_subscriptions(0, capacity), m_references(0), m_info(info),
      m_attributeStates(attributeStates), m_responseStates(responseStates), m_connected(0)
{
    if (!(m_channel != hbNoChannel))
        hbAssertFailed(50, proxyFile);
    setAllStates(0);
}
