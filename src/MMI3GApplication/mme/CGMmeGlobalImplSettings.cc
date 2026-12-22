/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 d_09a31390=0x09a31390 _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventD1Ev=0x083e33e8 _ZN14CSyncStateListC1Ev=0x083e4530 _ZN14CSyncStateListD1Ev=0x083e4554 */
#include "CGMmeDevCtrl.h"
#include "CGMmeGlobalImpl.h"

enum { ERROR_MME = 5, ERROR_SYNC = 6 };
enum { REASON_NOT_CONNECTED = 1, REASON_BUSY = 5, REASON_UNKNOWN_SYNC = 6 };
enum { API_BUSY = 10, API_TIMEOUT = 11 };

extern const unsigned syncPassMask __asm__("d_09933950");
extern const char sEncodings[] __asm__("s_094fe0dc");
extern const char sForcedEncoding[] __asm__("s_094fe100");
extern const char sDataPath[] __asm__("s_094fe114");

enum { EVENT_CONNECTION_LOST = 1001 };

void CGMmeGlobalImpl::updateSyncStates(const CMmeSyncStatus *entries, unsigned count)
{
    CSyncStateList states;
    for (unsigned i = 0; i < count; i++) {
        CSyncStateEntry state;
        state.m_mediaId = entries[i].m_mediaId;
        state.m_passesDone = entries[i].m_passesDone & syncPassMask;
        state.m_currentPass = entries[i].m_currentPass & syncPassMask;
        state.m_passesToDo = entries[i].m_passesToDo & syncPassMask;
        state.m_syncId = entries[i].m_syncId;
        states.append(state);
    }
    m_if.setSyncState(states);
}

void CGMmeGlobalImpl::handleError(int error, const int &type, const int &reason, const long long &data)
{
    if (error == 2) {
        CMmeEventMessage *message = createMmeEventMessage(CMmeEvent(EVENT_CONNECTION_LOST, 0));
        message->setReceiver(&m_devCtrl->receiver());
        message->post();
    } else if (type) {
        m_if.notifyError(type, reason, data);
    }
}

void CGMmeGlobalImpl::updateLocale()
{
    if (m_api->isConnected()) {
        char locale[8];
        int error = m_api->getLocale(locale);
        if (!error)
            m_if.setLocale(CHBString(locale));
        else
            handleError(error, ERROR_MME, 0, 0);
    }
}

void CGMmeGlobalImpl::setCppmKey(const CHBByteArray &key)
{
    m_cppmKey = key;
    if (m_api->isConnected()) {
        int error = m_api->setCppmKey(key.data(), key.size());
        if (error)
            handleError(error, ERROR_MME, 0, 0);
    }
}

void CGMmeGlobalImpl::setRegionCode(int region)
{
    m_regionCode = region;
    if (m_api->isConnected()) {
        int error = m_api->setDriveRegion(region);
        if (!error)
            m_if.setRegionCode(m_regionCode);
        else
            handleError(error, ERROR_MME, 0, 0);
    } else {
        m_if.setRegionCode(region);
    }
}

void CGMmeGlobalImpl::setLocale(const CHBString &locale)
{
    m_locale = locale;
    if (m_api->isConnected()) {
        int error = m_api->setLocale(m_locale.c_str());
        if (!error)
            updateLocale();
        else
            handleError(error, ERROR_MME, 0, 0);
    } else {
        m_if.setLocale(m_locale);
    }
}

void CGMmeGlobalImpl::setEncodings(const CEncodingList &forcedEncodings, const CHBString &fallbackEncoding)
{
    m_forcedEncodings = forcedEncodings;
    m_fallbackEncoding = fallbackEncoding;
    if (m_api->isConnected()) {
        CHBString configuration;
        CHBString option;
        configuration.format(sEncodings, fallbackEncoding.c_str(), m_devCtrl->config()->alwaysUseIcu());
        for (int i = 0; i < forcedEncodings.count(); i++) {
            option.format(sForcedEncoding, forcedEncodings[i].c_str());
            configuration.append(option);
        }
        option.format(sDataPath, m_devCtrl->config()->m_icuDataFile.c_str());
        configuration.append(option);
        int error = m_api->setupCharConvert(configuration, 1);
        if (error)
            handleError(error, ERROR_MME, 0, 0);
    }
}

void CGMmeGlobalImpl::onConnected(int connected)
{
    if (connected) {
        if (m_locale.length())
            setLocale(m_locale);
        else
            updateLocale();
        if (m_regionCode != -1)
            setRegionCode(m_regionCode);
        if (m_cppmKey.size())
            setCppmKey(m_cppmKey);
        if (m_fallbackEncoding.length())
            setEncodings(m_forcedEncodings, m_fallbackEncoding);
        CMmeSyncStatus entries[8];
        unsigned count;
        int error = m_api->getSyncStatus(entries, &count);
        if (!error)
            updateSyncStates(entries, count);
    } else {
        m_if.sendError(0xc0000000);
        m_syncIds.clear();
    }
}
