/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CSceneryAccessorC2Ev=0x093c2e44 _ZN16CSceneryAccessorD2Ev=0x093c2e60 _ZTV21CAtlasSceneryAccessor=0x099f2240 _ZN21CAtlasSceneryAccessorC1ERK28SAtlasSceneryContainerHeader=0x09247eec _ZN21CAtlasSceneryAccessorD1Ev=0x09247f18 _ZN21CAtlasSceneryAccessorD0Ev=0x09247f38 */
#include "CAtlasSceneryAccessor.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CGnTraceContext traceCreate __asm__("d_099f2850");
extern const char s_accessorNotNull[] __asm__("s_099f2690");
extern const char s_canNotInstantiate[] __asm__("s_099f26b0");

CAtlasSceneryAccessor::CAtlasSceneryAccessor(const SAtlasSceneryContainerHeader &container) : m_container(&container), m_level(-1)
{
    CGnTraceNull trace;
}

bool CAtlasSceneryAccessor::create(const SAtlasSceneryContainerHeader &container, int level, CAtlasSceneryAccessor *&accessor)
{
    CGnTraceScope trace(&traceCreate);
    accessor = new CAtlasSceneryAccessor(container);
    if (!accessor) {
        GN_ASSERT(&traceCreate, GnError, 418, s_accessorNotNull, (s_canNotInstantiate));
        return false;
    }
    accessor->m_level = level;
    return true;
}

CAtlasSceneryAccessor::~CAtlasSceneryAccessor()
{
    CGnTraceNull trace;
    m_level = -1;
}
