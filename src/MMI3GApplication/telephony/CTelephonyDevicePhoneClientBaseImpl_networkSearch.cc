/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK8CTelListIiEixEi=0x08073230 _ZN8CTelListIiE6resizeEiRKi=0x0806de7c _ZN16CNetworkProviderC1Ev=0x0907bb04 _ZN16CNetworkProviderD1Ev=0x08732350 _ZN20CNetworkProviderListC1Ev=0x087323d0 _ZN20CNetworkProviderListD1Ev=0x08732378 */

#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo d_09d06c18 __asm__("d_09d06c18");
extern const char s_09701548[] __asm__("s_09701548");
extern const char s_09701584[] __asm__("s_09701584");
extern const CHBTraceInfo d_09d06e64 __asm__("d_09d06e64");
extern const char s_09701618[] __asm__("s_09701618");
extern const char s_09701648[] __asm__("s_09701648");
extern const char s_09701690[] __asm__("s_09701690");
extern const char s_097016ec[] __asm__("s_097016ec");
extern const char s_097015c8[] __asm__("s_097015c8");

void CTelephonyDevicePhoneClientBaseImpl::responsePendingNetworkSearch(const CNetworkProviderList &providers, const int &result)
{
    CHBTrace trace(&d_09d06c18);
    if (m_pendingSearches.count() > 0) {
        if (trace.isEnabled(64))
            trace.debug(s_09701548, m_pendingSearches.count());
        const CTelList<int> &searches = m_pendingSearches;
        for (int i = 0; i < m_pendingSearches.count(); i++) {
            m_phone->setRequestId(searches[i]);
            m_phone->responseNetworkSearch(providers, result);
        }
        m_pendingSearches.resize(0, 0);
    } else {
        trace.error(s_09701584);
    }
}

void CTelephonyDevicePhoneClientBaseImpl::responseReadOperatorList(const int &result, const int count, const COperatorList &operators,
                                                                   const int &reason)
{
    CHBTrace trace(&d_09d06e64);
    trace.info(s_09701618, result, reason);
    CNetworkProviderList providers;
    if (result == 7) {
        trace.info(s_09701648);
        m_phone->responseAbortNetworkSearch(0);
        responsePendingNetworkSearch(providers, 0);
    } else if (result == 3 && reason == 23) {
        trace.info(s_09701690);
        responsePendingNetworkSearch(providers, 0);
    } else {
        for (int i = 0; i < count; i++) {
            CNetworkProvider provider;
            provider.setName(operators[i].m_name);
            provider.setCode(operators[i].m_code);
            switch (operators[i].m_state) {
            case 0:
                provider.m_state = 0;
                break;
            case 1:
                provider.m_state = 3;
                break;
            case 2:
                provider.m_state = 1;
                break;
            case 3:
                provider.m_state = 2;
                break;
            }
            if (trace.isEnabled(64))
                trace.debug(s_097016ec, provider.m_name.c_str(), provider.m_code.c_str(), provider.m_state);
            providers.append(provider);
        }
        trace.info(s_097015c8);
        responsePendingNetworkSearch(providers, convertResult(result));
    }
}
