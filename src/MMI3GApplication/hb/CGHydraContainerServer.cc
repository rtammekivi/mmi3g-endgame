/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionC1Eii=0x08084d62 _ZN12CHydraIdListC1ERKS_=0x080aff70 _ZN12CHydraIdListD1Ev=0x080afab8 _ZN14CHydraNameListC1Ev=0x08073e7c _ZN14CHydraNameListD1Ev=0x0804d504 _ZN12CHydraStatusC1Ev=0x080af630 _ZN12CHydraStatusD1Ev=0x080af978 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGHydraContainerServer.h"

unsigned hbStrlen(const char *text) __asm__("FUN_0804cc08");

extern const CGTraceInfo traceCreate __asm__("d_093dc6d4");
extern const CGTraceInfo traceErrorInArea __asm__("d_093dc6e0");
extern const CGTraceInfo traceErrorSingle __asm__("d_093dc6ec");
extern const CGTraceInfo traceErrorMultiple __asm__("d_093dc6f8");
extern const CGTraceInfo tracePositionFrequency __asm__("d_093dc704");
extern const CGTraceInfo traceLanguageId __asm__("d_093dc710");
extern const CGTraceInfo traceRegister __asm__("d_093dc71c");
extern const CGTraceInfo traceDeregister __asm__("d_093dc728");
extern const CGTraceInfo traceStartTimer __asm__("d_093dc734");
extern const char msgCreate[] __asm__("s_093db93c");
extern const char msgInterval[] __asm__("s_093dbb84");
extern const char msgChangingLanguage[] __asm__("s_093dbbb8");
extern const char msgRegister[] __asm__("s_093dbc5c");
extern const char msgReplacing[] __asm__("s_093dbc78");
extern const char msgControllerNull[] __asm__("s_093dbc98");
extern const char msgStartTimer[] __asm__("s_093dbcf8");
extern const char *memoryPrefix __asm__("d_09a58fd4");

CInterfaceVersion CGHydraServer::interfaceVersion()
{
    CGTraceMark mark;
    return CInterfaceVersion(1, 0);
}

static inline const char *nameOf(const CHydraMemory *memory)
{
    if (memory->m_name)
        return hbStrlen(memoryPrefix) + memory->m_name;
    return 0;
}

static inline int isValid(const CHydraMemory *memory)
{
    return memory->m_address != 0;
}

static inline int sizeOf(const CHydraMemory *memory)
{
    if (isValid(memory))
        return memory->m_size;
    return 0;
}

void CGHydraServer::requestCreate(const int &client)
{
    CGTraceScope scope(&traceCreate);
    CGTRACE(CGTRACE_CALL, &traceCreate, (msgCreate));
    if (m_memory) {
        CHBString name(nameOf(m_memory));
        int size = sizeOf(m_memory);
        responseCreate(client, name, size);
    } else {
        sendError(HYDRA_ERROR_NO_MEMORY);
    }
}

void CGHydraServer::requestGetContainersInArea(const int &client, const unsigned &id, const int &area)
{
    CGTraceMark mark;
    int token = createToken();
    unsigned controller = id >> 24;
    if (controller < 14 && m_controllers[controller] && area > 0) {
        m_controllers[controller]->getContainersInArea(token, client, id, &area);
        m_containerRequests[controller]++;
    } else {
        selectToken(token);
        sendError(HYDRA_ERROR_CONTAINERS_IN_AREA);
    }
}

void CGHydraServer::responseContainersInArea(int token, int count, const CHydraIdList &containers)
{
    CGTraceMark mark;
    selectToken(token);
    CHydraServerStub::responseGetContainersInArea(count, containers);
}

void CGHydraServer::errorGetContainersInArea(int token)
{
    CGTraceScope scope(&traceErrorInArea);
    selectToken(token);
    sendError(HYDRA_ERROR_CONTAINERS_IN_AREA);
}

void CGHydraServer::requestGetSingleContainer(const int &client, const unsigned &id, const CHydraPosition &position)
{
    CGTraceMark mark;
    int token = createToken();
    unsigned controller = id >> 24;
    if (controller < 14 && m_controllers[controller]) {
        m_controllers[controller]->getSingleContainer(token, client, id, position);
        m_singleRequests[controller]++;
    } else {
        selectToken(token);
        sendError(HYDRA_ERROR_SINGLE_CONTAINER);
    }
}

void CGHydraServer::responseSingleContainer(int token, int count, const CHydraIdList &containers)
{
    CGTraceMark mark;
    selectToken(token);
    CHydraServerStub::responseGetSingleContainer(count, containers);
}

void CGHydraServer::errorGetSingleContainer(int token)
{
    CGTraceScope scope(&traceErrorSingle);
    selectToken(token);
    sendError(HYDRA_ERROR_SINGLE_CONTAINER);
}

