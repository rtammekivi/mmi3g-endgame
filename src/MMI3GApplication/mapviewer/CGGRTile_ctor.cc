/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZTV8CGGRTile=0x09a06b5c _ZN8CGGRTileC1EP10CGGROpenGLRK13CGGRTransformRK10SGGRLimitsPK12SGGRTileInfo=0x092d12b4 _ZN12SGGRTileSizeC1Ev=0x092cf3c4 _ZN10SGGRLimitsC1Ev=0x08d0b728 _ZN10SGGRLimitsC1ERK12SGGRPositionS2_=0x08d0b784 _ZN12CGGRTileDataC1Ev=0x0925a5d0 _ZN13CGGRStripListC1Ev=0x092f3118 _ZN12SGGRTileInfoC1Ev=0x092a30a4 _ZN13CGGRTransformC1Ev=0x08d59844 */
#include "CGGRTile.h"

CGGRTile::CGGRTile(CGGROpenGL *openGL, const CGGRTransform &transform, const SGGRLimits &limits, const SGGRTileInfo *info)
    : m_context((CGGRTileContext *)openGL), m_indices(0), m_transform(transform), m_68(0), m_changedJobs(0), m_lastChangedJob(0), m_areaJob(0),
      m_colorJob(0), m_jobs(0), m_lastJob(0), m_112(0), m_isPrepared(0), m_styles(0), m_lineVertices(0), m_nextLineVertex(0), m_firstVertex(0),
      m_vertices(0), m_largestStrip(0), m_236(0), m_240(0), m_shownLevel(0), m_248(0), m_320(0), m_324(0), m_isChanged(1), m_plainBuffer(0),
      m_texturedBuffer(0), m_scale(0), m_texturedList(0), m_plainList(0), m_504(0)
{
    CGGRTransform inverse = m_transform.inverse();
    if (limits.m_from.x() < limits.m_to.x() && limits.m_from.y() < limits.m_to.y()) {
        SGGRPosition from = inverse * limits.m_from;
        SGGRPosition to = inverse * limits.m_to;
        m_limits = SGGRLimits(from, to);
    }
    if (info)
        m_info = *info;
}
