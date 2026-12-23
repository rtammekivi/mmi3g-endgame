/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN23CGNavDevExternalDevicesC1EP19CGNavDevProxyClienti=0x08da1258 _ZN20CGNavDevSystemDeviceC1Eh=0x08e2af74 _ZN27CGNavDevLocationInputDeviceC1Eh=0x08e2f578 _ZN25CGNavDevPositioningDeviceC1Eh=0x08e2d938 _ZN27CGNavDevRouteGuidanceDeviceC1Eh=0x08e2cb94 _ZN25CGNavDevRouteMemoryDeviceC1Eh=0x08e2b3a8 _ZN27CGNavDevStatusControlDeviceC1Eh=0x08e2a550 _ZN21CGNavDevTrafficDeviceC1Eh=0x08e28040 _ZN17CGNavDevMapDeviceC1Eh=0x08e28dbc */
#include "CGNavDevLogDev.h"

extern const CHBTraceInfo traceExternalDevices __asm__("d_09d0f89c");
extern const char textExternal[] __asm__("s_0984caf4");
extern const char textInternal[] __asm__("s_0984cb00");
extern const char textDevicesCreated[] __asm__("s_0984cb0c");

enum { TRACE_DEBUG = 64 };

CGNavDevExternalDevices::CGNavDevExternalDevices(CGNavDevProxyClient *client, int isExternal)
    : m_most(client, isExternal), m_system((int)navInstanceId(isExternal)),
      m_locationInput(isExternal), m_positioning(isExternal), m_routeGuidance(isExternal),
      m_routeMemory(isExternal), m_statusControl(isExternal), m_traffic(isExternal),
      m_map(isExternal)
{
    CHBTrace trace(&traceExternalDevices);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textDevicesCreated, isExternal ? textExternal : textInternal, CGNavDevConfiguration::instance()->internalInstance(),
                    CGNavDevConfiguration::instance()->name().c_str());
}
