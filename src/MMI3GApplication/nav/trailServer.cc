/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGTrailController.h"

extern const CGTraceInfo initializeInfo __asm__("d_098140f4");
extern const char controllerCondition[] __asm__("s_098140b4");
extern const char controllerErrorText[] __asm__("s_098140d0");

void InitializeTrailServer(CGHydraServer *server) __asm__("FUN_08ca1508");

void InitializeTrailServer(CGHydraServer *server)
{
    CGTraceScope scope(&initializeInfo);
    CGTrailController *controller = 0;
    CGTrailController::create(server, controller);
    if (!controller) {
        CGCHECK(2, &initializeInfo, 33, controllerCondition, (controllerErrorText));
        return;
    }
    server->registerController(reinterpret_cast<CHydraController *>(controller), 13);
}
