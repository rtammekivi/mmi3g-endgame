/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN25CSGPersistencyServiceImplC2Ev=0x08527134 _ZN25CSGPersistencyServiceImplD2Ev=0x08527160 _ZTV25CPersistencySysCtrlClient=0x0954edf0 _ZN25CPersistencySysCtrlClientC1ERK9CHBStringP35CPersistencySysCtrlClientDataMapper=0x08523eb4 _ZN25CPersistencySysCtrlClientC1EP35CPersistencySysCtrlClientDataMapper=0x08523f3c _ZN25CPersistencySysCtrlClientD1Ev=0x08523fc4 _ZN25CPersistencySysCtrlClientD0Ev=0x08524038 */
#include "CPersistencySysCtrlClient.h"

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf5f0");
extern const char sCtor[] __asm__("s_0954ee28");
extern const char sCopyCtor[] __asm__("s_0954ee40");
extern const char sDtor[] __asm__("s_0954ee5c");
extern const char sRequestProfileData[] __asm__("s_0954ee6c");
extern const char sRequestGeneralData[] __asm__("s_0954eeac");

const char *const &defaultClientName() __asm__("FUN_0804d424");

CPersistencySysCtrlClient::CPersistencySysCtrlClient(const CHBString &name, CPersistencySysCtrlClientDataMapper *mapper)
    : m_mapper(mapper), m_name(name)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sCtor, m_name.c_str());
    m_mapper->registerClient(m_name);
}

CPersistencySysCtrlClient::CPersistencySysCtrlClient(CPersistencySysCtrlClientDataMapper *mapper)
    : m_mapper(mapper), m_name(defaultClientName())
{
    CHBTrace trace(&tiGlobal);
    trace.info(sCopyCtor, m_name.c_str());
    m_mapper->registerClient(m_name);
}

CPersistencySysCtrlClient::~CPersistencySysCtrlClient()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sDtor, m_name.c_str());
    m_mapper = 0;
}

void CPersistencySysCtrlClient::requestProfileData(const unsigned char &setId, const CPersistencyVersion &version,
                                                   const CHBByteStream &data)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sRequestProfileData, m_name.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size());
    m_mapper->requestProfileData(setId, version, data);
}

void CPersistencySysCtrlClient::requestGeneralData(const unsigned char &setId, const CPersistencyVersion &version,
                                                   const CHBByteStream &data)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sRequestGeneralData, m_name.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size());
    m_mapper->requestGeneralData(setId, version, data);
}
