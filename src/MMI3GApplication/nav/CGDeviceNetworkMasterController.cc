/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN31CGDeviceNetworkMasterControllerC1EP20CHBMOSTDeviceFactoryPvPKcS4_=0x08dda1f8 _ZN31CGNetworkMasterPropertyListenerC1EP31CGDeviceNetworkMasterController=0x08dda1cc _ZN29CGNetworkMasterBrokerListenerC1EP31CGDeviceNetworkMasterController=0x08dd9eb8 _ZN30CGNetworkMasterControlListenerC1EP31CGDeviceNetworkMasterController=0x08dd9f88 _ZTV31CGDeviceNetworkMasterController=0x09854844 _ZN31CGDeviceNetworkMasterControllerD0Ev=0x08dda0b4 _ZN31CGDeviceNetworkMasterControllerD1Ev=0x08dda144 _ZN31CGNetworkMasterPropertyListenerD1Ev=0x08dda094 _ZN29CGNetworkMasterBrokerListenerD1Ev=0x08dd9e98 _ZN30CGNetworkMasterControlListenerD1Ev=0x08dd9f68 _ZdlPv=0x0807e414 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN25CHBMOSTServiceAddressCopyC1ERK25CHBMOSTServiceAddressList=0x08063318 _ZN25CHBMOSTServiceAddressCopyD1Ev=0x0806318c _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade */
#include "CGDeviceNetworkMasterController.h"

void hbAssertFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char s_file[] __asm__("s_09854894");
extern const char s_unknownState[] __asm__("s_098548b8");
extern const char s_brokerResponse[] __asm__("s_098548dc");
extern const char s_controlResponse[] __asm__("s_09854904");
extern const char s_functionId[] __asm__("s_09854928");

enum {
    BROKER_REQUESTED = 0x80000000,
    BROKER_RELEASED = 0x80000001,
    BROKER_REGISTERED = 0xc0000001,
    BROKER_REGISTRY = 0xc0000004
};

enum {
    CONTROL_MAX_NODE = 0xc0000000,
    CONTROL_CONFIGURATION = 0xc0000001
};

enum {
    FBLOCK_NETWORK_MASTER = 2,
    FUNCTION_CONFIGURATION = 0xa00,
    FUNCTION_CENTRAL_REGISTRY = 0xa01,
    FUNCTION_CONTEXT = 0xa02,
    FUNCTION_MAX_NODE = 0xa03
};

enum {
    ATTRIBUTE_VALID = 2,
    ERROR_NOT_AVAILABLE = 65,
    MAX_NODES = 15
};

enum {
    COMMUNICATION_NOT_OK,
    COMMUNICATION_OK
};

enum {
    OP_SET,
    OP_GET,
    OP_SET_GET,
    OP_INCREMENT = 6,
    OP_DECREMENT = 8,
    OP_CONNECT = 12,
    OP_DISCONNECT = 13,
    OP_ERROR = 15,
    OP_NOTIFY = 16
};

CGDeviceNetworkMasterController::~CGDeviceNetworkMasterController()
{
    if (m_broker == 0) {
        hbAssertFailed(56, s_file);
    } else {
        m_broker->release();
        m_broker = 0;
    }
    if (m_control == 0) {
        hbAssertFailed(62, s_file);
    } else {
        m_control->release();
        m_control = 0;
    }
}

inline bool CGDeviceNetworkMasterController::writeMaxNode()
{
    CHBMaxNodeProperty &property = m_device->maxNode();
    if (m_control == 0) {
        hbAssertFailed(74, s_file);
        return false;
    }
    int state = m_control->maxNodeState();
    unsigned char node = m_control->maxNode();
    if (state == ATTRIBUTE_VALID) {
        if (node > MAX_NODES) {
            hbAssertFailed(81, s_file);
            return false;
        }
        property.setNode(node);
        return true;
    }
    property.setPendingError(ERROR_NOT_AVAILABLE);
    return true;
}

void CGDeviceNetworkMasterController::updateMaxNode()
{
    writeMaxNode();
}

