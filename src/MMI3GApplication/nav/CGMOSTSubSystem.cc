/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV15CGMOSTSubSystem=0x09852510 _ZN15CGMOSTSubSystemC1EP23CHBMOSTSubsystemFactory=0x08dd5a44 _ZN15CGMOSTSubSystemD0Ev=0x08dd52ac _ZN15CGMOSTSubSystemD1Ev=0x08dd5570 _ZN15CGMOSTSubSystemD2Ev=0x08dd5780 _ZN22CHBMOSTInformationStubC2Ev=0x08dd3730 _ZN22CHBMOSTInformationStubD2Ev=0x08dd3764 _ZN17CHBNetServiceStubC2Ev=0x08c566e0 _ZN17CHBNetServiceStubD2Ev=0x08c56714 _ZN18CHBSyncRoutingStubC2Ev=0x08de7130 _ZN18CHBSyncRoutingStubD2Ev=0x08de7164 _ZN18CHBMOSTAddressStubC2Ev=0x08c55ea4 _ZN18CHBMOSTAddressStubD2Ev=0x08c55ed0 _ZN26CHBNetBlockInformationStubC2Ev=0x08de972c _ZN26CHBNetBlockInformationStubD2Ev=0x08de9780 _ZN16CHBSubsystemBaseC2Ev=0x08075388 _ZN16CHBSubsystemBaseD2Ev=0x080753b4 _ZN24CHBServiceStatusListenerC2Ev=0x0808adb8 _ZN24CHBServiceStatusListenerD2Ev=0x0808addc _ZN20CHBMostEventListenerC2Ev=0x08dd5990 _ZN20CHBMostEventListenerD2Ev=0x08dd5160 _ZN28CHBMOSTServiceBrokerListenerC2Ev=0x08dd59b4 _ZN28CHBMOSTServiceBrokerListenerD2Ev=0x08dd5180 _ZN26CHBNetServiceErrorListenerC2Ev=0x08dd59d8 _ZN26CHBNetServiceErrorListenerD2Ev=0x08dd51a0 _ZN28CHBNetServiceTimeoutListenerC2Ev=0x08dd59fc _ZN28CHBNetServiceTimeoutListenerD2Ev=0x08dd51c0 _ZN22CHBMostMessageListenerC2Ev=0x08dd5a20 _ZN22CHBMostMessageListenerD2Ev=0x08dd51e0 _ZN25CHBSubsystemConfigurationC1Ev=0x08de03a0 _ZN25CHBSubsystemConfigurationD1Ev=0x08de03d8 _ZN18CHBMOSTDiagnosticsC1Ev=0x08dd7688 _ZN18CHBMOSTDiagnosticsD1Ev=0x08dd75e4 _ZN33CGNetworkMasterDiagnosticsHandlerC1EP20CHBMOSTDeviceFactory=0x08dd62f0 _ZN33CGNetworkMasterDiagnosticsHandlerD1Ev=0x08dd6448 _ZN20CHBNetServiceWrapperC1EP18CHBMOSTInformationP18CHBMOSTDiagnostics=0x08ddf450 _ZN20CHBNetServiceWrapperD1Ev=0x08ddf270 _ZN20CHBMOSTMsgDispatcherC1EP20CHBNetServiceWrapperP29CHBNetBlockInformationHandlerP18CHBMOSTDiagnostics=0x08ddb1e8 _ZN20CHBMOSTMsgDispatcherD1Ev=0x08ddafb0 _ZN29CHBNetBlockInformationHandlerC1EP18CHBMOSTInformationP20CHBNetServiceWrapper=0x08dd7b6c _ZN29CHBNetBlockInformationHandlerD1Ev=0x08dd7b24 _ZN31CGDeviceNetworkMasterControllerC1EP20CHBMOSTDeviceFactoryPvPKcS4_=0x08dda1f8 _ZN15CGDeviceScannerC1EP18CHBMOSTInformationP24CHBNetworkMasterDiagStubP20CHBNetServiceWrapperP25CHBMOSTServiceBrokerProxy=0x08dde074 _ZN22CHBNetworkMasterShadowC1EP18CHBMOSTInformationP20CHBNetServiceWrapperP18CHBMOSTDiagnostics=0x08dd8c88 */
#include "CGMOSTSubSystem.h"

