/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -fcheck-new -DCHBLIST_CTOR_OUT_OF_LINE */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN19CGPersistenceHelperC1EP22CNavPersistenceStorage=0x08da973c _ZN19CGPersistenceHelperD1Ev=0x08da9684 _ZN19CGPersistenceHelperD0Ev=0x08da95f8 _ZThn20_N19CGPersistenceHelperD1Ev=0x08da9678 _ZThn20_N19CGPersistenceHelperD0Ev=0x08da95ec _ZN20CPNavPersistedWindowC1Ev=0x08da9568 _ZN20CPNavPersistenceCtrlC1ERK9CHBStringP22CNavPersistenceStoragei=0x08334848 _ZN21CPNavPersistedHotspotC1Ev=0x08da9330 _ZN24CGMapPersistenceNotifierC2Ev=0x08da91d0 _ZN24CGMapPersistenceNotifierD2Ev=0x08da91fc _ZN26CPNavPersistedVisibilitiesC1Ev=0x08da96fc _ZN26CPNavPersistedVisibilitiesD1Ev=0x08da95cc _ZN7CHBListIP20CPNavPersistedWindowE6appendERKS1_=0x0805f580 _ZN7CHBListIP20CPNavPersistedWindowEC1Ev=0x08da971c _ZN7CHBListIP20CPNavPersistedWindowED1Ev=0x0805f374 _ZN7CHBListIP20CPNavPersistedWindowEixEi=0x0805f3e4 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZplRK9CHBStringS1_=0x0806a180 _ZTV19CGPersistenceHelper=0x0984dde4 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZThn36_N19CGPersistenceHelper10getHotspotER12CGMapHotspot=0x08da94a8 _ZThn36_N19CGPersistenceHelper15registerWindowsEi=0x08da9960 _ZThn36_N19CGPersistenceHelper9getWindowEiR15CGMapWindowInfoR16CGMapCameraState=0x08da9860 _ZThn36_N19CGPersistenceHelper9setWindowEiRK15CGMapWindowInfoRK16CGMapCameraState=0x08da98e0 _ZThn40_N19CGPersistenceHelper18onPersistenceEventEP20CPNavPersistenceCtrl20CNavPersistenceEvent=0x08da93d8 */
#include "CGPersistenceHelper.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f958");
extern const char processEventFormat[] __asm__("s_0984debc");
extern const char namePrefix[] __asm__("s_0984def0");

const char *const &hmiVariant() __asm__("FUN_0804d424");

static inline CHBString prefixed(const CHBString &name, const CHBString &prefix)
{
    return prefix + name;
}

CGPersistenceHelper::CGPersistenceHelper(CNavPersistenceStorage *storage) : m_version(0)
{
    m_controller = new CPNavPersistenceCtrl(prefixed(hmiVariant(), namePrefix), storage, 0);
    if (m_controller)
        m_controller->registerClient(this);
}

CGPersistenceHelper::~CGPersistenceHelper()
{
    delete m_controller;
}

void CGPersistenceHelper::onPersistenceEvent(CPNavPersistenceCtrl *controller, CNavPersistenceEvent event)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(processEventFormat, event);
    switch (event) {
    case EVENT_NODATAAVAILABLE:
        notify(NOTIFY_FAILED);
        break;
    case EVENT_DATA_READ:
        notify(NOTIFY_READ);
        break;
    case EVENT_DATA_WRITTEN:
        notify(NOTIFY_WRITTEN);
        break;
    case EVENT_WRITE_ERROR:
        notify(NOTIFY_FAILED);
        break;
    case EVENT_READ_ERROR:
        notify(NOTIFY_FAILED);
        break;
    }
}

void CGPersistenceHelper::getHotspot(CGMapHotspot &hotspot)
{
    hotspot = m_hotspot.m_hotspot;
}

void CGPersistenceHelper::getWindow(int index, CGMapWindowInfo &info, CGMapCameraState &camera)
{
    if (index >= 0 && m_windows.count() > index) {
        info = m_windows[index]->m_info;
        camera = m_windows[index]->m_camera;
    }
}

void CGPersistenceHelper::setWindow(int index, const CGMapWindowInfo &info, const CGMapCameraState &camera)
{
    if (index >= 0 && m_windows.count() > index) {
        m_windows[index]->m_info = info;
        m_windows[index]->m_camera = camera;
    }
}

void CGPersistenceHelper::registerWindows(int count)
{
    if (!m_controller)
        return;
    for (unsigned char i = 0; i < count; i++) {
        m_windows.append(new CPNavPersistedWindow);
        CPNavPersistedWindow *&window = m_windows[i];
        m_controller->registerData(window);
    }
    m_controller->registerData(&m_visibilities);
    m_controller->registerData(&m_hotspot);
    m_version = 0xa4b0c0d0 + (count << 16) + count;
    m_controller->setVersion(m_version);
    m_controller->registrationCompleted();
}