inline bool CGDeviceNetworkMasterController::writeConfiguration()
{
    CHBConfigurationProperty &property = m_device->configuration();
    if (m_control == 0) {
        hbAssertFailed(97, s_file);
        return false;
    }
    int status = m_control->communicationStatus();
    int state = m_control->communicationState();
    if (status == ATTRIBUTE_VALID) {
        switch (state) {
        case COMMUNICATION_NOT_OK:
            property.setState(0);
            return true;
        case COMMUNICATION_OK:
            property.setState(1);
            return true;
        default:
            property.setPendingError(ERROR_NOT_AVAILABLE);
            return true;
        }
    }
    property.setPendingError(ERROR_NOT_AVAILABLE);
    return true;
}

void CGDeviceNetworkMasterController::updateConfiguration()
{
    writeConfiguration();
}

void CGNetworkMasterPropertyListener::disconnect()
{
    CGDeviceNetworkMaster *device = m_controller->device();
    device->centralRegistry().invalidate();
    device->maxNode().invalidate();
    device->configuration().invalidate();
    device->context().invalidate();
    m_controller->setConnected(0);
}

void CGNetworkMasterPropertyListener::connect()
{
    CGDeviceNetworkMaster *device = m_controller->device();
    CHBConfigurationProperty &configuration = device->configuration();
    m_controller->updateConfiguration();
    configuration.registerClient(this);
    device->centralRegistry().registerClient(this);
    device->context().registerClient(this);
    CHBMaxNodeProperty &maxNode = device->maxNode();
    m_controller->updateMaxNode();
    maxNode.registerClient(this);
    m_controller->setConnected(1);
}

void CGNetworkMasterPropertyListener::processEvent(const CHBPropertyEvent &event)
{
    switch (event.opType) {
    case OP_CONNECT:
        connect();
        break;
    case OP_DISCONNECT:
        disconnect();
        break;
    case OP_SET:
    case OP_GET:
    case OP_SET_GET:
    case OP_INCREMENT:
    case OP_DECREMENT:
    case OP_ERROR:
    case OP_NOTIFY:
        processUnknown(event);
        break;
    }
}

void CGNetworkMasterPropertyListener::processMaxNode(const CHBPropertyEvent &event)
{
    if (event.opType != OP_GET) {
        if (event.opType != OP_SET_GET) {
            if (event.opType != OP_NOTIFY)
                hbAssertFailed(555, s_file);
        }
    }
    CHBMaxNodeProperty &property = m_controller->device()->maxNode();
    switch (event.opType) {
    case OP_GET:
    case OP_SET_GET:
    case OP_NOTIFY:
        m_controller->updateMaxNode();
        break;
    }
    property.setTarget(event.source);
    property.send();
}

void CGNetworkMasterPropertyListener::processConfiguration(const CHBPropertyEvent &event)
{
    if (event.opType != OP_GET) {
        if (event.opType != OP_NOTIFY)
            hbAssertFailed(253, s_file);
    }
    CHBConfigurationProperty &property = m_controller->device()->configuration();
    CHBMOSTControl *control = m_controller->control();
    if (control != 0) {
        int status = control->communicationStatus();
        int state = control->communicationState();
        CHBMessageStream delta;
        if (status == ATTRIBUTE_VALID) {
            switch (state) {
            case COMMUNICATION_NOT_OK:
                property.setState(0);
                property.setDelta(delta);
                break;
            case COMMUNICATION_OK:
                property.setState(1);
                property.setDelta(delta);
                break;
            default:
                hbAssertFailed(279, s_file, s_unknownState);
                break;
            }
        } else {
            property.setPendingError(ERROR_NOT_AVAILABLE);
        }
    } else {
        property.setPendingError(ERROR_NOT_AVAILABLE);
    }
    property.setTarget(event.source);
    property.send();
}

void CGNetworkMasterPropertyListener::processRequest(const CHBPropertyEvent &event)
{
    if (event.fblockKey >> 8 != FBLOCK_NETWORK_MASTER)
        hbAssertFailed(219, s_file);
    switch (event.functionId) {
    case FUNCTION_CONFIGURATION:
        processConfiguration(event);
        break;
    case FUNCTION_CENTRAL_REGISTRY:
        if (event.opType != OP_ERROR)
            processCentralRegistry(event);
        break;
    case FUNCTION_CONTEXT:
        if (event.opType != OP_ERROR)
            processContext(event);
        break;
    case FUNCTION_MAX_NODE:
        if (event.opType != OP_ERROR)
            processMaxNode(event);
        break;
    default:
        hbAssertFailed(245, s_file, s_functionId);
        break;
    }
}

