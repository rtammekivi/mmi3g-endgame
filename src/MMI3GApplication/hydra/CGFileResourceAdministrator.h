#ifndef CGFILERESOURCEADMINISTRATOR_H
#define CGFILERESOURCEADMINISTRATOR_H

#pragma interface

#include "CHBString.h"
#include "CGPointerList.h"
#include "CGnTrace.h"

class CGFileResource;
class CGHydraServer;
class CGMostFileResourceLocator;
class CGTaskQueue;
struct CGFileResourceDescription;

class CGResourceAdministrator {
public:
    CGResourceAdministrator(CGHydraServer *server);
    virtual ~CGResourceAdministrator();
    virtual void destroy() __asm__("FUN_080b3fa4");
    virtual void updateResourceNamePatterns() = 0;

    CGHydraServer *m_server;
};

class CGFileResourceAdministrator : public CGResourceAdministrator {
public:
    CGFileResourceAdministrator(CGHydraServer *server);
    virtual ~CGFileResourceAdministrator();
    virtual void destroy() __asm__("FUN_080b1e8c");
    virtual void updateResourceNamePatterns() __asm__("FUN_080b1e44");

    static bool create(CGHydraServer *server, CGFileResourceAdministrator *&administrator) __asm__("FUN_080b2068");
    void open(const CGFileResourceDescription &description) __asm__("FUN_080b1f40");
    bool open(CGFileResource *resource) __asm__("FUN_080b1cec");
    void close(CGFileResource *resource) __asm__("FUN_080b1d10");
    void check() __asm__("FUN_080b1dfc");
    void destroy(CGFileResource *resource) __asm__("FUN_080b21dc");

    CGTaskQueue *m_taskQueue;
    CGPointerList<CGMostFileResourceLocator> m_locators;
    CGPointerList<CGFileResource> m_resources;
};

#endif
