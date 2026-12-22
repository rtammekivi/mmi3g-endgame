/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN23CGResourceAdministratorC2EP13CGHydraServer=0x080b3f58 _ZN23CGResourceAdministratorD2Ev=0x080b3f68 _ZN23CGResourceAdministratorD1Ev=0x080b3f78 _ZN23CGResourceAdministratorD0Ev=0x080b3f88 _ZN27CGFileResourceAdministratorC1EP13CGHydraServer=0x080b1db4 _ZN27CGFileResourceAdministratorD1Ev=0x080b1d78 _ZN27CGFileResourceAdministratorD0Ev=0x080b1d34 _ZTV23CGResourceAdministrator=0x093ddcdc _ZTV27CGFileResourceAdministrator=0x093dc7c4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGFileResourceAdministrator.h"
#include "CGFileResource.h"
#include "CGHydraServer.h"
#include "CGMostFileResourceLocator.h"
#include "CGTaskQueue.h"

extern const CGnTraceContext traceOpenResource __asm__("d_093dcd3c");
extern const CGnTraceContext traceCloseResource __asm__("d_093dcd48");
extern const CGnTraceContext traceCheck __asm__("d_093dcd54");
extern const CGnTraceContext traceUpdateResourceNamePatterns __asm__("d_093dcd60");
extern const CGnTraceContext traceDestroy __asm__("d_093dcd6c");
extern const CGnTraceContext traceOpen __asm__("d_093dcd78");
extern const CGnTraceContext traceCreate __asm__("d_093dcd84");
extern const CGnTraceContext traceDestroyResource __asm__("d_093dcd90");
extern const char textDestroy[] __asm__("s_093dcbd4");
extern const char textStatus[] __asm__("s_093dcc18");
extern const char textCanNotCreateFileResource[] __asm__("s_093dcc20");
extern const char textCanNotOpenFileResource[] __asm__("s_093dcc40");
extern const char textCreate[] __asm__("s_093dcc80");
extern const char textCanNotInstantiate[] __asm__("s_093dcca4");
extern const char textAdministratorNotNull[] __asm__("s_093dccd4");
extern const char textAdministrate[] __asm__("s_093dccf8");
extern const char textCanNotCreateTaskQueue[] __asm__("s_093dcd20");

CGFileResourceAdministrator::CGFileResourceAdministrator(CGHydraServer *server)
    : CGResourceAdministrator(server), m_taskQueue(0)
{
    CGnTraceNull trace;
}

CGFileResourceAdministrator::~CGFileResourceAdministrator()
{
    CGnTraceNull trace;
    m_taskQueue = 0;
}

bool CGFileResourceAdministrator::create(CGHydraServer *server, CGFileResourceAdministrator *&administrator)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnInfo, (textCreate));
    administrator = new CGFileResourceAdministrator(server);
    if (!administrator) {
        GN_ASSERT(&traceCreate, GnFatal, 82, textAdministratorNotNull, (textCanNotInstantiate));
        return false;
    }
    bool created = CGTaskQueue::create(textAdministrate, 1, administrator->m_taskQueue);
    if (!created) {
        GN_ASSERT(&traceCreate, GnError, 91, textStatus, (textCanNotCreateTaskQueue));
        delete administrator;
        administrator = 0;
        return false;
    }
    CGMostFileResourceLocator *locator;
    if (CGMostFileResourceLocator::create(administrator, locator))
        administrator->m_locators.add(locator);
    return true;
}

void CGFileResourceAdministrator::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnInfo, (textDestroy));
    while (int count = m_resources.count()) {
        m_resources[count - 1]->destroy();
        m_resources.removeLast();
    }
    while (int count = m_locators.count()) {
        m_locators[count - 1]->destroy();
        m_locators.removeLast();
    }
    m_taskQueue->destroy();
    CGResourceAdministrator::destroy();
}

void CGFileResourceAdministrator::updateResourceNamePatterns()
{
    CGnTraceScope trace(&traceUpdateResourceNamePatterns);
    for (int i = m_locators.count() - 1; i >= 0; i--)
        m_locators[i]->updateResourceNamePatterns();
}

void CGFileResourceAdministrator::open(const CGFileResourceDescription &description)
{
    CGnTraceScope trace(&traceOpen);
    for (int i = m_resources.count() - 1; i >= 0; i--) {
        if (m_resources[i]->matches(description))
            return;
    }
    CGFileResource *resource;
    if (!CGFileResource::create(this, description, resource)) {
        GN_ASSERT(&traceOpen, GnError, 200, textStatus, (textCanNotCreateFileResource));
        return;
    }
    if (!resource->open()) {
        GN_ASSERT(&traceOpen, GnError, 209, textStatus, (textCanNotOpenFileResource));
        resource->destroy();
        return;
    }
    m_resources.add(resource);
}

void CGFileResourceAdministrator::check()
{
    CGnTraceScope trace(&traceCheck);
    for (int i = m_resources.count() - 1; i >= 0; i--)
        m_resources[i]->check();
}

bool CGFileResourceAdministrator::open(CGFileResource *resource)
{
    CGnTraceScope trace(&traceOpenResource);
    return m_server->open(resource);
}

void CGFileResourceAdministrator::close(CGFileResource *resource)
{
    CGnTraceScope trace(&traceCloseResource);
    m_server->close(resource);
}

void CGFileResourceAdministrator::destroy(CGFileResource *resource)
{
    CGnTraceScope trace(&traceDestroyResource);
    m_resources.append(resource);
    resource->destroy();
}
