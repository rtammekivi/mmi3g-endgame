/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CTrailTimerC1EP19CTrailTimerListener=0x08094968 _ZN11CTrailTimerD1Ev=0x08094ab4 _ZN15CMostTrackpointC1Ev=0x08e310a8 _ZN15CMostTrackpointD1Ev=0x08e310dc _ZN16CMostTrailDeviceC1Eh=0x08e28040 _ZN16CMostTrailDeviceD1Ev=0x08e27fa0 _ZN17CGMostTrailSotComC1ER17CGTrailController=0x08ca571c _ZN17CGMostTrailSotComD0Ev=0x08ca5648 _ZN17CGMostTrailSotComD1Ev=0x08ca56bc _ZN19CMostTrackpointDataC1Ev=0x08e30234 _ZN19CMostTrackpointDataD1Ev=0x08e30654 _ZN19CMostTrackpointListC1Ev=0x08e30a80 _ZN19CMostTrackpointListD1Ev=0x08e30ab0 _ZN19CTrailTimerListenerC2Ev=0x0808581c _ZN19CTrailTimerListenerD2Ev=0x080857fc _ZN20CTrailDeviceListenerC2Ev=0x080b44a4 _ZN20CTrailDeviceListenerD2Ev=0x080b43a4 _ZTV17CGMostTrailSotCom=0x098151c0 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CGTrailController.h"

extern const CGTraceInfo destroyInfo __asm__("d_0981585c");
extern const CGTraceInfo timerInfo __asm__("d_09815868");
extern const CGTraceInfo trackInfo __asm__("d_09815880");
extern const CGTraceInfo latestInfo __asm__("d_098158a4");
extern const CGTraceInfo requestInfo __asm__("d_098158d4");
extern const CGTraceInfo operableInfo __asm__("d_09815874");
extern const CGTraceInfo modeInfo __asm__("d_0981588c");
extern const CGTraceInfo memoryInfo __asm__("d_09815898");
extern const CGTraceInfo updateInfo __asm__("d_098158b0");
extern const CGTraceInfo dataInfo __asm__("d_098158bc");
extern const CGTraceInfo memoryRequestInfo __asm__("d_098158e0");
extern const CGTraceInfo createInfo __asm__("d_098158ec");
extern const char destroyText[] __asm__("s_09815268");
extern const char timerText[] __asm__("s_098152c8");
extern const char operableText[] __asm__("s_09815324");
extern const char operableName[] __asm__("s_0981530c");
extern const char inoperableName[] __asm__("s_09815318");
extern const char autoName[] __asm__("s_09815394");
extern const char defaultName[] __asm__("s_0981539c");
extern const char equalName[] __asm__("s_098153a0");
extern const char unknownName[] __asm__("s_098153a8");
extern const char modeText[] __asm__("s_098153ac");
extern const char dataErrorText[] __asm__("s_098154a8");
extern const char memoryErrorText[] __asm__("s_09815710");
extern const char createText[] __asm__("s_09815804");
extern const char createErrorText[] __asm__("s_0981581c");
extern const char createCondition[] __asm__("s_09815844");

void *operator new(unsigned size) throw();

static inline const char *operabilityName(const int &isOperable)
{
    return isOperable ? operableName : inoperableName;
}

CGMostTrailSotCom::CGMostTrailSotCom(CGTrailController &controller)
    : m_controller(&controller), m_client(trailFactory()->clients()->open(this, 0)), m_device(m_client->instance()), m_timer(this)
{
    CGHydraScope scope;
    m_244 = 0;
    m_isOperable = 0;
}

CGMostTrailSotCom::~CGMostTrailSotCom()
{
    CGHydraScope scope;
    m_244 = 0;
    m_isOperable = 0;
}

void CGMostTrailSotCom::destroy(CGMostTrailSotCom *trail)
{
    CGTraceScope scope(&destroyInfo);
    CGTRACE(CGTRACE_CALL, &destroyInfo, (destroyText));
    delete trail;
}

void CGMostTrailSotCom::processEvent(const void *event)
{
    CGTraceScope scope(&timerInfo);
    CGTRACE(CGTRACE_CALL, &timerInfo, (timerText));
}

void CGMostTrailSotCom::processTrackInfo()
{
    CGTraceScope scope(&trackInfo);
    CMostTrailInfo *info = m_client->info();
    unsigned size = info->size().value();
    m_controller->notifyTrackInfo(info->first().value(), size);
}

