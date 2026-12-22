/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV12CGMmeMostDev=0x09971268 _ZTV19CGMmeMostSyncConfig=0x09972510 _ZN12CGMmeMostDevC1EPK18CGMmeMostDevConfig=0x08fe63d0 _ZN12CGMmeMostDevD2Ev=0x08fe6328 _ZN12CGMmeMostDevD1Ev=0x08fe6280 _ZN12CGMmeMostDevD0Ev=0x08fe6198 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN16CSpeechSubSystemC2ERK20CMostSubSystemConfig=0x081cb43c _ZN16CSpeechSubSystemD2Ev=0x0854a6f4 _ZN19CGMmeMostSyncConfigC1E19CSpeechSourceMapiPK18CGMmeMostDevConfig=0x08fe9030 _ZN19CGMmeMostSyncConfigC1ERK16CSpeechSourceMapiPK18CGMmeMostDevConfig=0x08fe9030 _ZN19CGMmeMostSyncConfigD1Ev=0x08fe9010 _ZN19CSpeechSourceMapC1ERKS_=0x081c4e1c _ZN19CSpeechSourceMapD1Ev=0x081c412c _ZN20CMostSubSystemConfigC2EiPKciRK16CSpeechSourceMap=0x081cbcec _ZN16CSpeechSourceMapC1ERKS_=0x081c4e1c _ZN16CSpeechSourceMapD1Ev=0x081c412c _ZN21CGDSPSinkDTCPExchangeC1EPvP17CDTCPSourceFblockPK18CGMmeMostDevConfig=0x08fe84c8 _ZThn20_N12CGMmeMostDevD1Ev=0x08fe6274 _ZThn20_N12CGMmeMostDevD0Ev=0x08fe618c _ZThn128_N12CGMmeMostDevD1Ev=0x08fe6268 _ZThn128_N12CGMmeMostDevD0Ev=0x08fe6180 _ZThn152_N12CGMmeMostDevD1Ev=0x08fe6258 _ZThn152_N12CGMmeMostDevD0Ev=0x08fe6170 _ZThn168_N12CGMmeMostDevD1Ev=0x08fe6248 _ZThn168_N12CGMmeMostDevD0Ev=0x08fe6160 _ZThn128_N12CGMmeMostDev9onMessageERK16CSpeechSyncEvent=0x08fe6080 _ZN12CGMmeMostDev9onMessageERK16CSpeechSyncEvent=0x08fe608c */
#include "CGMmeMostDev.h"

extern const CHBTraceInfo traceCGMmeMostDev __asm__("d_09d7ccf4");

extern const char sMmeDeviceActivated[] __asm__("s_09971394");
extern const char sMmeDeviceDeactivated[] __asm__("s_099713ac");
extern const char sAutoStatusErrorForFunction03x[] __asm__("s_099713c4");
extern const char sMmeMostDevGetDTCPRequiredD[] __asm__("s_099713e8");
extern const char sMmeMostDevGetIpcChannelToDsp[] __asm__("s_09971410");
extern const char sMmeMostDevGetIpcChannelFromDsp[] __asm__("s_0997143c");
extern const char sMmeMostDevDtcpDisabledByProjectFunctionalityDisabled[] __asm__("s_09971468");
extern const char sMmeMostDevGetResourceInfoMapSizeD[] __asm__("s_099714ac");
extern const char sMmeMostDevGetSyncDataSinkCountD[] __asm__("s_099714e0");
extern const char sMOSTSubSystem[] __asm__("s_09972548");

CGMmeMostDev::~CGMmeMostDev()
{
    CSpeechSubSystem *client = this;
    m_fblock->unregisterNotification(client);
    m_fblock->unregisterClient(client);
    if (m_exchange) {
        delete m_exchange;
        m_exchange = 0;
    }
}

CGMmeMostDev::CGMmeMostDev(const CGMmeMostDevConfig *config)
    : CSpeechSubSystem(CGMmeMostSyncConfig(config->resourceInfoMap(), config->instanceId(), config)), m_config(config),
      m_fblock((CDTCPSourceFblock *)m_messageFblock), m_exchange(0)
{
    CHBTrace trace(&traceCGMmeMostDev);
    trace.info(sMmeMostDevGetDTCPRequiredD, m_config->dtcpRequired());
    trace.info(sMmeMostDevGetIpcChannelToDsp, m_config->ipcChannelToDsp());
    trace.info(sMmeMostDevGetIpcChannelFromDsp, m_config->ipcChannelFromDsp());
    if (m_config->dtcpRequired() == 1)
        m_exchange = new CGDSPSinkDTCPExchange(this, m_fblock, m_config);
    else {
        trace.info(sMmeMostDevDtcpDisabledByProjectFunctionalityDisabled);
        resumeDevice();
    }
    m_fblock->registerClient(static_cast<CSpeechSubSystem *>(this));
    trace.info(sMmeMostDevGetResourceInfoMapSizeD, m_config->resourceInfoMap().size());
    trace.info(sMmeMostDevGetSyncDataSinkCountD, m_config->syncDataSinkCount());
    CDTCPSourceSyncDataInfo &property = m_fblock->m_syncDataInfo;
    property.setSourceCount(m_config->resourceInfoMap().size());
    property.setSinkCount(m_config->syncDataSinkCount());
    property.sendError();
}

CGMmeMostSyncConfig::CGMmeMostSyncConfig(const CSpeechSourceMap &resources, int id, const CGMmeMostDevConfig *config)
    : CMostSubSystemConfig(id, sMOSTSubSystem, 0, CSpeechSourceMap(resources)), m_config(config)
{
}

void CGMmeMostDev::onMessage(const CSpeechSyncEvent &event)
{
    CHBTrace trace(&traceCGMmeMostDev);
    switch (event.m_message.m_opType) {
    case 12:
        trace.info(sMmeDeviceActivated);
        CSpeechSubSystem::onMessage(event);
        break;
    case 13: {
        trace.info(sMmeDeviceDeactivated);
        CDTCPSourceProperty *property = &m_fblock->m_notification;
        property->cancel();
        CSpeechSubSystem::onMessage(event);
        break;
    }
    case 16:
        trace.warning(sAutoStatusErrorForFunction03x, event.m_message.m_functionId);
        break;
    default:
        CSpeechSubSystem::onMessage(event);
        break;
    }
}

