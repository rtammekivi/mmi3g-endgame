/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CHBMOSTServiceEntryC1Ev=0x080967a0 _ZTV19CHBMOSTServiceEntry=0x093d8020 _ZN21CHBMOSTServiceAddressC1Ev=0x08063a9c _ZN8CHBTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 */
#include "CHBMOSTServiceEntry.h"

CHBMOSTServiceEntry::CHBMOSTServiceEntry()
    : m_timer(0), m_requestedKey(0), m_12(-1), m_retryCount(0), m_state(1), m_24(0), m_power(1)
{
}

CHBMOSTServiceEntry &CHBMOSTServiceEntry::operator=(const CHBMOSTServiceEntry &other)
{
    if (this != &other) {
        if (m_timer) {
            m_timer->stop();
            delete m_timer;
        }
        m_timer = other.timer();
        m_24 = other.m_24;
        m_requestedKey = other.m_requestedKey;
        m_state = other.m_state;
        m_12 = other.m_12;
        m_retryCount = other.m_retryCount;
        unsigned short deviceId = other.m_address.deviceId();
        m_address.setDeviceId(deviceId);
        unsigned short fblockKey = other.m_address.fblockKey();
        m_address.setFBlockKey(fblockKey);
        unsigned short contextId = other.m_address.contextId();
        m_address.setContextId(contextId);
        int power = other.m_power;
        setPower(power);
        other.releaseTimer();
    }
    return *this;
}

CHBMOSTServiceEntry &CHBMOSTServiceEntry::assign(const CHBMOSTServiceAddress &address)
{
    m_timer = 0;
    m_24 = 0;
    m_requestedKey = 0;
    m_12 = -1;
    m_retryCount = 0;
    m_state = 1;
    m_address.setFBlockKey(address.fblockKey());
    m_address.setContextId(address.contextId());
    m_address.setDeviceId(address.deviceId());
    if (address.m_state == 0) {
        int power = 1;
        setPower(power);
    } else {
        int power = 0;
        setPower(power);
    }
    return *this;
}

int CHBMOSTServiceEntry::operator==(const CHBMOSTServiceEntry &other) const
{
    int result = 0;
    if (m_address.deviceId() == other.m_address.deviceId()
        && m_address.fblockKey() == other.m_address.fblockKey()
        && m_address.contextId() == other.m_address.contextId())
        result = 1;
    return result;
}
