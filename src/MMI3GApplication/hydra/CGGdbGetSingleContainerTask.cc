/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 memset=0x0804b7cc _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV27CGGdbGetSingleContainerTask=0x09810090 */
#include "CGGdbController.h"
#include "CGGdbHeapContainers.h"

extern const CGnTraceContext traceCreate __asm__("d_09810444");
extern const CGnTraceContext traceExecute __asm__("d_09810450");
extern const char textLevelInRange[] __asm__("s_09810360");
extern const char textLevelOverflow[] __asm__("s_0981038c");
extern const char textTileNotNull[] __asm__("s_098103a4");
extern const char textCanNotLoadTile[] __asm__("s_098103b8");
extern const char textBagNotNull[] __asm__("s_098103cc");
extern const char textCanNotCreateBag[] __asm__("s_098103e0");
extern const char textResult[] __asm__("s_098103f4");
extern const char textTaskNotNull[] __asm__("s_098102b4");
extern const char textCanNotInstantiate[] __asm__("s_098102d4");

bool CGGdbGetSingleContainerTask::create(CGGdbController *controller, SGGdbDatabase *database, int token, int client,
                                         unsigned layer, unsigned long long container,
                                         CGGdbGetSingleContainerTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGGdbGetSingleContainerTask(controller, database);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 86, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    task->m_position = container;
    return true;
}

double getThreadSeconds() __asm__("FUN_080b554c");
void releaseMemory(CGHydraServer *server, int time) __asm__("FUN_080af970");

class CGGdbTileReference : public CHeapReference {
public:
    CGGdbTileContainer *get() const { return static_cast<CGGdbTileContainer *>(m_object); }
};

class CGGdbTileAttributesReference : public CHeapReference {
public:
    CGGdbTileAttributesContainer *get() const { return static_cast<CGGdbTileAttributesContainer *>(m_object); }
};

CGGdbTileReference loadTile(CGGdbDatabase *gdb, unsigned index, int isWaiting, unsigned level) __asm__("FUN_08cb2fc4");
CGGdbTileAttributesReference createTileAttributes(CGGdbTileContainer *tile, int option) __asm__("FUN_08cace90");
void initialize(CGGdbTileAttributesContainer *container, const CGGdbTileReference &tile) __asm__("FUN_08cab28c");
int addReference(CGGdbTileContainer *container) __asm__("FUN_08cac0ec");
void addReference(CGGdbTileAttributesContainer *container) __asm__("FUN_08caaf74");

bool CGGdbGetSingleContainerTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    CGHydraServer *server = m_controller->m_server;
    CGnTimeText text;
    CGnTimeText threadText;
    CGGdbTileReference tile;
    CGGdbTileAttributesReference attributes;
    double seconds = getSeconds();
    double threadSeconds = getThreadSeconds();
    unsigned short level = m_layer - m_database->m_firstLayer;
    if (level >= m_database->m_database.get()->m_levelAmount) {
        GN_ASSERT(&traceExecute, GnError, 127, textLevelInRange, (textLevelOverflow));
    } else {
        unsigned index = getLow(m_position);
        unsigned high = getHigh(m_position);
        tile = loadTile(m_database->m_database.get(), index, 0, high);
        if (!tile.get()) {
            releaseMemory(server, 1000);
            tile = loadTile(m_database->m_database.get(), index, 1, high);
        }
        if (!tile.get()) {
            GN_ASSERT(&traceExecute, GnError, 150, textTileNotNull, (textCanNotLoadTile));
        } else {
            attributes = createTileAttributes(tile.get(), 1);
            if (!attributes.get()) {
                GN_ASSERT(&traceExecute, GnError, 160, textBagNotNull, (textCanNotCreateBag));
            } else {
                if (!attributes.get()->m_attributes.isInitialized())
                    initialize(attributes.get(), tile);
                addReference(tile.get());
                addReference(attributes.get());
                const char *heapBase = (const char *)server->m_heapBase;
                m_container.m_type = SGGdbContainer::Tile;
                m_container.m_offset = (const char *)tile.get()->m_28 - heapBase;
                m_container.m_layer = (const char *)&attributes.get()->m_attributes - heapBase;
                seconds = getSeconds() - seconds;
                threadSeconds = getThreadSeconds() - threadSeconds;
                GN_TRACE(&traceExecute, GnInfo,
                         (textResult, m_layer, (unsigned)(m_position >> 32), (unsigned)m_position,
                          formatTime(seconds, text), formatTime(threadSeconds, threadText)));
                m_result = 1;
                return true;
            }
        }
    }
    delayThread(500);
    return true;
}
