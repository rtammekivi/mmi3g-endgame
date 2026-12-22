/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGLitController.h"

extern const CGnTraceContext traceInitialize __asm__("d_09811e78");
extern const char textPattern[] __asm__("s_09811e30");
extern const char textControllerNotNull[] __asm__("s_09811e38");
extern const char textCanNotAllocate[] __asm__("s_09811e54");

void initializeLitServer(CGHydraServer *server) __asm__("FUN_08c9c664");

void initializeLitServer(CGHydraServer *server)
{
    CGnTraceScope trace(&traceInitialize);
    CGLitController *controller = CGLitController::create(server);
    if (controller) {
        server->registerController(controller, 4);
        server->addResourceNamePattern(CHBString(textPattern));
    } else {
        GN_ASSERT(&traceInitialize, GnError, 37, textControllerNotNull, (textCanNotAllocate));
    }
}
