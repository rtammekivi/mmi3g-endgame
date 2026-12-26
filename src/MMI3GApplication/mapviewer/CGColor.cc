/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN7CGColorC1Ehhhh=0x08cf937c _ZN7CGColorC2Ehhhh=0x08cf93ae glColor4x=0x0804cf34 __fpscr_values=0x09a61230 */
#include "CGColor.h"

extern "C" void glColor4x(int red, int green, int blue, int alpha);

void CGColor::clear()
{
    m_red = 0;
    m_green = 0;
    m_blue = 0;
    m_alpha = 0;
}

UInt8 CGColor::getComponent(float value) const
{
    int component = static_cast<int>(value * 255.0);
    if (component < 0)
        return 0;
    if (component > 255)
        return 255;
    return component;
}

void CGColor::set(float red, float green, float blue, float alpha)
{
    m_red = getComponent(red);
    m_green = getComponent(green);
    m_blue = getComponent(blue);
    m_alpha = getComponent(alpha);
}

CGColor::CGColor(UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha)
{
    m_red = red;
    m_green = green;
    m_blue = blue;
    m_alpha = alpha;
}

void CGColor::select() const
{
    unsigned alpha = (m_alpha << 16) / 255u;
    unsigned blue = (m_blue << 16) / 255u;
    unsigned green = (m_green << 16) / 255u;
    unsigned red = (m_red << 16) / 255u;
    glColor4x(red, green, blue, alpha);
}

CGColor CGColor::scale(float factor) const
{
    return CGColor(
        static_cast<UInt8>(m_red * factor),
        static_cast<UInt8>(m_green * factor),
        static_cast<UInt8>(m_blue * factor),
        static_cast<UInt8>(m_alpha * factor));
}
