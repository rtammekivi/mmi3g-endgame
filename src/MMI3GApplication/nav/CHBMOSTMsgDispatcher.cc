/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBLIST_CTOR_OUT_OF_LINE -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN7CHBListItEC1Ev=0x0806244c _ZN7CHBListItED1Ev=0x080624a4 _ZN20CHBMostMessageHeaderC1ERK18CHBMostChipMessage=0x0808d1f0 _ZN20CHBMostMessageHeaderD1Ev=0x0808d21c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZTV20CHBMOSTMsgDispatcher=0x098549b4 _ZN20CHBMOSTMsgDispatcherC1EP20CHBNetServiceWrapperP29CHBNetBlockInformationHandlerP18CHBMOSTDiagnostics=0x08ddb1e8 _ZN22CHBMostMessageListenerC2Ev=0x08dd5a20 _ZN22CHBNetBlockEventClientC2Ev=0x080b44a4 _ZN24CHBNetBlockMessageClientC2Ev=0x08182f60 */
#include "CGApplicationMonitor.h"
#include "CGDeviceScanner.h"
#include "CGPacketizerHandler.h"
#include "CHBMOSTDispatchDataBase.h"

struct CHBMostMessageHeader {
    CHBMostMessageHeader(const CHBMostChipMessage &message);
    ~CHBMostMessageHeader();

    int deviceId() const { return address[1] | address[0] << 8; }
    unsigned short functionId() const { return function[1] | function[0] << 8; }
    int dataLength() const { return length[1] | length[0] << 8; }
    int fblockKey() const { return instanceId | fblockId << 8; }
    const unsigned char &fblock() const { return fblockId; }
    const unsigned char &instance() const { return instanceId; }
    const unsigned char &operation() const { return opType; }
    void setOperation(unsigned char type) { opType = type; }
    void setDataLength(unsigned short size)
    {
        length[0] = size >> 8;
        length[1] = size;
    }

    unsigned char address[2];
    unsigned char fblockId;
    unsigned char instanceId;
    unsigned char function[2];
    unsigned char opType;
    unsigned char length[2];
    unsigned short m_10;
};

struct CHBMostReceivedEvent {
    int m_0[5];
    CHBMostChipMessage message;
};

template <> CHBList<unsigned short>::~CHBList();
template <> unsigned short &CHBList<unsigned short>::operator[](int index) __asm__("FUN_0806b67c");

int hbThreadId() __asm__("FUN_08083014");
void processNetBlockMessage(CHBNetBlockInformationHandler *handler, const CHBMostChipMessage &message)
    __asm__("FUN_08dd82d8");

extern const CHBTraceInfo traceExternal __asm__("d_09d0fd7c");
extern const CHBTraceInfo traceLogDev __asm__("d_09d0fd88");
extern const CHBTraceInfo traceOutgoing __asm__("d_09d0fd94");
extern const char s_filteredOutgoing[] __asm__("s_098549fc");
extern const char s_unresolvedTarget[] __asm__("s_09854a84");
extern const char s_incoming[] __asm__("s_09854af8");
extern const char s_toMonitor[] __asm__("s_09854b24");
extern const char s_toScanner[] __asm__("s_09854b58");
extern const char s_toNetworkMaster[] __asm__("s_09854b84");
extern const char s_noNetworkMasterTarget[] __asm__("s_09854bb8");
extern const char s_toContext[] __asm__("s_09854bf4");
extern const char s_noTargets[] __asm__("s_09854c18");
extern const char s_filteredIncoming[] __asm__("s_09854c4c");

enum { TRACE_MESSAGES = 0x40 };

enum {
    STATUS_PACKETIZER_TRANSMIT = 0x10,
    STATUS_PACKETIZER_CONTROL = 0x20,
    CODE_UNCHECKED = 0xf0
};

enum {
    FBLOCK_NETWORK_SERVICE,
    FBLOCK_NET_BLOCK,
    FBLOCK_NETWORK_MASTER
};

