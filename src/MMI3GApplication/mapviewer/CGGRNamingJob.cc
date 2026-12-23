/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGGRNamingJobC1EiiiRK16CGProjectionSizeiiRK14CGGRNamingAreaRK15CGMapProjectionii=0x09328648 _ZTV13CGGRNamingJob=0x09a0eee0 _ZN7CGGRJobC2Ej=0x0931f7a4 _ZN7CGGRJobD2Ev=0x0931f7ec memset=0x0804b7cc _ZN20CGProjectionViewportC1ERKS_=0x08121ba0 _ZN18CGProjectionCameraC1ERKS_=0x08d30ae8 */
#include "CGGRNamingJob.h"

CGGRNamingJob::CGGRNamingJob(int renderer, int names, int tile, const CGProjectionSize &offset, int style, int language,
    const CGGRNamingArea &area, const CGMapProjection &projection, int flags, int context)
    : CGGRJob(17), m_renderer(renderer), m_names(names), m_tile(tile), m_offset(offset), m_style(style), m_language(language),
      m_area(area), m_projection(projection), m_flags(flags), m_context(context)
{
}
