/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN26CHBLogFuncPropUnclassifiedC2EP16CHBLogFuncConfig=0x08186ecc _ZN13CHBParaStreamC1Ev=0x0809b87c _ZTV21CHBLogFuncDataChannel=0x09804a04 _ZN21CHBLogFuncDataChannelC1Et=0x08c6bfec */
#include "CHBLogFuncDataChannel.h"
#include "CHBLogFuncConfigManager.h"

CHBLogFuncDataChannel::CHBLogFuncDataChannel(unsigned short functionId)
    : CHBLogFuncPropUnclassified(CHBLogFuncConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          0, 0, 0, 0))
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = functionId;
    m_flags = SUPPORTS_STATUS;
    m_statusParams.append(&m_data);
}
