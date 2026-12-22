/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CHBMOSTDeviceStubC2Ev=0x08c55ea4 _ZN17CHBMOSTDeviceStubD2Ev=0x08c55ed0 _ZN16CSpeechSubSystemC2ERK20CMostSubSystemConfig=0x081cb43c _ZN16CSpeechSubSystemD2Ev=0x0854a6f4 _ZN25CSpeechSubSystemConfigPtrC1Ei=0x089de660 _ZN25CSpeechSubSystemConfigPtrD1Ev=0x089de46c _ZN22CSpeechSubSystemConfigC1EiPKci16CSpeechSourceMap=0x089de600 _ZN20CMostSubSystemConfigC2EiPKciRK16CSpeechSourceMap=0x081cbcec _ZN16CSpeechSourceMapC1Ev=0x081c419c _ZN16CSpeechSourceMapC1ERKS_=0x081c4e1c _ZN16CSpeechSourceMapD1Ev=0x081c412c _ZN13CSpeechSourceC1ERK9CHBStringiS2_iii=0x081c3bcc _ZN13CSpeechSourceD1Ev=0x081c3cc4 _ZTV14CGSpeechIOImpl=0x09724c9c _ZTV22CSpeechSubSystemConfig=0x09724fd8 _ZN14CGSpeechIOImplC1Ev=0x089de2f4 _ZN14CGSpeechIOImplD1Ev=0x089de264 _ZN14CGSpeechIOImplD0Ev=0x089de194 _ZdlPv=0x0807e414 */
#include "CGSpeechIOImpl.h"

int hbStrcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
int speechFblockId() __asm__("FUN_0897a554");
unsigned speechSourceCount() __asm__("FUN_0897a564");
const char *speechSourceName(int source) __asm__("FUN_0897a574");
extern const char connectRetry[] __asm__("s_09724da8");
extern const char connectUnknown[] __asm__("s_09724df8");
extern const char connectNoStatus[] __asm__("s_09724e40");
extern const char disconnectRetry[] __asm__("s_09724e90");
extern const char disconnectUnknown[] __asm__("s_09724ee4");
extern const char disconnectNoStatus[] __asm__("s_09724f30");
extern const char proxyName[] __asm__("s_09724f84");

static inline CSpeechSubSystem *subSystemOf(CGSpeechIOImpl *self)
{
    return self;
}

void CGSpeechIOImpl::processConnectSync(const CMostMessage &msg)
{
    CHBTrace trace(&speechTrace);
    CSpeechConnectSyncProperty &property = m_fblock->connectSync;
    property.setReceiver(msg.m_sender);
    property.setPending(0);
    property.setOk();
    if (msg.m_opType == 8) {
        if (property.source() == 0 || speechSourceCount() < property.source()) {
            property.setOpType(6);
            property.setData(property.source());
            property.send();
        } else if (m_busy == 1) {
            property.setOpType(64);
            property.setData(property.source());
            property.send();
        } else {
            m_busy = 1;
            m_proxy->connect(static_cast<CSpeechSubSystemSync *>(this), CHBString(speechSourceName(property.source())), property.sink(), CMostPayload());
        }
    } else {
        property.setOpType(4);
        property.setData(msg.m_opType);
        property.send();
    }
}

void CGSpeechIOImpl::processDisconnectSync(const CMostMessage &msg)
{
    CHBTrace trace(&speechTrace);
    CSpeechDisconnectSyncProperty &property = m_fblock->disconnectSync;
    property.setReceiver(msg.m_sender);
    property.setPending(0);
    property.setOk();
    if (msg.m_opType == 8) {
        if (property.source() == 0 || speechSourceCount() < property.source()) {
            property.setOpType(6);
            property.setData(property.source());
            property.send();
        } else if (m_busy == 1) {
            property.setOpType(64);
            property.setData(property.source());
            property.send();
        } else {
            m_busy = 1;
            m_proxy->disconnect(static_cast<CSpeechSubSystemSync *>(this), CHBString(speechSourceName(property.source())));
        }
    } else {
        property.setOpType(4);
        property.setData(msg.m_opType);
        property.send();
    }
}

