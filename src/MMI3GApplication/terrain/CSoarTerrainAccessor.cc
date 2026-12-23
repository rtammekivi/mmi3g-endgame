/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/terrain */
/* asmtree-syms: _ZN20CTileElementAccessorC2Ev=0x09246f78 _ZN20CTileElementAccessorD2Ev=0x09246f88 _ZTV20CSoarTerrainAccessor=0x099f5eb4 _ZN20CSoarTerrainAccessorC1ERK10CFileRange=0x09255a30 _ZN20CSoarTerrainAccessorD1Ev=0x09255a58 _ZN20CSoarTerrainAccessorD0Ev=0x09255a74 _ZN10CFileRangeC1Ejyy=0x09255b8c _ZN10CFileRangeD1Ev=0x09255ba0 _ZdlPv=0x0807e414 _Znwj=0x0807e738 __udivdi3_i4=0x0804c428 */
#include "CSoarTerrainAccessor.h"

extern const CGnTraceContext traceCreate __asm__("d_099f60f8");
extern const char s_isAccessorCreated[] __asm__("s_099f6034");
extern const char s_cannotInstantiate[] __asm__("s_099f6054");
extern const char s_accessorCreated[] __asm__("s_099f6080");

CSoarTerrainAccessor::CSoarTerrainAccessor(const CSoarTerrainContent &content) : m_content(content)
{
    CGnTraceNull trace;
}

CSoarTerrainAccessor::~CSoarTerrainAccessor()
{
    CGnTraceNull trace;
}

Bool CSoarTerrainAccessor::create(const CSoarTerrainContent &content, CSoarTerrainAccessor *&accessor)
{
    CGnTraceScope trace(&traceCreate);
    accessor = new CSoarTerrainAccessor(content);
    if (!accessor) {
        GN_ASSERT(&traceCreate, GnError, 54, s_isAccessorCreated, (s_cannotInstantiate));
        return 0;
    }
    GN_TRACE(&traceCreate, 64, (s_accessorCreated, accessor->m_content.m_offset / accessor->m_content.m_size));
    return 1;
}

CFileRange::CFileRange(UInt32 type, UInt64 offset, UInt64 size) : m_type(type), m_offset(offset), m_size(size)
{
    CGnTraceNull trace;
}

CFileRange::~CFileRange()
{
    CGnTraceNull trace;
    m_type = 0;
    m_offset = 0;
    m_size = 0;
}