void CGMostTrailSotCom::processTrackpointLatest()
{
    CGTraceScope scope(&latestInfo);
    CMostTrackpoint trackpoint;
    if (!m_device.latestTrackpoint(trackpoint))
        return;
    m_controller->notifyNewLatestTrackpoint(trackpoint);
}

int CGMostTrailSotCom::requestTrackpoints(int first, int count)
{
    CGTraceScope scope(&requestInfo);
    CMostTrackpointList list;
    m_device.requestTrackpoints(first, count, 100, list);
    m_timer.start(2500, 1);
    return 1;
}

int CGMostTrailSotCom::create(CGTrailController &controller, CGMostTrailSotCom *&trail)
{
    CGTraceScope scope(&createInfo);
    CGTRACE(CGTRACE_CALL, &createInfo, (createText));
    trail = new CGMostTrailSotCom(controller);
    if (!trail) {
        CGCHECK(1, &createInfo, 93, createCondition, (createErrorText));
        return 0;
    }
    trail->m_client->connect();
    return 1;
}

void CGMostTrailSotCom::processOperable(int isOperable)
{
    CGTraceScope scope(&operableInfo);
    if (isOperable == m_isOperable)
        return;
    m_isOperable = isOperable;
    CGTRACE(CGTRACE_CALL, &operableInfo, (operableText, operabilityName(m_isOperable)));
    m_controller->notifyLogDevOperabilityChanged(m_isOperable);
}

void CGMostTrailSotCom::processTrackpointMode()
{
    CGTraceScope scope(&modeInfo);
    CMostTrailInfo *info = m_client->mode();
    int mode = info->first().value8();
    unsigned size = info->size().value();
    const char *name;
    switch (mode) {
    case 0:
        name = defaultName;
        break;
    case 1:
        name = autoName;
        break;
    case 2:
        name = equalName;
        break;
    default:
        name = unknownName;
        break;
    }
    CGTRACE(CGTRACE_CALL, &modeInfo, (modeText, name, size));
    m_controller->notifyNaviBufferSizeChanged(size);
}

void CGMostTrailSotCom::processTrackpointMemoryUtilization()
{
    CGTraceScope scope(&memoryInfo);
    m_timer.stop();
    CMostTrailMemory *memory = m_client->memory();
    unsigned used = memory->m_used.value();
    unsigned total = memory->m_total.value();
    unsigned char level = memory->m_level.value8();
    unsigned short tracks = memory->m_tracks.value16();
    unsigned short points = memory->m_points.value16();
    unsigned short free = memory->m_free.value16();
    m_controller->notifyMemoryUtilizationInfos(used, total, level, tracks, points, free);
}

void CGMostTrailSotCom::processTrackpointUpdate()
{
    CGTraceScope scope(&updateInfo);
    CMostTrailInfo *info = m_client->update();
    unsigned char change = info->first().value8();
    unsigned count = info->size().value();
    unsigned first = info->last().value();
    unsigned last = info->end().value();
    int isInserted = change >> 6 & 1;
    int isDeleted = (signed char)change < 0;
    int isEmpty = !first | !last;
    if (isEmpty)
        return;
    m_controller->notifyTrackpointsUpdated(first, last, count, isDeleted, isInserted);
}

void CGMostTrailSotCom::processTrackpointDataGet()
{
    CGTraceScope scope(&dataInfo);
    m_timer.stop();
    CMostTrackpointData data;
    CMostTrailPosition position;
    int isValid = m_device.trackpoints(position, data);
    int isFirst = position.m_value == 1;
    if (!isValid) {
        unsigned char code = m_client->error()->code();
        CGTRACE(CGTRACE_WARNING, &dataInfo, (dataErrorText, code));
        return;
    }
    m_controller->notifyTrackpointListArrived(data, isFirst);
}

int CGMostTrailSotCom::requestMemoryUtilisation(int size)
{
    CGTraceScope scope(&memoryRequestInfo);
    CMostTrailMemory *memory = m_client->memory();
    int isChanged = memory->m_request.set(size);
    if (!memory->m_flags.isSet(0) && isChanged)
        memory->m_flags.set(0);
    if (!memory->isReady()) {
        CGTRACE(CGTRACE_WARNING, &memoryRequestInfo, (memoryErrorText));
        return 0;
    }
    memory->startNotificationCheck();
    return 1;
}