void CGNetworkMasterBrokerListener::processResponse(const CHBProxyResponse &response)
{
    switch (response.id) {
    case BROKER_REQUESTED:
    case BROKER_RELEASED:
    case BROKER_REGISTERED:
    case BROKER_REGISTRY:
        break;
    default:
        hbAssertFailed(623, s_file, s_brokerResponse);
        break;
    }
}

void CGNetworkMasterControlListener::processResponse(const CHBProxyResponse &response)
{
    switch (response.id) {
    case CONTROL_MAX_NODE:
        updateMaxNode();
        break;
    case CONTROL_CONFIGURATION:
        updateConfiguration();
        break;
    default:
        hbAssertFailed(678, s_file, s_controlResponse);
        break;
    }
}

int hbMainThreadId() __asm__("FUN_092176e8");
CHBMOSTServiceBroker *hbGetServiceBroker(const char *name) __asm__("FUN_08089fc0");
CHBMOSTControl *hbGetMOSTControl(const char *name) __asm__("FUN_08088518");

CGDeviceNetworkMasterController::CGDeviceNetworkMasterController(CHBMOSTDeviceFactory *factory, void *context,
                                                                 const char *brokerName, const char *const controlName)
    : m_isConnected(0), m_factory(factory), m_brokerName(brokerName), m_controlName(controlName), m_broker(0),
      m_control(0), m_context(context), m_propertyListener(this), m_brokerListener(this), m_controlListener(this)
{
    m_device = m_factory->createNetworkMaster(hbMainThreadId(), &m_propertyListener);
    m_broker = hbGetServiceBroker(m_brokerName);
    if (m_broker == 0)
        hbAssertFailed(41, s_file);
    else
        m_broker->request(BROKER_REGISTRY, &m_brokerListener);
    m_control = hbGetMOSTControl(m_controlName);
    if (m_control == 0) {
        hbAssertFailed(47, s_file);
    } else {
        m_control->request(CONTROL_MAX_NODE, &m_controlListener);
        m_control->request(CONTROL_CONFIGURATION, &m_controlListener);
    }
}

int hbKeepsFixedInstance() __asm__("FUN_08556770");

enum {
    ANY_ID = 0xff,
    FIRST_SYSTEM_FBLOCK = 0xf0,
    ERROR_WRONG_PARAMETER_VALUE = 6,
    ERROR_WRONG_VALUE = 7,
    FILTER_POSITION = 1,
    SCOPE_ENTRY = 1
};

static inline int isReadRequest(int opType)
{
    if (opType == OP_GET)
        return 1;
    if (opType == OP_NOTIFY)
        return 1;
    if (opType == OP_ERROR)
        return 1;
    return 0;
}

enum { OWN_DEVICE_ID = 0x100, FBLOCK_SYSTEM = 0xf0 };

void CGNetworkMasterPropertyListener::appendRegistryEntry(const CHBMOSTServiceAddress &address,
                                                          CHBMessageStream &stream, const int &scope)
{
    unsigned short remoteId = address.deviceId();
    unsigned short deviceId = remoteId ? remoteId : OWN_DEVICE_ID;
    unsigned char entry[4] = { 0 };
    entry[0] = deviceId >> 8;
    entry[1] = deviceId;
    entry[2] = address.fblock();
    entry[3] = address.instance();
    if (scope == SCOPE_ENTRY) {
        if (address.fblock() < FBLOCK_SYSTEM)
            stream.write(entry, sizeof(entry));
    } else {
        stream.write(entry, sizeof(entry));
    }
}