enum {
    FUNCTION_FBLOCK_IDS,
    FUNCTION_NOTIFICATION,
    FUNCTION_APPLICATION_MONITOR = 0x300,
    FUNCTION_CONFIGURATION = 0xa00,
    FUNCTION_CENTRAL_REGISTRY = 0xa01,
    FUNCTION_INTERNAL_COMMAND = 0xf00
};

enum { OP_ERROR = 15, NO_CONTEXT = 0x7fff };

static inline int isPacketizerStatus(int status)
{
    if (status == STATUS_PACKETIZER_TRANSMIT)
        return 1;
    if (status == STATUS_PACKETIZER_CONTROL)
        return 1;
    return 0;
}

void CHBMOSTMsgDispatcher::processMessage(CHBMostMessageEvent &event)
{
    CHBTrace trace(&traceOutgoing);
    const CHBMostOutMessage &message = event.message;
    int isBlocked = 0;
    if (!m_diagnostics->isExclusiveModeOff())
        isBlocked = isFiltered(message.fblockKey());
    if (!isBlocked) {
        m_netService->transmit(message);
    } else {
        if (trace.isEnabled(TRACE_MESSAGES))
            trace.debug(s_filteredOutgoing, message.deviceId(), message.fblock(), message.instance(),
                        message.functionId(), message.operation(), message.dataLength());
    }
}

void CHBMOSTMsgDispatcher::processLogDevMessage(CHBMostMessageEvent &event)
{
    CHBTrace trace(&traceLogDev);
    CHBMostOutMessage &message = event.message;
    int isAccepted = 1;
    do {
        if (!m_diagnostics->isExclusiveModeOff() && isFiltered(message.fblockKey()) == 1)
            isAccepted = 0;
        if (isAccepted == 1) {
            if ((unsigned char)message.m_40 != CODE_UNCHECKED) {
                if (isPacketizerStatus(message.m_status)) {
                    packetizer().processLogDevMessage(event, event.senderId());
                    break;
                }
                int service = m_registry->find(CHBMOSTServiceAddress(NO_CONTEXT, message.fblockKey(), 0, isAccepted));
                if (service != -1) {
                    message.setDeviceId(m_registry->at(service).deviceId());
                    if (database().processInternalMessage(reinterpret_cast<const CHBMostChipMessage &>(message),
                                                          event.senderId()) == 0)
                        isAccepted = 0;
                    if (message.functionId() == FUNCTION_NOTIFICATION && event.message.deviceId() != 0) {
                        unsigned short deviceId = m_netService->deviceId();
                        if ((unsigned)event.message.data.m_size > 2) {
                            unsigned char *data = const_cast<unsigned char *>(streamBytes(&event.message.data));
                            data[1] = deviceId >> 8;
                            data[2] = deviceId;
                        }
                    }
                } else {
                    trace.warning(s_unresolvedTarget, message.deviceId(), message.fblock(), message.instance(),
                                  message.functionId(), message.operation(), message.dataLength());
                    break;
                }
            }
        } else {
            if (trace.isEnabled(TRACE_MESSAGES))
                trace.debug(s_filteredOutgoing, message.deviceId(), message.fblock(), message.instance(),
                            message.functionId(), message.operation(), message.dataLength());
        }
        if (isAccepted == 1)
            m_netService->transmit(event.message);
    } while (0);
}

