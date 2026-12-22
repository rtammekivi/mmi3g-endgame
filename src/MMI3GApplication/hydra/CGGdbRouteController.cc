/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN12CGControllerC2EP13CGHydraServer=0x0924669c _ZN12CGControllerD2Ev=0x092466b0 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV20CGGdbRouteController=0x0980cbe8 _ZN20CGGdbRouteControllerC1EP13CGHydraServerP15CGGdbController=0x08c90bbc _ZN20CGGdbRouteControllerD1Ev=0x08c90b04 _ZN20CGGdbRouteControllerD0Ev=0x08c90a48 _ZN21CGGdbCarPosControllerD1Ev=0x08c962c0 _ZN21CGGdbRouteTileBuilderD1Ev=0x08cb8ba8 _ZN22CGGdbRawRouteReferenceC1Ev=0x08c90248 _ZN28CGGdbConvertedRouteReferenceC1Ev=0x08c901b4 _ZN20SGGdbRouteConversionC1Ev=0x08c907cc _ZN7CHBListI15SGGdbRouteLayerEC1Ev=0x08c90564 _ZN7CHBListI15SGGdbRouteLayerEC2Ev=0x08c90564 _ZN7CHBListI20SGGdbRouteConversionEC1Ev=0x08c90828 _ZN7CHBListI20SGGdbRouteConversionEC2Ev=0x08c90828 _ZN7CHBListI15SGGdbRouteLayerED2Ev=0x08c90990 _ZN7CHBListI20SGGdbRouteConversionED2Ev=0x08c909e4 _ZN7CHBListI15SGGdbRouteLayerE6resizeEiRKS0_=0x08c910f4 _ZN7CHBListI15SGGdbRouteLayerEixEi=0x08c91274 _ZN7CHBListI20SGGdbRouteConversionEixEi=0x08c9216c _ZN9CGGdbListI20SGGdbRouteConversionE10removeLastEv=0x08c905bc */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbMostRouteProvider.h"
#include "CGGdbRoutePosition.h"

extern const CGnTraceContext traceDestroy __asm__("d_0980e268");
extern const CGnTraceContext traceAddProvider __asm__("d_0980e274");
extern const CGnTraceContext traceOpenDirect __asm__("d_0980e280");
extern const CGnTraceContext traceGetMultipleContainers __asm__("d_0980e28c");
extern const CGnTraceContext traceCreate __asm__("d_0980e298");
extern const CGnTraceContext traceClose __asm__("d_0980e2a4");
extern const CGnTraceContext traceRemoveConversion __asm__("d_0980e2e0");
extern const CGnTraceContext traceResume __asm__("d_0980e304");
extern const char textDestroy[] __asm__("s_0980ccc8");
extern const char textProviderAmount[] __asm__("s_0980cd4c");
extern const char textTooManyProviders[] __asm__("s_0980cd78");
extern const char textFalse[] __asm__("s_0980cdd8");
extern const char textCanNotCreateProvider[] __asm__("s_0980cde0");
extern const char textProviderAdded[] __asm__("s_0980ce18");
extern const char textProvidesPosition[] __asm__("s_0980ce6c");
extern const char textReplacement[] __asm__("s_0980ce9c");
extern const char textNoPositionProvider[] __asm__("s_0980cef0");
extern const char textNoPlace[] __asm__("s_0980cf08");
extern const char textOpenDirect[] __asm__("s_0980cf94");
extern const char textFalseCondition[] __asm__("s_0980d224");
extern const char textStillToDo[] __asm__("s_0980d22c");
extern const char textCanNotInstantiateQueue[] __asm__("s_0980d488");
extern const char textCreate[] __asm__("s_0980d5d4");
extern const char textConvertQueueName[] __asm__("s_0980d5f0");
extern const char textConvertQueueNotNull[] __asm__("s_0980d60c");
extern const char textMatchQueueName[] __asm__("s_0980d638");
extern const char textMatchQueueNotNull[] __asm__("s_0980d650");
extern const char textEmpty[] __asm__("d_0980d720");
extern const char textIndexInRange[] __asm__("s_0980dc3c");
extern const char textResumed[] __asm__("s_0980dff8");

