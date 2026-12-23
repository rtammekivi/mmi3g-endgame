/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 memcpy=0x08049910 _ZN16CSurfaceAccessorC2Ev=0x093c2d2c _ZN16CSurfaceAccessorD2Ev=0x093c2d48 _ZTV21CAtlasSurfaceAccessor=0x099f1e50 _ZN21CAtlasSurfaceAccessorC1ERK28SAtlasSurfaceContainerHeader=0x0924718c _ZN21CAtlasSurfaceAccessorD1Ev=0x09247250 _ZN21CAtlasSurfaceAccessorD0Ev=0x0924726c */
#include "CAtlasSurfaceAccessor.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();
extern "C" void *memcpy(void *to, const void *from, size_t size);

extern const CGnTraceContext traceCreate __asm__("d_099f21f8");
extern const char s_accessorNotNull[] __asm__("s_099f2030");
extern const char s_canNotInstantiate[] __asm__("s_099f2050");

CAtlasSurfaceAccessor::CAtlasSurfaceAccessor(const SAtlasSurfaceContainerHeader &container) : m_container(&container)
{
    CGnTraceNull trace;
}

bool CAtlasSurfaceAccessor::create(const SAtlasSurfaceContainerHeader &container, CAtlasSurfaceAccessor *&accessor)
{
    CGnTraceScope trace(&traceCreate);
    accessor = new CAtlasSurfaceAccessor(container);
    if (!accessor) {
        GN_ASSERT(&traceCreate, GnError, 36, s_accessorNotNull, (s_canNotInstantiate));
        return false;
    }
    return true;
}

CAtlasSurfaceAccessor::~CAtlasSurfaceAccessor()
{
    CGnTraceNull trace;
}

void CAtlasSurfaceAccessor::getLevel(void *level) const
{
    CGnTraceNull trace;
    memcpy(level, &m_container->m_level, sizeof m_container->m_level);
}

void CAtlasSurfaceAccessor::getKey(void *key) const
{
    CGnTraceNull trace;
    memcpy(key, &m_container->m_key, sizeof m_container->m_key);
}
