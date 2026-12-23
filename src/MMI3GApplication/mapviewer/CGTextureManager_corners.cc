/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17SGMapStyleTextureC1Ei=0x092afae4 __fpscr_values=0x09a61230 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char textureManagerFile[] __asm__("s_09a02840");
extern const unsigned short noTextureStart __asm__("d_098336ec");
extern const unsigned short noTextureEnd __asm__("d_098336ee");

struct SGTextureSize {
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct SGTextureArea {
    int x() const { return m_x; }
    int y() const { return m_y; }
    int m_x;
    int m_y;
    SGTextureSize m_size;
};

struct SGTextureCorner {
    SGTextureCorner() {}
    SGTextureCorner(unsigned short x, unsigned short y) : m_x(x), m_y(y) {}

    void set(unsigned short x, unsigned short y)
    {
        m_x = x;
        m_y = y;
    }
    unsigned short x() const { return m_x; }
    unsigned short y() const { return m_y; }
    SGTextureCorner &operator=(const SGTextureCorner &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    unsigned short m_x;
    unsigned short m_y;
};

class CGTextureCorners {
public:
    void clear() __asm__("FUN_092afcc8");
    void set(const SGTextureArea &area) __asm__("FUN_092afc00");
    void set(const SGTextureCorner &from, const SGTextureCorner &to) __asm__("FUN_092afd8a");
    static int isOverlapping(const void *, const CGTextureCorners &a, const CGTextureCorners &b) __asm__("FUN_092afd30");
    static int commonSide(const void *, const CGTextureCorners &a, const CGTextureCorners &b) __asm__("FUN_092afdb0");

private:
    SGTextureCorner m_from;
    SGTextureCorner m_to;
};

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
