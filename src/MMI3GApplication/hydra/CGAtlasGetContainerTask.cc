/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN23CGAtlasGetContainerTaskC1EP17CGAtlasControllerP15SGAtlasDatabase=0x08c8e7b8 _ZN23CGAtlasGetContainerTaskD1Ev=0x08c8e89c _ZN23CGAtlasGetContainerTaskD0Ev=0x08c8e810 _ZTV23CGAtlasGetContainerTask=0x0980bdd8 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN7CHBListIyEC1Ev=0x083f97a4 _ZN7CHBListIyED1Ev=0x080afab8 _ZN7CHBListIyEaSERKS0_=0x084607c8 _ZN7CHBListIyEixEi=0x08407628 _ZN7CHBListIyE6removeEii=0x087dbde0 _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN7CHBListI17SGSingleContainerED1Ev=0x08c87cec _ZN7CHBListI17SGSingleContainerE6removeEii=0x08c8e2ac _ZN7CHBListI17SGSingleContainerE6insertEiiPKS0_=0x08c8e500 _Z10hbListCopyI17SGSingleContainerEvPT_PKS1_i=0x08c88044 _ZN14CHeapReferenceD1Ev=0x08cc48ec _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"

extern const CGnTraceContext traceCreate __asm__("d_0980c174");
extern const char textTaskNotNull[] __asm__("s_0980bf64");
extern const char textCanNotInstantiate[] __asm__("s_0980bf80");

template <> CHBList<unsigned long long>::CHBList();
template <> CHBList<unsigned long long>::~CHBList();
template <> CHBList<unsigned long long> &CHBList<unsigned long long>::operator=(const CHBList<unsigned long long> &other);
template <> void CHBList<unsigned long long>::remove(int first, int last);
template <> unsigned long long &CHBList<unsigned long long>::operator[](int i);
template <> CHBList<SGSingleContainer>::~CHBList();
template <> void CHBList<SGSingleContainer>::remove(int first, int last);

CGAtlasGetContainerTask::CGAtlasGetContainerTask(CGAtlasController *controller, SGAtlasDatabase *database)
    : m_controller(controller), m_database(database), m_single(0), m_token(0), m_client(0), m_layer(0), m_result(0)
{
    CGnTraceNull trace;
}

CGAtlasGetContainerTask::~CGAtlasGetContainerTask()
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

bool CGAtlasGetContainerTask::create(CGAtlasController *controller, SGAtlasDatabase *database, int single, int token, int client,
    unsigned layer, const CHBList<unsigned long long> &handles, CGAtlasGetContainerTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGAtlasGetContainerTask(controller, database);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 97, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_single = single;
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    task->m_handles = handles;
    return true;
}
