/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CGHydraScope.h"

class CGTestOpenFromFileTaskLink;

class CGTestOpenFromFileTaskController {
public:
    int execute(CGTestOpenFromFileTaskLink *task) __asm__("FUN_080af4b2");
    void complete(CGTestOpenFromFileTaskLink *task) __asm__("FUN_080af4ba");
};

class CGTestOpenFromFileTaskLink {
public:
    void execute() __asm__("FUN_080b34ac");
    void complete() __asm__("FUN_080b34c4");

private:
    void *m_vtable;
    CGTestOpenFromFileTaskController *m_controller;
};

void CGTestOpenFromFileTaskLink::execute()
{
    CGHydraScope scope;
    m_controller->execute(this);
}

void CGTestOpenFromFileTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGAtlasGetSurfaceContainerTaskLink;

class CGAtlasGetSurfaceContainerTaskController {
public:
    void complete(CGAtlasGetSurfaceContainerTaskLink *task) __asm__("FUN_08c8d7a4");
};

class CGAtlasGetSurfaceContainerTaskLink {
public:
    void complete() __asm__("FUN_08c8e23c");

private:
    void *m_vtable;
    CGAtlasGetSurfaceContainerTaskController *m_controller;
};

void CGAtlasGetSurfaceContainerTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGAtlasGetContainerTaskLink;

class CGAtlasGetContainerTaskController {
public:
    void complete(CGAtlasGetContainerTaskLink *task) __asm__("FUN_08c8d854");
};

class CGAtlasGetContainerTaskLink {
public:
    void complete() __asm__("FUN_08c8e7a0");

private:
    void *m_vtable;
    CGAtlasGetContainerTaskController *m_controller;
};

void CGAtlasGetContainerTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGAtlasGetSurfaceContainersInAreaTaskLink;

class CGAtlasGetSurfaceContainersInAreaTaskController {
public:
    void complete(CGAtlasGetSurfaceContainersInAreaTaskLink *task) __asm__("FUN_08c8cb28");
};

class CGAtlasGetSurfaceContainersInAreaTaskLink {
public:
    void complete() __asm__("FUN_08c8efc4");

private:
    void *m_vtable;
    int m_state;
    CGAtlasGetSurfaceContainersInAreaTaskController *m_controller;
};

void CGAtlasGetSurfaceContainersInAreaTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGAtlasGetContainersInAreaTaskLink;

class CGAtlasGetContainersInAreaTaskController {
public:
    void complete(CGAtlasGetContainersInAreaTaskLink *task) __asm__("FUN_08c8cac0");
};

class CGAtlasGetContainersInAreaTaskLink {
public:
    void complete() __asm__("FUN_08c8f8a0");

private:
    void *m_vtable;
    int m_state;
    CGAtlasGetContainersInAreaTaskController *m_controller;
};

void CGAtlasGetContainersInAreaTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGGdbGetSingleContainerTaskLink;

class CGGdbGetSingleContainerTaskController {
public:
    void complete(CGGdbGetSingleContainerTaskLink *task) __asm__("FUN_08c94230");
};

class CGGdbGetSingleContainerTaskLink {
public:
    void complete() __asm__("FUN_08c97eb8");

private:
    void *m_vtable;
    CGGdbGetSingleContainerTaskController *m_controller;
};

void CGGdbGetSingleContainerTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGGdbGetContainersInAreaTaskLink;

class CGGdbGetContainersInAreaTaskController {
public:
    int execute(CGGdbGetContainersInAreaTaskLink *task) __asm__("FUN_08c9586c");
    void complete(CGGdbGetContainersInAreaTaskLink *task) __asm__("FUN_08c93fec");
};

class CGGdbGetContainersInAreaTaskLink {
public:
    void execute() __asm__("FUN_08c981b0");
    void complete() __asm__("FUN_08c981c8");

private:
    void *m_vtable;
    CGGdbGetContainersInAreaTaskController *m_controller;
};

void CGGdbGetContainersInAreaTaskLink::execute()
{
    CGHydraScope scope;
    m_controller->execute(this);
}

void CGGdbGetContainersInAreaTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}

class CGTerrainGetContainerTaskLink;

class CGTerrainGetContainerTaskController {
public:
    void complete(CGTerrainGetContainerTaskLink *task) __asm__("FUN_08ca0aa8");
};

class CGTerrainGetContainerTaskLink {
public:
    void complete() __asm__("FUN_08ca12c0");

private:
    void *m_vtable;
    CGTerrainGetContainerTaskController *m_controller;
};

void CGTerrainGetContainerTaskLink::complete()
{
    CGHydraScope scope;
    m_controller->complete(this);
}