void CHBMOSTMsgDispatcher::processExternalMessage(const CHBMostReceivedEvent &event)
{
    int isAccepted = 1;
    const CHBMostChipMessage &message = event.message;
    CHBTrace trace(&traceExternal);
    CHBList<unsigned short> targets;
    CHBMostMessageHeader header(message);
    int senderHandle = message.senderHandle;
    int status = message.status;
    if (!m_diagnostics->isExclusiveModeOff()) {
        isAccepted = isFiltered(header.fblockKey());
        isAccepted ^= 1;
    }
    if (isAccepted == 1) {
        if (trace.isEnabled(TRACE_MESSAGES))
            trace.debug(s_incoming, header.deviceId(), header.fblock(), header.instance(), header.functionId(),
                        header.operation(), header.dataLength());
        if (isPacketizerStatus(message.senderHandle)) {
            packetizer().processExternalMostMessage(reinterpret_cast<const CHBMostOutMessage &>(message));
        } else {
            switch (header.fblock()) {
            case FBLOCK_NETWORK_SERVICE:
                if (m_scanner && header.functionId() == FUNCTION_APPLICATION_MONITOR) {
                    CGApplicationMonitor *monitor = m_scanner->monitor();
                    if (monitor) {
                        trace.info(s_toMonitor);
                        monitor->onInicMsg(message);
                    }
                }
                break;
            case FBLOCK_NET_BLOCK:
                if (m_scanner && header.functionId() == FUNCTION_FBLOCK_IDS) {
                    trace.info(s_toScanner);
                    m_scanner->onNetBlockMsg(message);
                }
                processNetBlockMessage(m_netBlock, message);
                break;
            case FBLOCK_NETWORK_MASTER:
                if (m_networkMaster) {
                    switch (header.functionId()) {
                    case FUNCTION_CONFIGURATION:
                        trace.info(s_toNetworkMaster);
                        m_networkMaster->onNWMConfigurationMsg(message);
                        break;
                    case FUNCTION_CENTRAL_REGISTRY:
                        trace.info(s_toNetworkMaster);
                        m_networkMaster->onNWMCentralRegistryMsg(message);
                        break;
                    default:
                        trace.info(s_noNetworkMasterTarget);
                        break;
                    }
                    break;
                }
                if (!m_scanner)
                    break;
                if (header.functionId() == FUNCTION_INTERNAL_COMMAND) {
                    trace.info(s_toScanner);
                    m_scanner->processInternalMostCommand(message);
                    break;
                }
            default: {
                int result = database().processExternalMessage(message, targets);
                unsigned char error = result;
                if (result == 0) {
                    if (targets.count() > 0) {
                        for (int i = 0; i < targets.count(); i++) {
                            CHBMostMessageEvent *forward = CHBMostMessageEvent::create();
                            forward->message.copyHeader(header);
                            forward->message.data = message.data;
                            forward->message.setStatus(senderHandle, status);
                            CHBThreadAddress sender(hbThreadId(), 0);
                            CHBQueueAddress receiver(targets[i], 0);
                            forward->post(sender, receiver);
                            trace.info(s_toContext, targets[i]);
                        }
                    } else {
                        trace.info(s_noTargets);
                    }
                } else {
                    CHBMostMessageEvent *reply = CHBMostMessageEvent::create();
                    CHBMessageStream data;
                    data.writeByte(error);
                    header.setOperation(OP_ERROR);
                    header.setDataLength(data.m_size);
                    reply->message.copyHeader(header);
                    reply->message.data = data;
                    m_netService->transmit(reply->message);
                }
            }
            }
        }
    } else if (trace.isEnabled(TRACE_MESSAGES)) {
        trace.debug(s_filteredIncoming, header.deviceId(), header.fblock(), header.instance(), header.functionId(),
                    header.operation(), header.dataLength());
    }
}

CHBMOSTServiceBrokerProxy *findServiceBroker(const char *name) __asm__("FUN_08089fc0");
extern const char s_serviceBroker[] __asm__("s_09854a70");

enum { INSTANCE_ALL = 0xff };

CHBMOSTMsgDispatcher::CHBMOSTMsgDispatcher(CHBNetServiceWrapper *const netService, CHBNetBlockInformationHandler *netBlock,
                                           CHBMOSTDiagnostics *diagnostics)
    : m_servicesState(0), m_broker(findServiceBroker(s_serviceBroker)), m_scanner(0), m_networkMaster(0),
      m_netService(netService), m_diagnostics(diagnostics), m_registry(&m_broker->services(m_servicesState)),
      m_eventProxy(CHBNetBlockEventProxy::create(INSTANCE_ALL, this, 0)),
      m_messageProxy(CHBNetBlockMessageProxy::create(INSTANCE_ALL, this, 0))
{
    database().initialize(*m_registry, m_broker->logDevices(m_servicesState), m_netService->deviceId());
    packetizer().initialize(netService, *m_registry);
    m_netBlock = netBlock;
    m_eventProxy->setDispatcher(this);
    m_messageProxy->setDispatcher(this);
}
