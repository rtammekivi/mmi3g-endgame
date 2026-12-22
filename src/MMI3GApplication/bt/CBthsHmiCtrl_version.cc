/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CBthsInfoC1Ev=0x0913f994 _ZN9CBthsInfoD1Ev=0x0913fa50 _ZN11SDeviceListC1ERKS_=0x080bbb08 _ZN12SProfileListC1ERKS_=0x0806c508 _ZN12SVersionInfoC1ERKS_=0x0882b3a0 _ZN12SVersionInfoD1Ev=0x08826210 _ZN12CBthsUpdaterC1EiRK12SVersionInfo=0x08831a60 _Znwj=0x0807e738 */
#include "CBthsHmiCtrlClass.h"

extern const char emptyText[] __asm__("d_09659cb8");

extern const CHBTraceInfo traceStartup __asm__("d_09cfcf14");
extern const char msgStartup[] __asm__("s_09659c90");

void CBthsHmiCtrl::startup(const unsigned char &bthsId)
{
    CHBTrace trace(&traceStartup);
    trace.info(msgStartup, bthsId);
    if (!m_request.m_started) {
        m_request.m_bthsNumber = bthsId;
        m_access.open(m_request.m_bthsNumber, emptyText);
        m_stub.notify(0xc000000a, 1);
        m_stub.notify(0xc0000002, 1);
        m_stub.notify(0xc0000000, 1);
        m_stub.notify(0xc0000001, 1);
        m_btStub.notify(0xc0000004, 1);
        m_prio.notify(0xc0000000, 1);
        m_stub.notify(0xc0000013, 1);
        m_cradle.requestVersion();
        m_request.m_started = 1;
    }
}

extern const CHBTraceInfo traceResponseGetCradleCount __asm__("d_09cfcab8");
extern const char msgResponseCradleCountValue[] __asm__("s_0965c5e8");
extern const char msgResponseCradleCount[] __asm__("s_0965c618");

void CBthsHmiCtrl::responseGetCradleCount(int count)
{
    CHBTrace trace(&traceResponseGetCradleCount);
    trace.info(msgResponseCradleCountValue, m_access.m_bthsId, count);
    if (count) {
        trace.info(msgResponseCradleCount, m_access.m_bthsId);
        if (m_access.m_bthsId == 2)
            m_updater = new CBthsUpdater(0, SVersionInfo(m_version));
        else
            m_updater = new CBthsUpdater(1, SVersionInfo(m_version));
        m_access.startUpdate(m_updater->m_update);
    }
}

SVersionInfo::SVersionInfo(const SVersionInfo &other)
    : m_0(other.m_0), m_text4(other.m_text4), m_text8(other.m_text8), m_textC(other.m_textC),
      m_text10(other.m_text10), m_text14(other.m_text14), m_text18(other.m_text18), m_text1c(other.m_text1c),
      m_text20(other.m_text20), m_devices(other.m_devices), m_profiles(other.m_profiles),
      m_services(other.m_services)
{
}

extern const CHBTraceInfo traceOnEventVersion __asm__("d_09cfcefc");
extern const char msgOnEventVersion[] __asm__("s_0965c904");
extern const char nameFormat[] __asm__("s_0965c928");
extern const char msgVersion[] __asm__("s_0965c930");

void CBthsHmiCtrl::onEventVersion(const SVersionInfo &version)
{
    CHBTrace trace(&traceOnEventVersion);
    trace.info(msgOnEventVersion, m_access.m_bthsId);
    CBthsInfo info;
    m_version = version;
    m_cradle.setBthsNumber(m_access.m_bthsId);
    info.m_name.format(nameFormat, m_access.m_bthsId);
    info.m_hardwareNumber = version.m_text8;
    info.m_versionNumber = version.m_textC;
    info.m_serialNumber = version.m_text18;
    info.m_systemName = version.m_text1c;
    info.m_softwareVersion = version.m_text14;
    info.m_partNumber = version.m_text4;
    bthsInfoEvent(info);
    if (trace.isEnabled(64))
        trace.debug(msgVersion, info.m_hardwareNumber.c_str(), info.m_versionNumber.c_str(),
                    info.m_serialNumber.c_str(), info.m_systemName.c_str(), info.m_softwareVersion.c_str(),
                    info.m_partNumber.c_str());
}
