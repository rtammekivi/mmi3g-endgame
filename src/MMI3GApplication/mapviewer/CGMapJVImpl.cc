/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGMapViewerJVStubC2Ev=0x08d23efc _ZN17CGMapViewerJVStubD2Ev=0x08d23ecc _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZTV21CGMapJVStatusListener=0x093e0c74 _ZN17CGMapWindowClientC2Ev=0x08d214e0 _ZN17CGMapWindowClientD2Ev=0x08d214f8 _ZN21CGMapJVWindowSettingsC1Ev=0x080bbc88 _ZN21CGMapJVWindowSettingsD1Ev=0x080bbc38 _ZN11CGMapJVViewC1EP19CGMapJVConfiguratorP21CGMapJVStatusListener=0x080c13ec _ZN11CGMapJVViewD1Ev=0x080c1290 _ZTV11CGMapJVImpl=0x093e0468 _ZN11CGMapJVImplC1EP19CGMapJVConfigurator=0x080ba75c _ZN11CGMapJVImplD1Ev=0x080ba83c _ZN11CGMapJVImplD0Ev=0x080ba8e8 _ZThn188_N11CGMapJVImplD1Ev=0x080ba82c _ZThn188_N11CGMapJVImplD0Ev=0x080ba8d8 _ZThn212_N11CGMapJVImplD1Ev=0x080ba81c _ZThn212_N11CGMapJVImplD0Ev=0x080ba8c8 _ZdlPv=0x0807e414 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVImpl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceRequestSetAppearance __asm__("d_09a6c4e8");
extern const CHBTraceInfo traceRequestSetPosition __asm__("d_09a6c494");
extern const CHBTraceInfo traceRequestSetRotation __asm__("d_09a6c47c");
extern const CHBTraceInfo traceRequestSetScale __asm__("d_09a6c470");
extern const CHBTraceInfo traceRequestSetTranslation __asm__("d_09a6c458");
extern const CHBTraceInfo traceRequestSetMetricSystem __asm__("d_09a6c44c");
extern const CHBTraceInfo traceRequestSetDistanceToNextManeuver __asm__("d_09a6c440");
extern const CHBTraceInfo traceUnblockRequest __asm__("d_09a6c434");
extern const char s_appearance[] __asm__("s_093e0578");
extern const char s_position[] __asm__("s_093e05d0");

CGMapJVImpl::CGMapJVImpl(CGMapJVConfigurator *configurator) : m_view(configurator, this)
{
    m_view.setWindowClient(this);
    setState(0);
}

CGMapJVImpl::~CGMapJVImpl()
{
}

void CGMapJVImpl::requestSetAppearance(const unsigned &flags, const unsigned &mask)
{
    CHBTrace trace(&traceRequestSetAppearance);
    trace.info(s_appearance, flags, mask);
    m_view.setAppearance(flags, mask);
}

void CGMapJVImpl::requestSetPosition(const int &x, const int &y)
{
    CHBTrace trace(&traceRequestSetPosition);
    trace.info(s_position, x, y);
    m_view.setPosition(x, y);
}

void CGMapJVImpl::requestSetRotation(const int &axis, const float &angle)
{
    CHBTrace trace(&traceRequestSetRotation);
    m_view.setRotation(axis, angle);
}

void CGMapJVImpl::requestSetScale(const float &scale)
{
    CHBTrace trace(&traceRequestSetScale);
    m_view.setScale(scale);
}

void CGMapJVImpl::requestSetTranslation(const float &x, const float &y)
{
    CHBTrace trace(&traceRequestSetTranslation);
    m_view.setTranslation(x, y);
}

void CGMapJVImpl::requestSetMetricSystem(const int &metricSystem)
{
    CHBTrace trace(&traceRequestSetMetricSystem);
    m_view.setMetricSystem(metricSystem);
}

void CGMapJVImpl::requestSetDistanceToNextManeuver(const int &distance)
{
    CHBTrace trace(&traceRequestSetDistanceToNextManeuver);
    m_view.setDistanceToNextManeuver(distance);
}

unsigned CGMapJVImpl::unblockRequestPublic()
{
    CHBTrace trace(&traceUnblockRequest);
    return createToken();
}
