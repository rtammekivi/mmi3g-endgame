/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBLogFuncConfigC1Ejijjjijijijijijijjji=0x08c6d1f4 _ZN16CHBLogFuncConfigC1ERKS_=0x08c6d298 _ZTV16CHBLogFuncConfig=0x09804b28 */
#include "CHBLogFuncBase.h"

CHBLogFuncConfig::CHBLogFuncConfig(unsigned notificationTimeout, int maxNotifications, unsigned timeout,
    unsigned methodTimeout, unsigned timeout40, int retries40, unsigned timeout41, int retries41, unsigned timeout42,
    int retries42, unsigned timeout7, int retries7, unsigned timeout6, int retries6, unsigned busyTimeout,
    int maxBusyRetries, unsigned p68, unsigned p72, unsigned retryTimeout, int maxRetries)
    : m_notificationTimeout(notificationTimeout), m_maxNotifications(maxNotifications), m_timeout(timeout),
      m_methodTimeout(methodTimeout), m_timeout40(timeout40), m_retries40(retries40), m_timeout41(timeout41),
      m_retries41(retries41), m_timeout42(timeout42), m_retries42(retries42), m_timeout7(timeout7),
      m_retries7(retries7), m_timeout6(timeout6), m_retries6(retries6), m_busyTimeout(busyTimeout),
      m_maxBusyRetries(maxBusyRetries), m_68(p68), m_72(p72), m_retryTimeout(retryTimeout), m_maxRetries(maxRetries),
      m_references(0)
{
}

CHBLogFuncConfig::CHBLogFuncConfig(const CHBLogFuncConfig &other)
    : m_notificationTimeout(other.m_notificationTimeout), m_maxNotifications(other.m_maxNotifications),
      m_timeout(other.m_timeout), m_methodTimeout(other.m_methodTimeout), m_timeout40(other.m_timeout40),
      m_retries40(other.m_retries40), m_timeout41(other.m_timeout41), m_retries41(other.m_retries41),
      m_timeout42(other.m_timeout42), m_retries42(other.m_retries42), m_timeout7(other.m_timeout7),
      m_retries7(other.m_retries7), m_timeout6(other.m_timeout6), m_retries6(other.m_retries6),
      m_busyTimeout(other.m_busyTimeout), m_maxBusyRetries(other.m_maxBusyRetries), m_68(other.m_68), m_72(other.m_72),
      m_retryTimeout(other.m_retryTimeout), m_maxRetries(other.m_maxRetries), m_references(other.m_references)
{
}

int CHBLogFuncConfig::isGreater(const CHBLogFuncConfig &other) const
{
    if (m_notificationTimeout != other.m_notificationTimeout)
        return m_notificationTimeout > other.m_notificationTimeout;
    if (m_maxNotifications != other.m_maxNotifications)
        return m_maxNotifications > other.m_maxNotifications;
    if (m_timeout != other.m_timeout)
        return m_timeout > other.m_timeout;
    if (m_methodTimeout != other.m_methodTimeout)
        return m_methodTimeout > other.m_methodTimeout;
    if (m_timeout40 != other.m_timeout40)
        return m_timeout40 > other.m_timeout40;
    if (m_retries40 != other.m_retries40)
        return m_retries40 > other.m_retries40;
    if (m_timeout41 != other.m_timeout41)
        return m_timeout41 > other.m_timeout41;
    if (m_retries41 != other.m_retries41)
        return m_retries41 > other.m_retries41;
    if (m_timeout42 != other.m_timeout42)
        return m_timeout42 > other.m_timeout42;
    if (m_retries42 != other.m_retries42)
        return m_retries42 > other.m_retries42;
    if (m_timeout7 != other.m_timeout7)
        return m_timeout7 > other.m_timeout7;
    if (m_retries7 != other.m_retries7)
        return m_retries7 > other.m_retries7;
    if (m_timeout6 != other.m_timeout6)
        return m_timeout6 > other.m_timeout6;
    if (m_retries6 != other.m_retries6)
        return m_retries6 > other.m_retries6;
    if (m_busyTimeout != other.m_busyTimeout)
        return m_busyTimeout > other.m_busyTimeout;
    if (m_maxBusyRetries != other.m_maxBusyRetries)
        return m_maxBusyRetries > other.m_maxBusyRetries;
    if (m_68 != other.m_68)
        return m_68 > other.m_68;
    if (m_72 != other.m_72)
        return m_72 > other.m_72;
    if (m_retryTimeout != other.m_retryTimeout)
        return m_retryTimeout > other.m_retryTimeout;
    return 0;
}