void CGSpeechIOImpl::onMessage(const CSpeechSyncEvent &event)
{
    CHBTrace trace(&speechTrace);
    const CMostMessage &msg = event.m_message;
    if (msg.m_opType < 12 || msg.m_opType > 14) {
        switch (msg.m_functionId) {
        case 0x111:
            processConnectSync(msg);
            break;
        case 0x112:
            processDisconnectSync(msg);
            break;
        default:
            CSpeechSubSystem::onMessage(event);
            break;
        }
    }
}

void CGSpeechIOImpl::processConnectSyncInitResource(const int &request, const int &status)
{
    CHBTrace trace(&speechTrace);
    CSpeechConnectSyncProperty &property = m_fblock->connectSync;
    if (status == 2) {
        switch (request) {
        case 0:
            property.setPending(0);
            property.setSource(property.source());
            break;
        case 1:
            trace.warning(connectRetry);
            property.setOpType(64);
            property.setData(0xdead);
            break;
        default:
            trace.warning(connectUnknown);
            property.setOpType(32);
            property.setData(0xdead);
            break;
        }
    } else {
        trace.error(connectNoStatus);
        property.setOpType(32);
        property.setData(0xdead);
    }
    property.send();
}

void CGSpeechIOImpl::processDisconnectSyncDeinitResource(const int &request, const int &status)
{
    CHBTrace trace(&speechTrace);
    CSpeechDisconnectSyncProperty &property = m_fblock->disconnectSync;
    if (status == 2) {
        switch (request) {
        case 0:
            property.setSource(property.source());
            property.setPending(0);
            break;
        case 1:
            trace.warning(disconnectRetry);
            property.setOpType(64);
            property.setData(0xdead);
            break;
        default:
            trace.warning(disconnectUnknown);
            property.setOpType(32);
            property.setData(0xdead);
            break;
        }
    } else {
        trace.error(disconnectNoStatus);
        property.setOpType(32);
        property.setData(0xdead);
    }
    property.send();
}

void CGSpeechIOImpl::processEvent(const CHBSyncEvent &event)
{
    CHBTrace trace(&speechTrace);
    CSpeechSyncProxy *proxy = m_proxy;
    CHBString name;
    int request;
    int status = 0;
    proxy->getStatus(status, request);
    name = proxy->m_source;
    int unhandled = 1;
    unsigned char source = 0;
    switch (event.m_type) {
    case 0x80000000:
        for (; source < speechSourceCount() && m_busy == 1; source++) {
            int diff = hbStrcmp(name.c_str(), speechSourceName((unsigned char)(source + 1)));
            if (diff == 0) {
                processConnectSyncInitResource(request, status);
                m_busy = 0;
                unhandled = 0;
            }
        }
        break;
    case 0x80000001:
        for (; source < speechSourceCount() && m_busy == 1; source++) {
            int diff = hbStrcmp(name.c_str(), speechSourceName((unsigned char)(source + 1)));
            if (diff == 0) {
                processDisconnectSyncDeinitResource(request, status);
                m_busy = 0;
                unhandled = 0;
            }
        }
        break;
    }
    if (unhandled == 1)
        CSpeechSubSystem::processEvent(event);
}

CGSpeechIOImpl::~CGSpeechIOImpl()
{
    m_fblock->unregisterNotification(subSystemOf(this));
    m_fblock->unregisterClient(subSystemOf(this));
    m_proxy->release();
}

CGSpeechIOImpl::CGSpeechIOImpl()
    : CSpeechSubSystem(*CSpeechSubSystemConfigPtr(speechFblockId())), m_fblock(m_messageFblock), m_proxy(CSpeechSyncProxy::find(proxyName))
{
    CHBTrace trace(&speechTrace);
    m_fblock->registerClient(static_cast<CSpeechSubSystem *>(this));
    m_busy = 0;
}
