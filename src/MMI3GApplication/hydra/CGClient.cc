/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memset=0x0804b7cc _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN15CHBSharedMemoryD1Ev=0x08c7b53c _ZN24CGHydraInterfaceListenerC2Ev=0x08c8a400 _ZN24CGHydraInterfaceListenerD2Ev=0x08c8a41c _ZTV8CGClient=0x09808df8 _ZN8CGClientC1Ev=0x08c855e4 _ZN8CGClientD1Ev=0x08c8532c _ZN8CGClientD0Ev=0x08c85164 _Z10hbListCopyIP8CGClientEvPT_PKS2_i=0x08c8505c _ZN7CHBListIP8CGClientE7reserveEi=0x08c8509c _ZN7CHBListIP8CGClientE6resizeEiRKS1_=0x08c85100 _ZN7CHBListIP8CGClientE6insertEiiPKS1_=0x08c854ec _ZN7CHBListIP8CGClientEixEi=0x08c84da8 */
#include "CGClient.h"
#include "CGClientLayers.h"
#include "CGnSystem.h"

extern const CGnTraceContext traceDestroy __asm__("d_09809d10");
extern const CGnTraceContext traceCreate __asm__("d_09809d88");
extern const CGnTraceContext traceEvent __asm__("d_09809da0");
extern const char textDestroy[] __asm__("s_09808e68");
extern const char textFalse[] __asm__("s_09809304");
extern const char textUnknownEvent[] __asm__("s_09809a98");
extern const char textCreate[] __asm__("s_0980979c");
extern const char textProcess[] __asm__("s_098097b0");
extern const char textCanNotInstantiate[] __asm__("s_098097d8");
extern const char textClientNotNull[] __asm__("s_098097f8");
extern const char textInterfaceName[] __asm__("s_09809808");
extern const char textNoInterface[] __asm__("d_09809818");
extern const char textInterfaceNotNull[] __asm__("s_09809858");
extern CMutex clientsMutex __asm__("d_09d0aeec");
extern CHBList<CGClient *> clients __asm__("d_09d0af0c");

extern const char textFile[] __asm__("s_09809750");

struct CHBThreadInfo {
    int getThreadNumber() const { return m_threadNumber; }

    unsigned short m_threadNumber;
    int m_processId;
    int m_threadId;
    int m_processNumber;
    int m_16[2];
    const char *m_processName;
    char m_threadName[68];
};

int hbThreadId() __asm__("FUN_08083014");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");
void initializeClients(CGClient *client) __asm__("FUN_08c87418");

template <> CGClient *&CHBList<CGClient *>::operator[](int i);
template <class T> void hbListCopy(T *to, const T *from, int n)
{
    if ((to == 0 || from == 0 || n < 0) != 0) {
        hbAssertFailed(51, textFile);
        return;
    }
    while (n-- > 0)
        to[n] = from[n];
}

template void hbListCopy(CGClient **to, CGClient *const *from, int n);
template void CHBList<CGClient *>::reserve(int n);
template void CHBList<CGClient *>::resize(int n, CGClient *const &fill);

void CGClient::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnStatus, (textDestroy));
    for (unsigned i = 0; i < AccessorFactoryAmount; i++) {
        if (m_accessorFactorys[i]) {
            m_accessorFactorys[i]->destroy();
            m_accessorFactorys[i] = 0;
        }
    }
    if (m_sharedMemory) {
        m_sharedMemory->unmap();
        m_sharedMemory->remove();
        delete m_sharedMemory;
    }
    if (m_interfaceProxy)
        closeHydraInterface(m_interfaceProxy);
    delete this;
    closeTrace();
    closeClock();
}

void CGClient::processEvent(const CGHydraEvent &event)
{
    CGnTraceScope trace(&traceEvent);
    const CGHydraEventHeader &header = event.m_header;
    switch (event.m_header.m_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        processRequestEvent(event);
        break;
    case ResponseCreate:
    case ResponseGetSingleContainer:
    case ResponseGetContainersInArea:
    case ResponseTestOpenFromFile:
    case ResponseGetLayersForClass:
    case ResponseGetClassesOfLayer:
    case ResponseGetExtendedElementInformation:
    case ResponseGetMatchedPositionOnRoute:
    case ResponseIsNavigablePosition:
        processResponseEvent(event);
        break;
    case AttributeLayers:
    case AttributePosition:
    case AttributeContainer:
    case AttributeNavigableRange:
    case AttributeErrorPending:
        processAttributeEvent(event);
        break;
    default:
        GN_ASSERT(&traceEvent, GnError, 1121, textFalse, (textUnknownEvent, header.m_id, header.m_type));
        break;
    }
}