template <> CHBList<SGGdbRouteLayer>::CHBList();
template <> CHBList<SGGdbRouteLayer>::~CHBList();
template <> void CHBList<SGGdbRouteLayer>::resize(int n, const SGGdbRouteLayer &fill);
template <> SGGdbRouteLayer &CHBList<SGGdbRouteLayer>::operator[](int i);
template <> CHBList<SGGdbRouteConversion>::CHBList();
template <> CHBList<SGGdbRouteConversion>::~CHBList();
template <> SGGdbRouteConversion &CHBList<SGGdbRouteConversion>::operator[](int i);
template <> void CGGdbList<SGGdbRouteConversion>::removeLast();

void CGGdbRouteController::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnStatus, (textDestroy));
    m_gdbController->setRouteController(0);
    m_server->deregisterController(this);
    if (m_convertTaskQueue) {
        m_convertTaskQueue->destroy();
        m_convertTaskQueue = 0;
    }
    if (m_matchTaskQueue) {
        m_matchTaskQueue->destroy();
        m_matchTaskQueue = 0;
    }
    delete this;
}

bool CGGdbRouteController::addRouteProvider(unsigned char navId, bool providesPosition)
{
    CGnTraceScope trace(&traceAddProvider);
    if (m_providerAmount == MaximumNavInstances) {
        GN_ASSERT(&traceAddProvider, GnError, 186, textProviderAmount, (textTooManyProviders));
        return false;
    }
    CGGdbMostRouteProvider *provider = 0;
    if (!CGGdbMostRouteProvider::create(provider, this, navId)) {
        GN_ASSERT(&traceAddProvider, GnError, 196, textFalse, (textCanNotCreateProvider, navId));
        return false;
    }
    for (int i = 0; i < MaximumNavInstances; i++) {
        if (m_providers[i] == 0) {
            m_providers[i] = provider;
            m_navIds[i] = navId;
            m_providerAmount++;
            GN_TRACE(&traceAddProvider, GnInfo, (textProviderAdded, navId, i));
            if (providesPosition) {
                if (m_positionProvider == 0) {
                    m_positionProvider = provider;
                    GN_TRACE(&traceAddProvider, GnInfo, (textProvidesPosition, navId));
                } else {
                    GN_ASSERT(&traceAddProvider, GnError, 225, textNoPositionProvider, (textReplacement));
                }
            }
            return true;
        }
    }
    CGGdbMostRouteProvider::destroy(provider);
    GN_ASSERT(&traceAddProvider, GnError, 237, textFalse, (textNoPlace));
    return false;
}

bool CGGdbRouteController::openDirect(const CHBString &fileName)
{
    CGnTraceScope trace(&traceOpenDirect);
    GN_ASSERT(&traceOpenDirect, GnError, 251, textFalse, (textOpenDirect));
    return false;
}

void CGGdbRouteController::requestGetMultipleContainers(int token, int client, unsigned layer,
                                                        CHBList<unsigned long long> containers)
{
    CGnTraceScope trace(&traceGetMultipleContainers);
    GN_DEBUG();
    GN_ASSERT(&traceGetMultipleContainers, GnWarning, 1258, textFalseCondition, (textStillToDo));
    m_server->errorGetMultipleContainers(token);
}

void CGGdbRouteController::responseContainersInArea(int token, int client, const CHBList<SGContainerElement> &containers,
                                                    int success)
{
    CGnTraceNull trace;
    GN_DEBUG();
    if (success)
        m_server->responseContainersInArea(token, client, containers);
    else
        m_server->errorGetContainersInArea(token);
}

void CGGdbRouteController::responseSingleContainer(int token, int client, const SGSingleContainer &container,
                                                   int success)
{
    CGnTraceNull trace;
    GN_DEBUG();
    if (success)
        m_server->responseSingleContainer(token, client, container);
    else
        m_server->errorGetSingleContainer(token);
}

bool CGGdbRouteController::requestSetPreferredScale(unsigned scale)
{
    CGnTraceNull trace;
    if (m_carPosController)
        m_carPosController->repeatLastRouteConversion();
    return true;
}

bool CGGdbRouteController::requestSetPositionUpdateFrequency(unsigned interval)
{
    CGnTraceNull trace;
    bool result = false;
    if (m_routePosition) {
        m_routePosition->setUpdateFrequency(interval);
        result = true;
    }
    if (m_positionProvider)
        result = m_positionProvider->requestSetPositionUpdateFrequency(interval);
    return result;
}

