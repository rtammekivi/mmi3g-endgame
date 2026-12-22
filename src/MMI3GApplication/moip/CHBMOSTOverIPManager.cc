/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBVersionC1Ett=0x08084d62 _ZN10CHBVersionD1Ev=0x08084da2 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN12CMoipPayloadC1Ev=0x0807dd08 _ZN12CMoipPayloadC1ERKS_=0x0807d454 _ZN12CMoipPayloadD1Ev=0x0807d524 _ZN12CMoipMessageC1Ev=0x0808cd14 _ZN12CMoipMessageC1ERKS_=0x0808cd84 _ZN12CMoipMessageD1Ev=0x0808cdc0 __movstrSI12_i4=0x0804d180 _ZN12CMostAddressC1Eitii=0x08063ac0 _ZN12CMostAddressD1Ev=0x08063ade _ZN16CMostAddressListC1Ei=0x080631a4 _ZN16CMostAddressListD1Ev=0x08063174 _ZN15CMostAddressSetC1Ev=0x080631c8 _ZN15CMostAddressSetD1Ev=0x0806318c _ZN20CMoipResourceRequestC1ERKS_=0x08182eb4 _ZN16CMoipProxyDeviceC1EhhPvS0_=0x08df305c _ZN20CHBMOSTOverIPManagerC1ER18IMoipConfiguration=0x08184a08 _ZN20CHBMOSTOverIPManagerD1Ev=0x081844ac _ZN20CHBMOSTOverIPManagerD0Ev=0x08184294 _ZTV20CHBMOSTOverIPManager=0x09402a84 _ZN19CMoipShutdownClientC2Ev=0x08df1fd4 _ZN19CMoipShutdownClientD2Ev=0x08df2000 _ZN11CMoipObjectC2Ev=0x08075388 _ZN11CMoipObjectD2Ev=0x080753b4 _ZN18CMoipEventListenerC2Ev=0x08182f3c _ZN18CMoipEventListenerD2Ev=0x08182efc _ZN22CMoipLogDeviceListenerC2Ev=0x080b44a4 _ZN22CMoipLogDeviceListenerD2Ev=0x080b43a4 _ZN19CMoipDeviceListenerC2Ev=0x08182f60 _ZN19CMoipDeviceListenerD2Ev=0x08182f1c _ZN19CMoipBrokerListenerC2Ev=0x0808adb8 _ZN19CMoipBrokerListenerD2Ev=0x0808addc _ZN22CMoipSubSystemListenerC2Ev=0x08de84b8 _ZN22CMoipSubSystemListenerD2Ev=0x08de84dc _ZN11CMoipServerC1Et=0x08df5c68 _ZN11CMoipServerD1Ev=0x08df5e14 _ZN14CMoipTransportC1ER11CMoipServeri=0x08df3420 _ZN14CMoipTransportD1Ev=0x08df3508 _ZN18CMoipResourceQueueC1Ei=0x0818301c _ZN18CMoipResourceQueueD1Ev=0x08182e5c _ZN19CMoipProxyDeviceMapC1Ei=0x081846a8 _ZN19CMoipProxyDeviceMapD1Ev=0x08184224 _ZN22CMoipProxyLogDeviceMapC1Ei=0x08184788 _ZN22CMoipProxyLogDeviceMapD1Ev=0x081841f4 */
#include "CHBMOSTOverIPManager.h"

extern const char s_log[] __asm__("s_09403040");
extern const char s_broker[] __asm__("s_0940302c");
extern const char s_subSystem[] __asm__("s_09403048");
extern const char s_deserializer[] __asm__("s_09403058");

unsigned short startEventReader(CMoipServer &server, const unsigned short &process, const unsigned &options, const char *name) __asm__("FUN_0818308c");

CMoipResourceRequest::CMoipResourceRequest(const CMoipResourceRequest &request)
    : m_type(request.m_type), m_event(request.m_event), m_data(request.m_data)
{
}

CMoipResourceRequest &CMoipResourceRequest::operator=(const CMoipResourceRequest &request)
{
    m_type = request.m_type;
    m_event = request.m_event;
    m_data = request.m_data;
    return *this;
}

CHBMOSTOverIPManager::CHBMOSTOverIPManager(IMoipConfiguration &configuration)
    : m_log(s_log, 's'),
      m_id(0),
      m_name(s_deserializer),
      m_port(configuration.port()->number()),
      m_server(m_port),
      m_transport(m_server, configuration.options()),
      m_pendingRequests(1),
      m_subSystem(CMostSubSystem::find(s_subSystem)),
      m_proxyDevices(20),
      m_proxyLogDevices(20),
      m_broker(0),
      m_options(configuration.options())
{
    initialize();
}

int unregisterThread(unsigned short id) __asm__("FUN_080836a4");

CHBMOSTOverIPManager::~CHBMOSTOverIPManager()
{
    unregisterThread(m_id);
    CMoipEventListener::ignore();
    CMoipLogDeviceListener::ignore();
    CMoipDeviceListener::ignore();
    m_subSystem->release();
    if (m_broker) {
        m_broker->release();
        m_broker = 0;
    }
}

void CHBMOSTOverIPManager::initialize()
{
    CMoipManagerEntry entry = { this, m_server.port() };
    moipManagerList.add(entry);
    if (!m_broker)
        m_broker = CMostServiceBroker::find(s_broker);
    CMoipEventListener::listen();
    CMoipLogDeviceListener::listen();
    CMoipDeviceListener::listen();
    m_id = startEventReader(m_server, currentProcess(), m_options, m_name.c_str());
}
