/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/irc */
/* asmtree-syms: _ZN25CRemoteStringPairPropertyC1Ev=0x09213cec _ZN19CHBLogFuncPropArrayC2EP16CHBLogFuncConfig=0x08186f54 _ZN13CHBParaStringC1ERK9CHBStringiiiii=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV25CRemoteStringPairProperty=0x099e3270 */
#include "CRemoteStringPairProperty.h"

CRemoteStringPairProperty::CRemoteStringPairProperty()
    : CHBLogFuncPropArray(defaultConfig(mostConfigManager())), m_first(CHBString(), 30, 0, 0, 0, 63),
      m_second(CHBString(), 30, 0, 0, 0, 63)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 1249;
    m_size = 2;
    m_flags = 0x9003;
    m_statusParams.setCount(1);
    m_statusParams.append(&m_first);
    m_statusParams.append(&m_second);
    m_setParams.setCount(1);
    m_setParams.append(&m_first);
    m_setParams.append(&m_second);
    m_setGetParams.setCount(0);
    m_setMask.resize(m_size, 0);
    m_getMask.resize(m_size, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}
