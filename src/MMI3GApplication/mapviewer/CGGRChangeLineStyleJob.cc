/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN22CGGRChangeLineStyleJobC1EiiRK11CGDrawStyle=0x09328278 _ZN22CGGRChangeLineStyleJobD1Ev=0x0932843c _ZN22CGGRChangeLineStyleJobD0Ev=0x093284a0 _ZTV22CGGRChangeLineStyleJob=0x09a0ee74 _ZN7CGGRJobC2Ej=0x0931f7a4 _ZN7CGGRJobD2Ev=0x0931f7ec _ZN10CGDrawFontC1ERKS_=0x092789bc _ZN10CGDrawFontD1Ev=0x0926a294 _ZN15CGDrawColorPairC1ERKS_=0x092788f0 _ZN15CGDrawColorPairD1Ev=0x0926a286 _ZdlPv=0x0807e414 */
#include "CGGRLineStyleJob.h"

CGGRChangeLineStyleJob::CGGRChangeLineStyleJob(int renderer, int line, const CGDrawStyle &style)
    : CGGRJob(5), m_line(line), m_style(style), m_renderer(renderer)
{
}

CGGRChangeLineStyleJob::~CGGRChangeLineStyleJob()
{
}
