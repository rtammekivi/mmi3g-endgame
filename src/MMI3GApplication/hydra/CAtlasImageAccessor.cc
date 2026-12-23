/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CImageAccessorC2Ev=0x093c3064 _ZN14CImageAccessorD2Ev=0x093c3080 _ZTV19CAtlasImageAccessor=0x099f2880 _ZN19CAtlasImageAccessorC1ERK26SAtlasImageContainerHeader=0x0924a310 _ZN19CAtlasImageAccessorD1Ev=0x0924a338 _ZN19CAtlasImageAccessorD0Ev=0x0924a354 */
#include "CAtlasImageAccessor.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CGnTraceContext traceCreate __asm__("d_099f2b2c");
extern const char s_accessorNotNull[] __asm__("s_099f2ae8");
extern const char s_canNotInstantiate[] __asm__("s_099f2b04");

CAtlasImageAccessor::CAtlasImageAccessor(const SAtlasImageContainerHeader &container) : m_container(&container)
{
    CGnTraceNull trace;
}

bool CAtlasImageAccessor::create(const SAtlasImageContainerHeader &container, CAtlasImageAccessor *&accessor)
{
    CGnTraceScope trace(&traceCreate);
    accessor = new CAtlasImageAccessor(container);
    if (!accessor) {
        GN_ASSERT(&traceCreate, GnError, 56, s_accessorNotNull, (s_canNotInstantiate));
        return false;
    }
    return true;
}

CAtlasImageAccessor::~CAtlasImageAccessor()
{
    CGnTraceNull trace;
}
