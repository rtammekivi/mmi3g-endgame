/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17SGMapStyleTextureC1Ei=0x092afae4 __fpscr_values=0x09a61230 */
#include "CGTextureCorners.h"

extern const unsigned short noTextureStart __asm__("d_098336ec");
extern const unsigned short noTextureEnd __asm__("d_098336ee");

void CGTextureCorners::clear()
{
    m_from.set(noTextureStart, noTextureStart);
    m_to.set(noTextureEnd, noTextureEnd);
}

void CGTextureCorners::set(const SGTextureCorner &from, const SGTextureCorner &to)
{
    m_from = from;
    m_to = to;
}

void CGTextureCorners::set(const SGTextureArea &area)
{
    m_from.set(noTextureStart, noTextureStart);
    m_to.set(noTextureEnd, noTextureEnd);
    if (area.m_size.width() && area.m_size.height()) {
        short y = area.m_y;
        short x = area.m_x;
        m_from.set(x, y);
        m_to = SGTextureCorner(area.m_x + area.m_size.width(), area.m_y + area.m_size.height());
    }
}

int CGTextureCorners::isOverlapping(const void *, const CGTextureCorners &a, const CGTextureCorners &b)
{
    return a.m_from.x() < b.m_to.x() && a.m_to.x() > b.m_from.x() && a.m_from.y() < b.m_to.y() && a.m_to.y() > b.m_from.y();
}

int CGTextureCorners::commonSide(const void *, const CGTextureCorners &a, const CGTextureCorners &b)
{
    if (a.m_from.x() == b.m_from.x() && a.m_to.x() == b.m_to.x() && a.m_from.y() == b.m_to.y())
        return 1;
    if (a.m_from.x() == b.m_from.x() && a.m_to.x() == b.m_to.x() && a.m_to.y() == b.m_from.y())
        return 3;
    if (a.m_from.y() == b.m_from.y() && a.m_to.y() == b.m_to.y() && a.m_to.x() == b.m_from.x())
        return 2;
    if (a.m_from.y() == b.m_from.y() && a.m_to.y() == b.m_to.y() && a.m_from.x() == b.m_to.x())
        return 4;
    return 0;
}

struct SGMapStyleTexture {
    SGMapStyleTexture(int texture);
    void coordinates(float *to) const __asm__("FUN_092afb08");

    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

SGMapStyleTexture::SGMapStyleTexture(int texture) : m_texture(texture), m_x(0), m_y(0), m_width(0), m_height(0)
{
}

void SGMapStyleTexture::coordinates(float *to) const
{
    if (!to) {
        hbAssertFailed(303, textureManagerFile);
        return;
    }
    float left = (m_x + 0.5f) * (1 / 1024.0f);
    float top = (m_y + 0.5f) * (1 / 2048.0f);
    float right = (m_x + m_width - 0.5f) * (1 / 1024.0f);
    float bottom = (m_y + m_height - 0.5f) * (1 / 2048.0f);
    *to++ = left;
    *to++ = top;
    *to++ = left;
    *to++ = bottom;
    *to++ = right;
    *to++ = top;
    *to++ = right;
    *to++ = bottom;
}