bool CGGdbRouteController::getRoute(const SGRouteKey &key, CHeapReference &rawRoute)
{
    int index = findProvider(key.m_index);
    if (index < 0) {
        rawRoute.release();
        return false;
    }
    CGGdbRouteAdministratorReference administrator = m_providers[index]->getRouteAdministrator(0);
    if (administrator.isNull()) {
        rawRoute.release();
        return false;
    }
    return getRawRoute(administrator.m_object, key, rawRoute) == 0;
}

void CGGdbRouteController::checkProviders()
{
    for (unsigned char i = 0; i < m_providerAmount; i++) {
        if (m_providers[i])
            m_providers[i]->updateGdbState();
    }
}

CGGdbRouteController::~CGGdbRouteController()
{
    CGnTraceNull trace;
    m_convertTaskQueue = 0;
    m_matchTaskQueue = 0;
    for (int i = 0; i < MaximumNavInstances; i++) {
        m_navIds[i] = -1;
        CGGdbMostRouteProvider::destroy(m_providers[i]);
    }
    delete m_carPosController;
    delete m_routePosition;
    delete m_tileBuilder;
}

CGGdbRouteController::CGGdbRouteController(CGHydraServer *server, CGGdbController *gdbController)
    : CGController(server), m_convertTaskQueue(0), m_matchTaskQueue(0), m_gdbController(gdbController),
      m_positionProvider(0), m_providerAmount(0), m_nextLayer(1), m_tileBuilder(0)
{
    CGnTraceNull trace;
    m_routePosition = 0;
    m_carPosController = 0;
    m_isConversionRunning = 0;
    for (int i = 0; i < MaximumNavInstances; i++) {
        m_navIds[i] = -1;
        m_providers[i] = 0;
    }
}

void CGGdbRouteController::create(CGHydraServer *server, CGGdbController *gdbController,
                                  CGGdbRouteController *&controller)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnStatus, (textCreate));
    controller = new CGGdbRouteController(server, gdbController);
    if (controller) {
        CGTaskQueue::create(CHBString(textConvertQueueName), 1, controller->m_convertTaskQueue);
        if (!controller->m_convertTaskQueue)
            GN_ASSERT(&traceCreate, GnError, 141, textConvertQueueNotNull, (textCanNotInstantiateQueue));
        CGTaskQueue::create(CHBString(textMatchQueueName), 1, controller->m_matchTaskQueue);
        if (!controller->m_matchTaskQueue)
            GN_ASSERT(&traceCreate, GnError, 144, textMatchQueueNotNull, (textCanNotInstantiateQueue));
    }
}

bool CGGdbRouteController::close(CGFileResource *resource)
{
    CGnTraceScope trace(&traceClose);
    if (m_routes.count() == 0)
        return false;
    CGGdbDatabaseReference database = m_gdbController->getDatabase(0);
    if (database.isValid())
        return false;
    m_routes.resize(0, SGGdbRouteLayer());
    m_changed = 1;
    m_server->sendLayerEvent();
    if (m_routePosition)
        m_routePosition->onClose();
    return true;
}

int CGGdbRouteController::findRoute(const SGRouteKey &key)
{
    for (int i = 0; i < m_routes.count(); i++) {
        if (key == m_routes[i].m_key)
            return i;
    }
    return -1;
}

int CGGdbRouteController::findLayer(unsigned short layer)
{
    for (int i = 0; i < m_routes.count(); i++) {
        if ((unsigned short)(layer - m_routes[i].m_firstLayer) < m_routes[i].m_layerAmount)
            return i;
    }
    return -1;
}

void CGGdbRouteController::removeConversionTask(int index)
{
    CGnTraceScope trace(&traceRemoveConversion);
    if (index < m_conversions.count()) {
        int last = m_conversions.count() - 1;
        if (index != last)
            m_conversions[index] = m_conversions[last];
        m_conversions[last].reset();
        m_conversions.removeLast();
    } else {
        GN_ASSERT(&traceRemoveConversion, GnError, 781, textIndexInRange, (textEmpty));
    }
}

void CGGdbRouteController::checkBusy()
{
    if (m_conversions.count() > 0 && m_isConversionRunning == 0 && !m_server->isBusy(1))
        handleConversionTasks();
}

void CGGdbRouteController::releaseMemory()
{
    CGnTraceScope trace(&traceResume);
    if (m_isConversionRunning == 0) {
        handleConversionTasks();
        if (m_isConversionRunning)
            GN_TRACE(&traceResume, GnInfo, (textResumed));
    }
}
