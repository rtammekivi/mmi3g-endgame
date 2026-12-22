/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavDeviceStatusControlCtrl.h"

extern const CHBTraceInfo versionTrace __asm__("d_09a75eb8");
extern const CHBTraceInfo sendErrorTrace __asm__("d_09a75eac");
extern const char sendErrorText[] __asm__("s_0940b368");

void CNavDeviceStatusControlCtrl::updateVersion(const SNCUpdate &)
{
    CHBTrace trace(&versionTrace);
    CNavVersionProperty &version = m_fblock->version();
    const CNavVersionInfo &info = m_proxy->m_version;
    const CNavBuildInfo &build = info.m_build;
    version.setHardware(info.m_hardware);
    version.setMinor(info.m_minor);
    version.setRevision(info.m_revision);
    version.setMajor(info.m_major);
    version.setBuild(build.m_build);
    version.setDatabase(build.m_database);
    version.setBuildDate(build.m_buildDate);
    if (version.setDatabaseDate(build.m_databaseDate))
        version.send();
}

void CNavDeviceStatusControlCtrl::handleUserInterfaceLanguage(const SNCUpdate &)
{
    CSNCNavStatusControlProxy *proxy = m_proxy;
    m_device.responseNav_UserInterfaceLanguage(proxy->m_language, proxy->m_languageMode);
    proxy = 0;
}

void CNavDeviceStatusControlCtrl::handleDatabaseLanguage(const SNCUpdate &)
{
    CSNCNavStatusControlProxy *proxy = m_proxy;
    m_device.responseNav_DatabaseLanguage(proxy->m_language, proxy->m_languageMode);
    proxy = 0;
}

void CNavDeviceStatusControlCtrl::handleDatabaseInfo(const SNCUpdate &)
{
    CDatabaseInfoProperty &property = m_fblock->databaseInfo();
    CMostHandle handle = m_proxy->m_handle;
    int target = handle.target();
    int ok = property.setState(m_proxy->m_databaseInfoState);
    if (ok)
        ok = property.setText(CMostPayload(m_proxy->m_databaseInfo));
    if (ok) {
        if (target != 32767)
            property.setTarget(target);
        property.send();
    }
}

void CNavDeviceStatusControlCtrl::handleSelfTest(const SNCUpdate &)
{
    CSelfTestProperty &property = m_fblock->selfTest();
    if (property.setResult(m_proxy->m_selfTestResult)) {
        CMostHandle handle = m_proxy->m_handle;
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceStatusControlCtrl::handleDiagnosis(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    long long key = handle.key();
    CDiagnosisProperty &property = m_fblock->diagnosis();
    CHBString result = m_proxy->m_diagnosisResult;
    if (property.setResult(key, result))
        property.endSession(key);
}

void CNavDeviceStatusControlCtrl::handleDatabaseUpdate(const SNCUpdate &)
{
    CDatabaseUpdateProperty &property = m_fblock->databaseUpdate();
    CMostHandle handle = m_proxy->m_handle;
    int target = handle.target();
    if (property.setProgress(m_proxy->m_updateProgress[0]) && target != 32767) {
        property.setTarget(target);
        property.send();
    }
}

void CNavDeviceStatusControlCtrl::handleDatabaseActivation(const SNCUpdate &)
{
    CDatabaseActivationProperty &property = m_fblock->databaseActivation();
    CMostHandle handle = m_proxy->m_handle;
    int target = handle.target();
    if (property.setState(m_proxy->m_activationState) && target != 32767) {
        property.setTarget(target);
        property.send();
    }
}

void CNavDeviceStatusControlCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&sendErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000006:
        property = &m_fblock->diagnosis();
        break;
    case 0x80000000:
        property = &m_fblock->selfTest();
        break;
    case 0x80000008:
        property = &m_fblock->databaseUpdate();
        break;
    case 0x80000009:
        property = &m_fblock->databaseActivation();
        break;
    }
    if (property)
        property->sendError(handle, code, data);
    trace.info(sendErrorText, id, code, info);
}
