/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGNetworkMasterDiagnostics.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceTriggerConfiguration __asm__("d_09d0fc6c");
extern const CHBTraceInfo traceStoreRegistry __asm__("d_09d0fc84");
extern const CHBTraceInfo traceCreate __asm__("d_09d0fc90");
extern const char s_proxyCreated[] __asm__("s_09852ac4");
extern const char s_noProxy[] __asm__("s_09852b3c");
extern const char s_triggerNotOk[] __asm__("s_09852bb0");
extern const char s_noDeviceScanner[] __asm__("s_09852c10");
extern const char s_storeSucceeded[] __asm__("s_09852cb4");
extern const char s_storeFailed[] __asm__("s_09852d14");
extern const char s_storeUnknown[] __asm__("s_09852d70");
extern const char s_file[] __asm__("s_09852dc0");

enum { TRIGGER_FAILED = 0, TRIGGER_STARTED = 1 };
enum { STORE_FAILED = 0, STORE_SUCCEEDED = 1 };

enum {
    FUNCTION_STORE_REGISTRY = 0x200,
    FUNCTION_STORE_REGISTRY_ERROR = 0x201,
    FUNCTION_TRIGGER_CONFIGURATION = 0x204,
    FUNCTION_TRIGGER_CONFIGURATION_ERROR = 0x205
};

void CGNetworkMasterDiagnostics::connect(const CHBString &networkMasterName)
{
    CHBTrace trace(&traceCreate);
    registerStub();
    m_networkMaster = networkMasterDiagProxy(networkMasterName.c_str());
    if (m_networkMaster)
        trace.info(s_proxyCreated);
    else
        trace.info(s_noProxy);
}

void CGNetworkMasterDiagnostics::requestTriggerConfigurationNotOk()
{
    CHBTrace trace(&traceTriggerConfiguration);
    trace.info(s_triggerNotOk);
    if (m_deviceScanner) {
        m_deviceScanner->setDeviceConfigurationInvalid();
        responseTriggerConfigurationNotOk(TRIGGER_STARTED);
    } else {
        trace.warning(s_noDeviceScanner);
        responseTriggerConfigurationNotOk(TRIGGER_FAILED);
    }
}

void CGNetworkMasterDiagnostics::responseStoreDefaultRegistry(const int &result)
{
    CHBTrace trace(&traceStoreRegistry);
    switch (result) {
    case STORE_SUCCEEDED:
        trace.info(s_storeSucceeded);
        break;
    case STORE_FAILED:
        trace.warning(s_storeFailed);
        break;
    default:
        trace.warning(s_storeUnknown);
        break;
    }
}

void CGNetworkMasterDiagnostics::processEvent(const CGNetworkMasterEvent &event)
{
    if (!m_networkMaster) {
        hbAssertFailed(140, s_file);
        return;
    }
    int functionId = event.functionId;
    int status = event.status;
    switch (functionId) {
    case FUNCTION_TRIGGER_CONFIGURATION:
    case FUNCTION_TRIGGER_CONFIGURATION_ERROR:
        if (status == 0)
            responseTriggered(functionId);
        break;
    case FUNCTION_STORE_REGISTRY:
    case FUNCTION_STORE_REGISTRY_ERROR:
        if (status == (int)0x80000000) {
            if (functionId == FUNCTION_STORE_REGISTRY) {
                const CGNetworkMasterDiagProxy *proxy = m_networkMaster;
                int status = proxy->registry().status;
                const int &result = proxy->registry().result;
                if (status == 2) {
                    responseStoreDefaultRegistry(result);
                    break;
                }
            }
        }
        responseError(status);
        break;
    }
}

void CGNetworkMasterDiagnosticsStub::sendUpdate(int attribute)
{
    int client;
    switch (attribute) {
    case 1:
        client = configurationClients() + 1;
        if (client != 0)
            updateConfiguration(client);
        break;
    case 3:
        client = registryClients() + 1;
        if (client != 0)
            updateRegistry(client);
        break;
    case 2:
        client = devicesClients() + 1;
        if (client != 0)
            updateDevices(client);
        break;
    }
}