void CGNetworkMasterPropertyListener::processCentralRegistry(const CHBPropertyEvent &event)
{
    if (!isReadRequest(event.opType))
        hbAssertFailed(302, s_file);
    CHBCentralRegistryProperty &registry = m_controller->device()->centralRegistry();
    unsigned char fblockId = ANY_ID;
    unsigned char instanceId = ANY_ID;
    if (registry.hasFilter() && event.opType != OP_ERROR) {
        CHBMessageStream filter(registry.filter());
        int length = filter.m_size;
        if (length > 0)
            filter.read(&fblockId, 1);
        if (length > 1)
            filter.read(&instanceId, 1);
    }
    CHBMOSTServiceBroker *broker = m_controller->broker();
    if (broker) {
        int state = broker->servicesState();
        CHBMOSTServiceAddressCopy copy(broker->services());
        CHBMOSTServiceAddressList &services = copy;
        if (state == ATTRIBUTE_VALID) {
            int count = services.count();
            if (count > 0) {
                CHBMessageStream entries;
                if (fblockId == ANY_ID) {
                    if (instanceId == ANY_ID) {
                        int i = 0;
                        while (i < count)
                            appendRegistryEntry(services.at(i++), entries, SCOPE_ENTRY);
                        registry.setEntries(entries);
                    } else {
                        registry.setPendingError(ERROR_WRONG_PARAMETER_VALUE);
                    }
                } else if (fblockId == 0) {
                    registry.setPendingError(ERROR_WRONG_PARAMETER_VALUE);
                    CHBMessageStream info;
                    info.writeByte(static_cast<unsigned char>(FILTER_POSITION));
                    info.writeByte(static_cast<unsigned char>(fblockId));
                    registry.setErrorData(info);
                } else if (instanceId == ANY_ID) {
                    int isFound = 0;
                    for (int i = 0; i < count; i++) {
                        const CHBMOSTServiceAddress &service = services.at(i);
                        if (service.fblockKey() >> 8 == fblockId) {
                            appendRegistryEntry(service, entries, SCOPE_ENTRY);
                            isFound = 1;
                        }
                    }
                    if (!isFound || fblockId >= FIRST_SYSTEM_FBLOCK) {
                        registry.setPendingError(ERROR_WRONG_VALUE);
                        CHBMessageStream info;
                        info.writeByte(static_cast<unsigned char>(FILTER_POSITION));
                        info.writeByte(static_cast<unsigned char>(fblockId));
                        registry.setErrorData(info);
                    } else {
                        registry.setEntries(entries);
                    }
                } else if (instanceId == 0 && hbKeepsFixedInstance() == 0) {
                    int isFound = 0;
                    int i = 0;
                    while (i < count) {
                        const CHBMOSTServiceAddress &service = services.at(i);
                        if (service.fblockKey() >> 8 == fblockId) {
                            isFound = 1;
                            appendRegistryEntry(service, entries, SCOPE_ENTRY);
                        }
                        i++;
                        if (i >= count)
                            break;
                        if (isFound)
                            break;
                    }
                    if (!isFound) {
                        registry.setPendingError(ERROR_WRONG_VALUE);
                        CHBMessageStream info;
                        info.writeByte(static_cast<unsigned char>(FILTER_POSITION));
                        info.writeByte(static_cast<unsigned char>(fblockId));
                        registry.setErrorData(info);
                    } else {
                        registry.setEntries(entries);
                    }
                } else {
                    int index = services.find(CHBMOSTServiceAddress(0, instanceId | fblockId << 8, 0, 1));
                    if (index != -1 && fblockId < FIRST_SYSTEM_FBLOCK) {
                        const CHBMOSTServiceAddress &service =
                            static_cast<const CHBMOSTServiceAddressList &>(services).at(index);
                        if (service.fblockKey() >> 8 != fblockId)
                            hbAssertFailed(462, s_file);
                        if ((service.fblockKey() & 0xff) != instanceId)
                            hbAssertFailed(463, s_file);
                        appendRegistryEntry(service, entries, SCOPE_ENTRY);
                        registry.setEntries(entries);
                    } else {
                        registry.setPendingError(ERROR_WRONG_VALUE);
                        CHBMessageStream info;
                        info.writeByte(static_cast<unsigned char>(FILTER_POSITION));
                        info.writeByte(static_cast<unsigned char>(fblockId));
                        info.writeByte(static_cast<unsigned char>(instanceId));
                        registry.setErrorData(info);
                    }
                }
            } else {
                registry.setPendingError(ERROR_NOT_AVAILABLE);
            }
        } else {
            registry.setPendingError(ERROR_NOT_AVAILABLE);
        }
    } else {
        registry.setPendingError(ERROR_NOT_AVAILABLE);
    }
    registry.setTarget(event.source);
    registry.send();
}