int hbThreadId() __asm__("FUN_08083014");
CHBMOSTServiceBrokerProxy *hbGetServiceBroker(const char *name) __asm__("FUN_08089fc0");
void registerListener(CHBMostEventListener *listener) __asm__("FUN_08dd495c");
void registerListener(CHBNetServiceErrorListener *listener) __asm__("FUN_08dd4978");
void registerListener(CHBMOSTServiceBrokerListener *listener) __asm__("FUN_08dd4994");
void registerListener(CHBNetServiceTimeoutListener *listener) __asm__("FUN_08dd49b0");
void registerListener(CHBMostMessageListener *listener) __asm__("FUN_08dd49cc");

extern const CHBTraceInfo traceLogDevRegistry __asm__("d_09d0fc48");
extern const CHBTraceInfo tracePublicRegistry __asm__("d_09d0fc54");
extern const CHBTraceInfo traceRegistry __asm__("d_09d0fc60");
extern const char s_threadName[] __asm__("s_098527ac");
extern const char s_subsystemName[] __asm__("s_098527c8");
extern const char s_brokerName[] __asm__("s_098527d8");
extern const char s_publicRegistry[] __asm__("s_098527ec");
extern const char s_registry[] __asm__("s_0985283c");
extern const char s_logDevRegistry[] __asm__("s_09852884");

enum {
    TRACE_REGISTRY = 8,
    TRACE_ENTRIES = 0x40
};

enum { MODE_NETWORK_MASTER = 1 };

enum { EVENT_NET_INITIALIZED = 2 };

enum { EVENT_ATTRIBUTE_CHANGED = 0x202 };

enum {
    ATTRIBUTE_REGISTRY = 0xc0000000,
    ATTRIBUTE_POWER_STATE = 0xc0000001,
    ATTRIBUTE_COMMUNICATION_STATE = 0xc0000003,
    ATTRIBUTE_PUBLIC_REGISTRY = 0xc0000004,
    ATTRIBUTE_ANNOUNCED = 0xc0000005,
    ATTRIBUTE_LOG_DEVICES = 0xc0000006
};

enum {
    FBLOCK_NET_BLOCK = 1,
    FUNCTION_FBLOCK_IDS = 1,
    OP_STATUS = 12,
    AVAILABLE = 9
};

CGMOSTSubSystem::CGMOSTSubSystem(CHBMOSTSubsystemFactory *const factory)
    : m_factory(factory), m_isMonitored(0), m_broker(hbGetServiceBroker(s_brokerName)),
      m_networkMasterDiagnostics(m_factory), m_netService(information(), &m_diagnostics), m_deviceScanner(0),
      m_networkMaster(0), m_dispatcher(&m_netService, &m_netBlockInformation, &m_diagnostics),
      m_networkMasterController(0), m_netBlockInformation(information(), &m_netService)
{
    initialize();
}

CGMOSTSubSystem::~CGMOSTSubSystem()
{
    m_broker->removeListener();
    delete m_networkMasterController;
    delete m_deviceScanner;
    delete m_networkMaster;
}

void CGMOSTSubSystem::initialize()
{
    registerListener(static_cast<CHBMostEventListener *>(this));
    registerListener(static_cast<CHBNetServiceErrorListener *>(this));
    registerListener(static_cast<CHBMOSTServiceBrokerListener *>(this));
    registerListener(static_cast<CHBNetServiceTimeoutListener *>(this));
    registerListener(static_cast<CHBMostMessageListener *>(this));
    setFallbackMode(0);
    updateAvailability(AVAILABLE);
    updateNetworkState(0);
    m_diagnostics.setNetService(&m_netService);
    m_broker->registerThread(s_threadName, hbThreadId());
}

void CGMOSTSubSystem::setFallbackMode(int isFallback)
{
    m_isMonitored = isFallback;
    CHBNetBlockInformationStub::updateFallbackMode(isFallback);
    CHBNetServiceStub::updateFallbackMode(isFallback);
    m_netBlockInformation.setFallbackMode(isFallback);
}

