/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN30CGAtlasGetSurfaceContainerTaskC1EP17CGAtlasControllerP15SGAtlasDatabase=0x08c8e254 _ZN30CGAtlasGetSurfaceContainerTaskD1Ev=0x08c8e3a8 _ZN30CGAtlasGetSurfaceContainerTaskD0Ev=0x08c8e31c _ZTV30CGAtlasGetSurfaceContainerTask=0x0980ba34 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN7CHBListIyEC1Ev=0x083f97a4 _ZN7CHBListIyED1Ev=0x080afab8 _ZN7CHBListIyEaSERKS0_=0x084607c8 _ZN7CHBListIyEixEi=0x08407628 _ZN7CHBListIyE6removeEii=0x087dbde0 _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN7CHBListI17SGSingleContainerED1Ev=0x08c87cec _ZN7CHBListI17SGSingleContainerE6removeEii=0x08c8e2ac _ZN7CHBListI17SGSingleContainerE6insertEiiPKS0_=0x08c8e500 _Z10hbListCopyI17SGSingleContainerEvPT_PKS1_i=0x08c88044 _ZN14CHeapReferenceD1Ev=0x08cc48ec _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"

extern const CGnTraceContext traceCreate __asm__("d_0980bdc0");
extern const char textTaskNotNull[] __asm__("s_0980bce4");
extern const char textCanNotInstantiate[] __asm__("s_0980bd00");
extern const CGnTraceContext traceExecute __asm__("d_0980bdcc");
extern const char textResult[] __asm__("s_0980bd64");

double getThreadSeconds() __asm__("FUN_080b554c");
bool getSurfaceContainer(CHeapObject *surface, unsigned long long container, CHeapReference &reference)
    __asm__("FUN_08ca6b0c");

struct CGSurfaceContainer : public CHeapObject {
    CGSurfaceContainer();

    int m_data[1];
};

template <> CHBList<unsigned long long>::CHBList();
template <> CHBList<unsigned long long>::~CHBList();
template <> CHBList<unsigned long long> &CHBList<unsigned long long>::operator=(const CHBList<unsigned long long> &other);
template <> void CHBList<unsigned long long>::remove(int first, int last);
template <> unsigned long long &CHBList<unsigned long long>::operator[](int i);
template <> CHBList<SGSingleContainer>::~CHBList();

template <> void CHBList<SGSingleContainer>::remove(int first, int last);

template void CHBList<SGSingleContainer>::insert(int index, int n, const SGSingleContainer *values);

CGAtlasGetSurfaceContainerTask::CGAtlasGetSurfaceContainerTask(CGAtlasController *controller, SGAtlasDatabase *database)
    : m_controller(controller), m_database(database), m_single(0), m_token(0), m_client(0), m_layer(0), m_result(0)
{
    CGnTraceNull trace;
}

CGAtlasGetSurfaceContainerTask::~CGAtlasGetSurfaceContainerTask()
{
    CGnTraceNull trace;
    m_single = 0;
    m_token = 0;
    m_client = 0;
    m_layer = 0;
    removeAll(m_handles);
    removeAll(m_containers);
    m_result = 0;
}

bool CGAtlasGetSurfaceContainerTask::create(CGAtlasController *controller, SGAtlasDatabase *database, int single, int token, int client,
    unsigned layer, const CHBList<unsigned long long> &handles, CGAtlasGetSurfaceContainerTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGAtlasGetSurfaceContainerTask(controller, database);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 113, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_single = single;
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    task->m_handles = handles;
    return true;
}

bool CGAtlasGetSurfaceContainerTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    double seconds = getSeconds();
    double threadSeconds = getThreadSeconds();
    for (int i = 0; i < m_handles.count(); i++) {
        CHeapReference reference;
        if (getSurfaceContainer(m_database->m_surface.m_object, m_handles[i], reference) && reference.m_object) {
            reference->addReference();
            SGSingleContainer container;
            const char *data = (const char *)static_cast<CGSurfaceContainer *>(reference.m_object)->m_data;
            container.m_type = 10;
            container.m_offset = data - (const char *)m_controller->m_server->m_heapBase;
            m_containers.insert(m_containers.count(), 1, &container);
            m_result = true;
        }
    }
    if (m_result) {
        CGnTimeText text;
        CGnTimeText threadText;
        seconds = getSeconds() - seconds;
        threadSeconds = getThreadSeconds() - threadSeconds;
        GN_TRACE(&traceExecute, GnInfo,
                 (textResult, m_layer, getHigh(m_handles[0]), getLow(m_handles[0]), m_handles.count(),
                  formatTime(seconds, text), formatTime(threadSeconds, threadText)));
    } else {
        delayThread(500);
    }
    return true;
}
