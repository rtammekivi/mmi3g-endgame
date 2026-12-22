#ifndef CGTERRAINSERVERCONTROLLER_H
#define CGTERRAINSERVERCONTROLLER_H

#pragma interface

#include "CGController.h"
#include "CGTaskQueue.h"

class CGTerrainController : public CGController {
public:
    CGTerrainController(CGHydraServer *server);
    virtual ~CGTerrainController();
    virtual void destroy() __asm__("FUN_08c9fe80");

    static bool create(CGHydraServer *server, CGTerrainController *&controller) __asm__("FUN_08ca0bd8");

    CGTaskQueue *m_taskQueue;
};

#endif
