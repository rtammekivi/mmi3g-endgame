/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTerrainServerController.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceInitialize __asm__("d_098132b8");
extern const char textPattern[] __asm__("s_0981326c");
extern const char textControllerNotNull[] __asm__("s_09813274");
extern const char textCanNotAllocate[] __asm__("s_09813290");

void initializeTerrainServer(CGHydraServer *server) __asm__("FUN_08c9fdd4");

void initializeTerrainServer(CGHydraServer *server)
{
    CGnTraceScope trace(&traceInitialize);
    CGTerrainController *controller;
    if (CGTerrainController::create(server, controller)) {
        server->registerController(controller, 12);
        GN_DEBUG();
        server->addResourceNamePattern(CHBString(textPattern));
    } else if (!controller) {
        GN_ASSERT(&traceInitialize, GnError, 52, textControllerNotNull, (textCanNotAllocate));
    }
}