void CGHydraServer::requestGetMultipleContainers(const int &client, const unsigned &id, const CHydraIdList &containers)
{
    CGTraceMark mark;
    int token = createToken();
    unsigned controller = id >> 24;
    if (controller < 14 && m_controllers[controller]) {
        m_controllers[controller]->getMultipleContainers(token, client, id, containers);
        m_containerRequests[controller] += containers.count();
    } else {
        selectToken(token);
        sendError(HYDRA_ERROR_MULTIPLE_CONTAINERS);
    }
}

void CGHydraServer::responseMultipleContainers(int token, int count, const CHydraIdList &containers)
{
    CGTraceMark mark;
    selectToken(token);
    CHydraServerStub::responseGetMultipleContainers(count, containers);
}

void CGHydraServer::errorGetMultipleContainers(int token)
{
    CGTraceScope scope(&traceErrorMultiple);
    selectToken(token);
    sendError(HYDRA_ERROR_MULTIPLE_CONTAINERS);
}

int CGHydraServer::isReady()
{
    CGTraceMark mark;
    return 1;
}

void CGHydraServer::queueChanged(const CHydraServerEvent *event)
{
    CGTraceMark mark;
    int size = event->m_size;
    int used = event->m_used;
    responseGetQueue(size, used);
}

void CGHydraServer::requestSetMode(const int &mode)
{
    CGTraceMark mark;
    m_mode = mode;
    for (unsigned i = 0; i < 14; i++) {
        CGTraceMark mark;
        if (m_controllers[i])
            m_controllers[i]->setMode(mode);
    }
}

static inline void setFrequency(CHydraController *controller, int interval)
{
    if (controller)
        controller->setPositionUpdateFrequency(interval);
}

void CGHydraServer::requestSetPositionUpdateFrequency(const int &interval)
{
    CGTraceScope scope(&tracePositionFrequency);
    CGTRACE(CGTRACE_CALL, &tracePositionFrequency, (msgInterval, interval));
    for (unsigned i = 0; i < 14; i++) {
        setFrequency(m_controllers[i], interval);
    }
}

void CGHydraServer::requestSetLanguageId(const unsigned short &language)
{
    CGTraceScope scope(&traceLanguageId);
    if (m_language != language) {
        CGTRACE(CGTRACE_CHANGE, &traceLanguageId, (msgChangingLanguage, m_language, language));
    }
    m_language = language;
}

static inline int isSet(int value)
{
    return value;
}

void CGHydraServer::requestIsAvailable(const int &client, const int &type)
{
    int available = 0;
    for (unsigned i = 0; i < 14 && !isSet(available); i++) {
        if (m_controllers[i])
            available = m_controllers[i]->isAvailable(type);
    }
    responseIsAvailable(client, available);
}

void CGHydraServer::registerController(CHydraController *controller, unsigned id)
{
    CGTraceScope scope(&traceRegister);
    CGTRACE(CGTRACE_CALL, &traceRegister, (msgRegister, id));
    if (m_controllers[id]) {
        if (controller) {
            CGCHECK(CGTRACE_WARNING, &traceRegister, 1120, msgControllerNull, (msgReplacing));
        }
        m_controllers[id]->release();
    }
    m_controllers[id] = controller;
}

void CGHydraServer::deregisterController(CHydraController *controller)
{
    CGTraceScope scope(&traceDeregister);
    for (unsigned i = 0; i < 14; i++) {
        if (m_controllers[i] == controller)
            m_controllers[i] = 0;
    }
}

void CGHydraServer::startResourceCheckTimer()
{
    CGTraceScope scope(&traceStartTimer);
    CGTRACE(CGTRACE_CALL, &traceStartTimer, (msgStartTimer));
    m_resourceTimer.start(30000, 1);
}

void CGHydraServer::requestGetStatus(const int &client, const unsigned &id)
{
    CGTraceMark mark;
    unsigned controller = id >> 24;
    if (controller < 14 && m_controllers[controller]) {
        CHydraStatus status;
        m_controllers[controller]->getStatus(id, &status);
        responseGetStatus(client, status);
    } else {
        sendError(HYDRA_ERROR_STATUS);
    }
}

void CGHydraServer::requestGetContainer(const int &client, const int &type, const CHydraPosition &position, const unsigned *id)
{
    CGTraceMark mark;
    CHydraContainer container;
    container.m_state = 0;
    container.m_id = *id;
    container.m_position = position;
    container.m_parentId = container.m_id;
    container.m_parentPosition = container.m_position;
    container.m_type = type;
    container.m_level = 0;
    container.m_requested = position;
    unsigned controller = *id >> 24;
    if (controller < 14 && m_controllers[controller] && m_controllers[controller]->getContainer(client, *id, &container))
        return;
    responseGetContainer(client, container);
}

void CGHydraServer::requestGetNames(const int &client, const int &type)
{
    CGTraceMark mark;
    CHydraNameList names;
    for (unsigned i = 0; i < 14; i++) {
        if (m_controllers[i])
            m_controllers[i]->addNames(type, &names);
    }
    CHydraServerStub::responseGetNames(client, names);
}
