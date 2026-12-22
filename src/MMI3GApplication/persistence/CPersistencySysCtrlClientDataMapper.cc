/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN25CPersistencyProxyListenerD2Ev=0x08529e04 _ZTV35CPersistencySysCtrlClientDataMapper=0x0954e650 _ZN35CPersistencySysCtrlClientDataMapperD2Ev=0x085237d8 _ZN35CPersistencySysCtrlClientDataMapperD1Ev=0x08523868 _ZN35CPersistencySysCtrlClientDataMapperD0Ev=0x085238f8 */
#include "CPersistencySysCtrlClientDataMapper.h"

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf5e4");
extern const char sRoleName[] __asm__("s_0954e68c");
extern const char sDtor[] __asm__("s_0954e684");
extern const char sRegister[] __asm__("s_0954e6a0");
extern const char sNoName[] __asm__("s_0954e6c8");
extern const char sNoProxy[] __asm__("s_0954e6cc");
extern const char sProxyExists[] __asm__("s_0954e710");
extern const char sNoClientName[] __asm__("s_0954e76c");
extern const char sStoreGeneral[] __asm__("s_0954e7b4");
extern const char sStoreGeneralNoProxy[] __asm__("s_0954e7e8");
extern const char sStoreProfile[] __asm__("s_0954e81c");
extern const char sStoreProfileNoProxy[] __asm__("s_0954e850");
extern const char sRequestStoreGeneralData[] __asm__("s_0954e934");
extern const char sRequestStoreProfileData[] __asm__("s_0954e994");
extern const char sRequestRegisterClient[] __asm__("s_0954e9f4");
extern const char sRequestUnregisterClient[] __asm__("s_0954ea54");
extern const char sRequestGetGeneralData[] __asm__("s_0954eab4");
extern const char sRequestGetProfileData[] __asm__("s_0954eb14");
extern const char sResponseStoreGeneralData[] __asm__("s_0954eb74");
extern const char sResponseStoreProfileData[] __asm__("s_0954ebd4");
extern const char sAvailable[] __asm__("s_0954ec34");
extern const char sImplVersion[] __asm__("s_0954ec88");
extern const char sNop[] __asm__("s_0954ecdc");
extern const char sUnexpected[] __asm__("s_0954ed28");

CPersistencySysCtrlClientDataMapper::~CPersistencySysCtrlClientDataMapper()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sDtor, m_name.c_str());
    if (m_proxy) {
        m_proxy->removeListener(m_name);
        CPersistencyProxy::releaseProxy(sRoleName);
        m_proxy = 0;
    }
}

void CPersistencySysCtrlClientDataMapper::registerClient(const CHBString &name)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sRegister, name.c_str());
    if (name != sNoName) {
        m_name = name;
        if (!m_proxy) {
            m_proxy = CPersistencyProxy::getProxy(sRoleName);
            if (m_proxy)
                m_proxy->addListener(m_name);
            else
                trace.error(sNoProxy, m_name.c_str());
        } else {
            trace.error(sProxyExists, m_name.c_str());
        }
    } else {
        trace.error(sNoClientName, name.c_str());
    }
}

int CPersistencySysCtrlClientDataMapper::storeGeneralData(int setId, const CPersistencyVersion &version,
                                                          const CHBByteStream &data, const int &access, const int &mode)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStoreGeneral, m_name.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size(), access, mode);
    int result = 0;
    if (m_proxy)
        result = m_proxy->requestStoreGeneralData(this, m_name, setId, version, data, access, mode);
    else
        trace.error(sStoreGeneralNoProxy, m_name.c_str());
    return result;
}

int CPersistencySysCtrlClientDataMapper::storeProfileData(int setId, const CPersistencyVersion &version,
                                                          const CHBByteStream &data, const int &access, const int &mode)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStoreProfile, m_name.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size(), access, mode);
    int result = 0;
    if (m_proxy)
        result = m_proxy->requestStoreProfileData(this, m_name, setId, version, data, access, mode);
    else
        trace.error(sStoreProfileNoProxy, m_name.c_str());
    return result;
}

void CPersistencySysCtrlClientDataMapper::traceUpdate(const CHBMessage *msg)
{
    CHBTrace trace(&tiGlobal);
    switch (msg->updateId()) {
    case 0:
        trace.info(sRequestStoreGeneralData, m_name.c_str());
        break;
    case 1:
        trace.info(sRequestStoreProfileData, m_name.c_str());
        break;
    case 2:
        trace.info(sRequestRegisterClient, m_name.c_str());
        break;
    case 3:
        trace.info(sRequestUnregisterClient, m_name.c_str());
        break;
    case 4:
        trace.info(sRequestGetGeneralData, m_name.c_str());
        break;
    case 5:
        trace.info(sRequestGetProfileData, m_name.c_str());
        break;
    case 0x80000000:
        trace.info(sResponseStoreGeneralData, m_name.c_str());
        break;
    case 0x80000001:
        trace.info(sResponseStoreProfileData, m_name.c_str());
        break;
    case 0xc0000000:
        trace.info(sAvailable, m_name.c_str());
        break;
    case 0xfffffffe:
        trace.info(sImplVersion, m_name.c_str());
        break;
    case 0xffffffff:
        trace.info(sNop, m_name.c_str());
        break;
    default:
        trace.info(sUnexpected, m_name.c_str(), msg->updateId());
        break;
    }
}