void CGMOSTSubSystem::requestInitialize(const int &mode, const int &configuration)
{
    if (mode == MODE_NETWORK_MASTER) {
        if (!m_networkMasterController) {
            m_networkMasterController = new CGDeviceNetworkMasterController(m_factory, &m_networkMasterDiagnostics,
                                                                            s_brokerName, s_subsystemName);
            m_factory->setNetworkMasterController(m_networkMasterController);
        }
        if (!m_deviceScanner) {
            m_deviceScanner = new CGDeviceScanner(information(), &m_networkMasterDiagnostics, &m_netService, m_broker);
            m_dispatcher.setDeviceScanner(m_deviceScanner);
            m_networkMasterDiagnostics.setDeviceScanner(m_deviceScanner);
        }
    } else if (!m_networkMaster) {
        m_networkMaster = new CHBNetworkMasterShadow(information(), &m_netService, &m_diagnostics);
        m_dispatcher.setNetworkMaster(m_networkMaster);
    }
    m_netService.initialize(mode, configuration);
}

void CGMOSTSubSystem::requestSetNetBlock(const unsigned short &deviceId, const unsigned char &instanceId,
                                         const CHBMessageStream &data)
{
    unsigned short size = data.m_size;
    m_netService.sendMessage(deviceId, FBLOCK_NET_BLOCK, instanceId, FUNCTION_FBLOCK_IDS, OP_STATUS, size,
                             streamBytes(&data));
}

void CGMOSTSubSystem::processEvent(const CHBMostChipEvent &event)
{
    if (event.type == EVENT_NET_INITIALIZED) {
        m_broker->notify(ATTRIBUTE_PUBLIC_REGISTRY, this);
        m_broker->notify(ATTRIBUTE_LOG_DEVICES, this);
        m_broker->notify(ATTRIBUTE_REGISTRY, this);
        m_broker->notify(ATTRIBUTE_ANNOUNCED, this);
        m_broker->notify(ATTRIBUTE_COMMUNICATION_STATE, this);
        m_broker->notify(ATTRIBUTE_POWER_STATE, this);
    }
    m_netService.processEvent(event);
    if (m_networkMaster)
        m_networkMaster->processEvent(event);
}

void CGMOSTSubSystem::dumpPublicRegistry()
{
    CHBTrace trace(&tracePublicRegistry);
    if (trace.isEnabled(TRACE_REGISTRY)) {
        CHBMOSTServiceAddressList &registry = m_broker->pending();
        int count = registry.count();
        for (int i = 0; i < count; i++) {
            if (trace.isEnabled(TRACE_ENTRIES))
                trace.debug(s_publicRegistry, i + 1, count, registry.at(i).deviceId(), registry.at(i).fblockKey(),
                            registry.at(i).contextId());
        }
    }
}

void CGMOSTSubSystem::dumpRegistry()
{
    CHBTrace trace(&traceRegistry);
    if (trace.isEnabled(TRACE_REGISTRY)) {
        CHBMOSTServiceAddressList &registry = m_broker->registry();
        int count = registry.count();
        for (int i = 0; i < count; i++) {
            if (trace.isEnabled(TRACE_ENTRIES))
                trace.debug(s_registry, i + 1, count, registry.at(i).deviceId(), registry.at(i).fblockKey(),
                            registry.at(i).contextId());
        }
    }
}

void CGMOSTSubSystem::dumpLogDevRegistry()
{
    CHBTrace trace(&traceLogDevRegistry);
    if (trace.isEnabled(TRACE_REGISTRY)) {
        CHBLogDeviceRegistry &devices = m_broker->logDevices();
        int count = devices.count();
        for (int i = 0; i < count; i++) {
            if (trace.isEnabled(TRACE_ENTRIES))
                trace.debug(s_logDevRegistry, i + 1, count, devices.at(i).fblockKey(), devices.at(i).contextId());
        }
    }
}

void CGMOSTSubSystem::processEvent(const CHBServiceStatusEvent &event)
{
    if (event.type == EVENT_ATTRIBUTE_CHANGED) {
        unsigned attribute = event.status;
        if (attribute == ATTRIBUTE_REGISTRY)
            dumpRegistry();
        else if (attribute == ATTRIBUTE_PUBLIC_REGISTRY)
            dumpPublicRegistry();
        else if (attribute == ATTRIBUTE_LOG_DEVICES)
            dumpLogDevRegistry();
    }
    m_netService.processEvent(event);
    if (m_networkMaster)
        m_networkMaster->processEvent(event);
    if (m_deviceScanner)
        m_deviceScanner->processEvent(event);
    m_dispatcher.processEvent(event);
}

void CGMOSTSubSystem::requestNetBlock(const unsigned short &deviceId, const int &position)
{
    m_netService.requestNetBlock(deviceId, position);
}
