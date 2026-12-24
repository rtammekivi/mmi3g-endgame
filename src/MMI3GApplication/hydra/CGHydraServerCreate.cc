/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN13CGHydraServerC1Ev=0x080b0878 .rodata=0x093dc1c8 _ZTV13CGHydraServer=0x093db578 _ZN9CHBObjectC2Ev=0x08075388 _ZN17CGHydraServerStubC2Ev=0x08c87c90 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN13CHBStringListC1Ev=0x080642b0 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN15CHBSharedMemoryC1EPKcj=0x08c7b480 _ZN15CHBSharedMemoryD1Ev=0x08c7b53c _ZN15CHeapManagementC1EPvjti=0x080b76b4 _ZN20CGLayerEventReceiverC1Ev=0x080b50ac _ZN23CGResourceEventReceiverC1Ev=0x080b3e84 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 memset=0x0804b7cc sprintf=0x0804bf58 strlen=0x0804cc08 */
#include "CGHydraServer.h"
#include "CGFileResourceAdministrator.h"
#include "CGHydraEvents.h"
#include "CGTaskQueue.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CHBSharedMemory.h"

extern "C" int sprintf(char *text, const char *format, ...);
void initializeServers(CGHydraServer *server) __asm__("FUN_08c873d8");

struct CHBThreadInfo {
    int m_0[3];
    int m_processId;
    int m_10[20];
};

int hbThreadId() __asm__("FUN_08083014");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");
double getThreadSeconds() __asm__("FUN_080b554c");
void getHeapSize(unsigned &size) __asm__("FUN_08c873cc");
void setLayerEventReceiver(CGLayerEventReceiver *receiver) __asm__("FUN_080af0a0");
void setResourceEventReceiver(CGResourceEventReceiver *receiver) __asm__("FUN_080af0b4");

extern const CGnTraceContext traceCreate __asm__("d_093dc788");
extern int eventReceiverUsers __asm__("d_09a318b8");
extern CGLayerEventReceiver *layerEventReceiver __asm__("d_09a318b4");
extern CGResourceEventReceiver *resourceEventReceiver __asm__("d_09a318b0");

static inline void createEventReceivers()
{
    if (eventReceiverUsers == 0) {
        layerEventReceiver = new CGLayerEventReceiver;
        setLayerEventReceiver(layerEventReceiver);
        resourceEventReceiver = new CGResourceEventReceiver;
        setResourceEventReceiver(resourceEventReceiver);
    }
    eventReceiverUsers++;
}

CGHydraServer::CGHydraServer()
    : m_sharedMemory(0), m_heapBase(0), m_heapManagement(0), m_taskQueue(0), m_layerHandlers(), m_resourceTimer(this),
      m_884(50000), m_888(2), m_heapStatistic(this), m_busyTimer(this)
{
    openClock();
    openTrace();
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnStatus, ("Create Hydra Server"));
    printThreads();
    for (unsigned i = 0; i < LayerHandlerAmount; i++) {
        m_layerHandlers[i] = 0;
        m_layerVersions[i] = 0;
        m_layerCounts[i] = 0;
    }
    unsigned size;
    getHeapSize(size);
    CHeapManagement::start();
    m_heapBaseHint = size + 0x1cee360;
    char name[32] = "";
    CHBThreadInfo info = hbThreadInfo(hbThreadId());
    sprintf(name, "GHydraHeap.%d", info.m_processId);
    m_sharedMemory = new CHBSharedMemory(name, m_heapBaseHint);
    if (m_sharedMemory) {
        double time = getThreadSeconds();
        int isMapped = m_sharedMemory->map(0, 0, 0);
        time = getThreadSeconds() - time;
        if (isMapped) {
            CGnTimeText text;
            if (isTraceEnabled(GnStatus)) {
                CGnTraceMessage message(&traceCreate);
                message.print("SharedMemoryName=\"%s\", SharedMemorySize=%lu, Time=%s", m_sharedMemory->name(),
                              m_sharedMemory->mappedSize(), formatTime(time, text));
            }
            m_heapBase = m_sharedMemory->address();
            if (m_heapBase) {
                GN_TRACE(&traceCreate, GnStatus, ("SharedMemoryAddress=%08X", m_heapBase));
                m_heapManagement = new CHeapManagement(m_heapBase, m_sharedMemory->mappedSize(), 10000, 1);
                if (m_heapManagement) {
                    initializeServers(this);
                } else {
                    GN_ASSERT(&traceCreate, GnFatal, 205, "mHeap != Null", ("Can not instantiate CHeapManagement"));
                    m_heapBase = 0;
                }
            } else {
                GN_ASSERT(&traceCreate, GnFatal, 212, "mHeapBase != Null", ("Can not get shared memory"));
            }
        } else {
            GN_ASSERT(&traceCreate, GnFatal, 217, "New", ("Can not map shared memory"));
            m_sharedMemory->remove();
            delete m_sharedMemory;
            m_sharedMemory = 0;
        }
    } else {
        GN_ASSERT(&traceCreate, GnFatal, 226, "mSharedMemory != Null", ("Can not allocate shared memory"));
    }
    bool isCreated = CGTaskQueue::create("Server", 2, m_taskQueue);
    if (!isCreated)
        GN_ASSERT(&traceCreate, GnFatal, 231, "Status", ("Can not create CGTaskQueue"));
    createEventReceivers();
    CGFileResourceAdministrator *administrator;
    if (CGFileResourceAdministrator::create(this, administrator)) {
        m_resourceAdministrators.add(administrator);
        administrator->updateResourceNamePatterns();
    }
    m_heapStatistic.m_timer.start(10000, -1);
    m_heapStatistic.m_count = 0;
    m_heapStatistic.m_times[0] = 0;
    m_busyTimer.start(1000, -1);
    m_busyEnd = 0;
    m_isBusy = 0;
}
