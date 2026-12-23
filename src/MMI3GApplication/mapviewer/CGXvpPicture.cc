/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN10CGXvpPaintC1Ev=0x08d5deb8 _ZN10CGXvpPaintC1ERKS_=0x08d5dedc _ZN12CGXvpNoPaintC1Ev=0x08d5dcc8 _ZN12CGXvpNoPaintD1Ev=0x08d5dcf4 _ZN10CGXvpStyleC1Ev=0x08d5dd40 _ZN10CGXvpStyleD1Ev=0x08d5dda8 _ZN9CGXvpPathD1Ev=0x08d5dde4 _ZN10CGXvpGroupD1Ev=0x08d5e26c _ZN12CGXvpPictureD1Ev=0x08d5e110 _ZN7CHBListIPvEixEi=0x0805f3e4 _ZN7CHBListIPvE6appendERKS0_=0x0805f580 _ZN7CHBListIPvED2Ev=0x0805f374 _ZTV10CGXvpPaint=0x0983ba9c */
#include "CGXvpPicture.h"

CGXvpPaint::CGXvpPaint(const CGXvpPaint &other) : m_kind(other.m_kind), m_color(other.m_color), m_opacity(other.m_opacity)
{
}

CGXvpStyle::CGXvpStyle()
    : m_line(CGXvpNoPaint()), m_lineWidth(0x10000), m_lineCap(0), m_lineJoin(0), m_miterLimit(0x40000), m_fillRule(1), m_id(-1)
{
}

CGXvpPicture::~CGXvpPicture()
{
    int i;
    {
        int count = m_groups.count();
        for (i = 0; i < count; i++)
            delete m_groups[i];
    }
    {
        int count = m_paths.count();
        for (i = 0; i < count; i++)
            delete m_paths[i];
    }
    {
        int count = m_styles.count();
        for (i = 0; i < count; i++)
            delete m_styles[i];
    }
}
