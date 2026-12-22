/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGGdbRouteController.h"

class CGNavBaseConfiguration {
public:
    virtual void slot0();
    virtual void slot1();
    virtual unsigned char getFirstNavInstance();
    virtual unsigned char getSecondNavInstance();
};

CGNavBaseConfiguration *getNavBaseConfiguration() __asm__("FUN_0818228c");

extern const CGnTraceContext traceInitialize __asm__("d_0980cbdc");
extern const char textPattern[] __asm__("s_0980caac");
extern const char textOk[] __asm__("s_0980cab4");
extern const char textCanNotAdd[] __asm__("s_0980cab8");
extern const char textEqualInstances[] __asm__("s_0980caf0");
extern const char textInstancesDiffer[] __asm__("s_0980cb34");
extern const char textOk2[] __asm__("s_0980cb58");
extern const char textCanNotAllocateRoute[] __asm__("s_0980cb5c");
extern const char textRouteNotNull[] __asm__("s_0980cb84");
extern const char textCanNotAllocate[] __asm__("s_0980cba0");
extern const char textNotNull[] __asm__("s_0980cbc4");

enum { InvalidInstance = 255 };

void initializeGdbServer(CGHydraServer *server) __asm__("FUN_08c8ff68");

void initializeGdbServer(CGHydraServer *server)
{
    CGnTraceScope trace(&traceInitialize);
    CGGdbController *controller;
    CGGdbController::create(server, controller);
    if (controller) {
        server->registerController(controller, 1);
        GN_DEBUG();
        server->addResourceNamePattern(CHBString(textPattern));
        CGGdbRouteController *routeController;
        CGGdbRouteController::create(server, controller, routeController);
        if (routeController) {
            controller->setRouteController(routeController);
            unsigned char first = getNavBaseConfiguration()->getFirstNavInstance();
            bool ok = routeController->addRouteProvider(first, true);
            if (!ok)
                GN_ASSERT(&traceInitialize, GnError, 68, textOk, (textCanNotAdd, first));
            unsigned char second = getNavBaseConfiguration()->getSecondNavInstance();
            if (second == first)
                GN_ASSERT(&traceInitialize, GnError, 75, textInstancesDiffer, (textEqualInstances));
            if (ok && ((second != InvalidInstance) && (second != first)) != false) {
                bool ok2 = routeController->addRouteProvider(second, false);
                if (!ok2)
                    GN_ASSERT(&traceInitialize, GnError, 82, textOk2, (textCanNotAdd, second));
            }
            if (ok) {
                server->registerController(routeController, 2);
                server->registerController(routeController, 3);
            }
        } else {
            GN_ASSERT(&traceInitialize, GnError, 93, textRouteNotNull, (textCanNotAllocateRoute));
        }
    } else {
        GN_ASSERT(&traceInitialize, GnError, 98, textNotNull, (textCanNotAllocate));
    }
}