CGClient::CGClient()
    : m_interfaceProxy(0), m_sharedMemory(0), m_sharedMemoryAddress(0), m_accessorFactorys(), m_requests(),
      m_requestIndex(0), m_accessor(0), m_accessorState(0), m_containers(0), m_containersLayer(0), m_success(0),
      m_layer(0), m_layersState(0), m_areaCount(0), m_singleCount(0), m_freeCount(0), m_layersForClassCount(0),
      m_classesOfLayerCount(0), m_extendedCount(0), m_matchedPositionCount(0)
{
    CGnTraceNull trace;
    for (unsigned i = 0; i < AccessorFactoryAmount; i++)
        m_accessorFactorys[i] = 0;
    for (unsigned j = 0; j < RequestAmount; j++) {
        m_requests[j].m_id = -1;
        m_requests[j].m_consumer = 0;
    }
    m_updateInterval = 0xffffffff;
    m_lastUpdate = 0;
    CHeapLock lock(clientsMutex);
    CGClient *client = this;
    clients.insert(clients.count(), 1, &client);
}

CGClient::~CGClient()
{
    CGnTraceNull trace;
    m_interfaceProxy = 0;
    m_sharedMemory = 0;
    m_sharedMemoryAddress = 0;
    for (unsigned i = 0; i < AccessorFactoryAmount; i++)
        m_accessorFactorys[i] = 0;
    m_layerConsumers.clear();
    m_positionConsumers.clear();
    m_containerConsumers.clear();
    for (unsigned j = 0; j < RequestAmount; j++) {
        m_requests[j].m_id = -1;
        m_requests[j].m_consumer = 0;
    }
    m_requestIndex = 0;
    m_accessor = 0;
    m_accessorState = 0;
    m_containers = 0;
    m_containersLayer = 0;
    m_success = 0;
    m_layer = 0;
    for (int k = 0; k < m_layers.count(); k++) {
        CGClientLayer *layer = m_layers[k];
        if (layer)
            layer->destroy();
    }
    m_layers.clear();
    m_layersState = 0;
    CHeapLock lock(clientsMutex);
    for (int n = 0; n < clients.count(); n++) {
        if (this == clients[n]) {
            if (n != clients.count() - 1)
                clients[n] = clients[clients.count() - 1];
            clients.resize(clients.count() - 1, 0);
        }
    }
}

bool CGClient::create(CGClientConsumer *consumer, CGClient *&client)
{
    openClock();
    openTrace();
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnStatus, (textCreate));
    CHBThreadInfo thread = hbThreadInfo(hbThreadId());
    GN_TRACE(&traceCreate, GnStatus,
             (textProcess, thread.m_processId, thread.m_processNumber, thread.m_processName, thread.getThreadNumber(),
              thread.m_threadId, thread.m_threadName));
    client = new CGClient;
    if (!client) {
        GN_ASSERT(&traceCreate, GnError, 264, textClientNotNull, (textCanNotInstantiate));
    } else {
        client->m_interfaceProxy = openHydraInterface(textInterfaceName);
        if (!client->m_interfaceProxy) {
            GN_ASSERT(&traceCreate, GnError, 273, textInterfaceNotNull, (textNoInterface));
        } else {
            initializeClients(client);
            client->m_interfaceProxy->requestAttribute(AttributeLayers, client);
            client->m_interfaceProxy->requestAttribute(AttributePosition, client);
            client->m_interfaceProxy->requestAttribute(AttributeContainer, client);
            client->m_interfaceProxy->requestAttribute(AttributeNavigableRange, client);
            client->m_interfaceProxy->requestAttribute(AttributeErrorPending, client);
            Request &request = client->m_requests[0];
            client->m_requestIndex = 1;
            request.m_consumer = consumer;
            request.m_id = client->m_interfaceProxy->requestCreate(client, (int)consumer);
            return true;
        }
        if (client)
            delete client;
        client = 0;
    }
    closeTrace();
    closeClock();
    return false;
}
