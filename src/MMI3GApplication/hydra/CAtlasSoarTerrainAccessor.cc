/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN18CAtlasAccessorBaseC2Ev=0x09246f78 _ZN18CAtlasAccessorBaseD2Ev=0x09246f88 _ZTV25CAtlasSoarTerrainAccessor=0x099f19c4 _ZN25CAtlasSoarTerrainAccessorC1ERK26SAtlasSoarTerrainContaineryjy=0x09247008 _ZN25CAtlasSoarTerrainAccessorD1Ev=0x09247120 _ZN25CAtlasSoarTerrainAccessorD0Ev=0x0924714c */
#include "CAtlasSoarTerrainAccessor.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CGnTraceContext traceCreate __asm__("d_099f1e38");
extern const CGnTraceContext traceDestructor __asm__("d_099f1e44");
extern const char s_accessorNotNull[] __asm__("s_099f1d54");
extern const char s_canNotInstantiate[] __asm__("s_099f1d78");

CAtlasSoarTerrainAccessor::CAtlasSoarTerrainAccessor(const SAtlasSoarTerrainContainer &container,
                                                     unsigned long long baseIndex, unsigned indexAmount,
                                                     unsigned long long handle)
    : m_container(&container), m_baseIndex(baseIndex), m_indexAmount(indexAmount), m_handle(handle)
{
    CGnTraceNull trace;
    CGnTraceNull arguments;
}

bool CAtlasSoarTerrainAccessor::create(const SAtlasSoarTerrainContainer &container, unsigned long long baseIndex,
                                       unsigned indexAmount, unsigned long long handle,
                                       CAtlasSoarTerrainAccessor *&accessor)
{
    CGnTraceScope trace(&traceCreate);
    if (container.m_format == 1) {
        accessor = new CAtlasSoarTerrainAccessor(container, baseIndex, indexAmount, handle);
        if (!accessor) {
            GN_ASSERT(&traceCreate, GnError, 51, s_accessorNotNull, (s_canNotInstantiate));
            return false;
        }
    } else {
        return false;
    }
    return true;
}

CAtlasSoarTerrainAccessor::~CAtlasSoarTerrainAccessor()
{
    CGnTraceScope trace(&traceDestructor);
}
