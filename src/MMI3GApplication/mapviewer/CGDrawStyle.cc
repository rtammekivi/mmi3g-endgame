/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CGDrawColorC1Ev=0x08cf92cc _ZN11CGDrawColorC1Ei=0x08cf939e _ZN10CGDrawFontC1Ev=0x09336980 _ZN15CGDrawColorPairC1ERKaS1_=0x093367a0 _ZN15CGDrawLineStyleC1Ev=0x09336680 _ZN15CGDrawTextStyleC1Ev=0x093369a0 _ZN11CGDrawStyleC1Ev=0x09336a00 _ZN17CGDrawSymbolStyleC1Ev=0x09336f24 */
#include "CGDrawStyle.h"

CGDrawLineStyle::CGDrawLineStyle() : m_width(0), m_outline(0), m_scale(1), m_pattern(0), m_flags(0)
{
}

CGDrawColorPair::CGDrawColorPair(const signed char &first, const signed char &second) : m_first(first), m_second(second)
{
}

CGDrawFont::CGDrawFont() : m_family(0), m_size(0), m_weight(0), m_width(0), m_height(0)
{
}

CGDrawTextStyle::CGDrawTextStyle() : m_color(0), m_outlineColor(0), m_alignment(0), m_angle(0), m_shadow(-1, 0)
{
}

CGDrawStyle::CGDrawStyle() : m_flags(0), m_background(0)
{
}

CGDrawSymbolStyle::CGDrawSymbolStyle()
    : m_x(0), m_y(0), m_z(0)
{
}
