/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZTV8CGLoader=0x099f12ac _ZN8CGLoaderC1Ev=0x0924612c _ZN8CGLoaderD0Ev=0x092461b0 _ZN8CGLoader6createEP15CHeapManagementR14CHeapReference=0x09246200 */
#include "CGLoaderRequests.h"

extern const CGnTraceContext traceCreate __asm__("d_099f1500");
extern const CGnTraceContext traceAddResource __asm__("d_099f150c");
extern const CGnTraceContext traceAcknowledgeLoadedJob __asm__("d_099f1524");
extern const CGnTraceContext traceIsJobAcknowledged __asm__("d_099f1530");
extern const CGnTraceContext traceAddReference __asm__("d_099f153c");
extern const CGnTraceContext traceFreeLoader __asm__("d_099f1548");
extern const char s_loaderNotNull[] __asm__("s_099f1390");
extern const char s_canNotInstantiate[] __asm__("s_099f13a0");
extern const char s_indexInRange[] __asm__("s_099f13d8");
extern const char s_indexOverflow[] __asm__("s_099f1400");
extern const char s_false[] __asm__("s_099f147c");
extern const char s_notAvailable[] __asm__("s_099f1484");

CGLoader::CGLoader() : CHeapObject(Type, 0)
{
    CGnTraceNull trace;
    for (unsigned char i = 0; i < MaximumResourceAmount; i++)
        m_resources[i] = 0;
}

CGLoader::~CGLoader()
{
    CGnTraceNull trace;
    for (unsigned char i = 0; i < MaximumResourceAmount; i++)
        m_resources[i] = 0;
}

bool CGLoader::create(CHeapManagement *heap, CHeapReference &reference)
{
    CGnTraceScope trace(&traceCreate);
    CGLoader *loader = new (heap, 0) CGLoader;
    if (!loader) {
        GN_ASSERT(&traceCreate, GnError, 79, s_loaderNotNull, (s_canNotInstantiate));
        return false;
    }
    reference.set(loader);
    return true;
}

void CGLoader::addResource(CGResource *resource, unsigned index)
{
    CGnTraceScope trace(&traceAddResource);
    if (index >= MaximumResourceAmount) {
        GN_ASSERT(&traceAddResource, GnError, 98, s_indexInRange, (s_indexOverflow, index));
        return;
    }
    m_resources[index] = resource;
}

unsigned long long CGLoader::getSize()
{
    unsigned long long size = 0;
    for (unsigned char i = 0; i < MaximumResourceAmount; i++) {
        if (!m_resources[i])
            break;
        size += m_resources[i]->m_size;
    }
    return size;
}

void CGLoader::acknowledgeLoadedJob()
{
    CGnTraceScope trace(&traceAcknowledgeLoadedJob);
    GN_ASSERT(&traceAcknowledgeLoadedJob, GnError, 285, s_false, (s_notAvailable));
}

int CGLoader::isJobAcknowledged()
{
    CGnTraceScope trace(&traceIsJobAcknowledged);
    GN_ASSERT(&traceIsJobAcknowledged, GnError, 297, s_false, (s_notAvailable));
    return false;
}

void CGLoader::addLoaderReference()
{
    CGnTraceScope trace(&traceAddReference);
    addReference();
}

void CGLoader::freeLoader()
{
    CGnTraceScope trace(&traceFreeLoader);
    release();
}
