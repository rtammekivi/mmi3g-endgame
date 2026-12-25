#ifndef CGGRFRAMEBUFFERBACKEND_H
#define CGGRFRAMEBUFFERBACKEND_H

#pragma interface

void *hbMalloc(unsigned size) __asm__("FUN_0805e5e0");
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
void hbFree(void *memory) __asm__("FUN_0805e7a0");
void hbAssertFail(int line, const char *file) __asm__("FUN_08084cfc");

enum {
    GL_LINE_SMOOTH = 0x0b20,
    GL_LINE_STIPPLE = 0x0b24,
    GL_SHORT = 0x1402,
    GL_UNSIGNED_SHORT = 0x1403,
    GL_FLOAT = 0x1406,
    GL_FIXED = 0x140c,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701
};

struct CGColor {
    CGColor();
    CGColor(unsigned color);

    unsigned char m_red;
    unsigned char m_green;
    unsigned char m_blue;
    unsigned char m_alpha;
};

struct CGGRPoint {
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    void copy(const CGGRPoint &other)
    {
        m_v[0] = other.m_v[0];
        m_v[1] = other.m_v[1];
    }

    union {
        struct {
            int m_x;
            int m_y;
        };
        int m_v[2];
    };
};

struct CGGRPointF {
    void set(float x, float y)
    {
        m_x = x;
        m_y = y;
    }

    float m_x;
    float m_y;
};

struct CGGRClipRect;

struct CGGRStippleColor {
    void set(const CGColor &color)
    {
        m_isTransparent = color.m_alpha == 0;
        if (!m_isTransparent)
            m_color = *(const unsigned *)&color;
    }

    int m_isTransparent;
    unsigned m_color;
};

class CGGRRaster {
public:
    CGGRRaster();
    void plot(int x, int y) { m_buffer[y * m_pitch + x] = m_color; }
    static unsigned mix(const unsigned &from, const unsigned &to, unsigned part)
    {
        unsigned color = to & 0xff00ff00;
        unsigned high = from & 0xff00ff00;
        high = ((color - high) * (part >> 3) >> 5) + high & 0xff00ff00;
        unsigned low = from & 0x00ff00ff;
        low = (((to & 0x00ff00ff) - low) * part >> 8) + low & 0x00ff00ff;
        return high | low;
    }
    void blend(int x, int y, unsigned coverage)
    {
        unsigned *pixel = m_buffer + y * m_pitch + x;
        *pixel = mix(*pixel, m_color, coverage >> 8);
    }
    static unsigned mixNeighbour(const unsigned &from, unsigned to, unsigned part)
    {
        unsigned color = to & 0xff00ff00;
        unsigned high = from & 0xff00ff00;
        unsigned fine = part >> 3;
        high = ((color - high) * fine >> 5) + high & 0xff00ff00;
        unsigned low = from & 0x00ff00ff;
        unsigned rest = to & 0x00ff00ff;
        low = ((rest - low) * part >> 8) + low & 0x00ff00ff;
        return high | low;
    }
    void blendNeighbour(int x, int y, unsigned coverage)
    {
        unsigned *pixel = m_buffer + y * m_pitch + x;
        *pixel = mixNeighbour(*pixel, m_color, coverage >> 8);
    }
    void blendStippled(int x, int y, unsigned short coverage)
    {
        if (!m_stippleColor->m_isTransparent) {
            unsigned *pixel = m_buffer + y * m_pitch + x;
            *pixel = mix(*pixel, m_stippleColor->m_color, coverage >> 8);
        }
    }
    void blendNeighbourStippled(int x, int y, unsigned short coverage)
    {
        if (!m_stippleColor->m_isTransparent) {
            unsigned *pixel = m_buffer + y * m_pitch + x;
            *pixel = mix(*pixel, m_stippleColor->m_color, coverage >> 8);
        }
    }
    void advanceStipple()
    {
        if (--m_stippleCount) {
            m_stippleColor = &m_stippleColors[m_stippleBits & 1];
            m_stippleBits >>= 1;
        } else {
            m_stippleCount = 32;
            m_stippleBits = m_stipple;
        }
    }
    void plotStippled(int x, int y)
    {
        if (!m_stippleColor->m_isTransparent)
            m_buffer[y * m_pitch + x] = m_stippleColor->m_color;
        if (--m_stippleCount) {
            m_stippleColor = &m_stippleColors[m_stippleBits & 1];
            m_stippleBits >>= 1;
        } else {
            m_stippleCount = 32;
            m_stippleBits = m_stipple;
        }
    }
    void setStipple(unsigned stipple, const CGColor &first, const CGColor &second)
    {
        m_stippleColors[0].set(first);
        m_stippleColors[1].set(second);
        m_stipple = stipple;
        m_stippleColor = &m_stippleColors[stipple & 1];
        m_stippleBits = stipple;
        m_stippleCount = 32;
    }
    void fillTriangle(const CGGRPoint &first, const CGGRPoint &second, const CGGRPoint &third, const CGGRClipRect &clip) __asm__("FUN_0932e3ec");
    void fillTriangle(const CGGRPointF &first, const CGGRPointF &second, const CGGRPointF &third, const CGGRClipRect &clip) __asm__("FUN_0932d06c");
    void setLineWidth(int width) { m_lineWidth = width; }
    void setColor(const CGColor &color) { m_color = *(const unsigned *)&color; }

    unsigned *m_buffer;
    unsigned m_color;
    int m_pitch;
    unsigned m_stipple;
    unsigned m_stippleBits;
    int m_stippleCount;
    CGGRStippleColor m_stippleColors[2];
    CGGRStippleColor *m_stippleColor;
    int m_lineWidth;
};

struct CGGRClipRect {
    CGGRClipRect();

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGGRVertexArray {
    CGGRVertexArray() : m_size(0), m_type(0), m_stride(0), m_data(0) {}
    int m_size;
    int m_type;
    int m_stride;
    const void *m_data;
};

struct CGGRBackendFlags {
    CGGRBackendFlags(unsigned flags);

    int isSet(unsigned flag) const { return (m_flags & flag) != 0; }
    void set(unsigned flag) { m_flags |= flag; }
    void clear(unsigned flag) { m_flags &= ~flag; }

    unsigned m_flags;
};

struct CGLinePoint {
    CGLinePoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGLinePoint() {}
    int x() const { return m_x; }
    int y() const { return m_y; }
    void setX(int x) { m_x = x; }
    void setY(int y) { m_y = y; }
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    void copy(const CGLinePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
    }

    int m_x;
    int m_y;
};

class CGLineIterator {
public:
    CGLineIterator(int x0, int y0, int x1, int y1, const CGGRClipRect *clip, int flags);
    ~CGLineIterator();
    void start() __asm__("FUN_093c3168");
    int next() __asm__("FUN_093c31c4");
    void reverse() __asm__("FUN_093c321e");
    int isVisible() const { return m_remaining; }

    CGLinePoint m_position;

private:
    void clip(const CGGRClipRect *clip, int flags) __asm__("FUN_093c3260");

    CGLinePoint m_end;
    CGLinePoint m_delta;
    CGLinePoint m_step;
    CGLinePoint m_error;
    int m_length;
    int m_remaining;
};

class CGGRFramebuffer {
public:
    CGGRFramebuffer(int features, int parent);
    virtual ~CGGRFramebuffer();

protected:
    int supports(int feature) const { return (m_features & feature) != 0; }

    int m_4[2];
    int m_features;
    int m_16;
};

class CGGRFramebufferBackend : public CGGRFramebuffer {
public:
    CGGRFramebufferBackend(int features);
    virtual ~CGGRFramebufferBackend();
    void beginFrame() __asm__("FUN_09330300");
    void setLineWidth(float width) __asm__("FUN_09330324");
    void vertexPointer(int size, int type, int stride, const void *data) __asm__("FUN_09330348");
    void lineStipple(unsigned pattern, const CGColor &first, const CGColor &second) __asm__("FUN_093306a4");
    void drawLine(const CGGRPoint &from, const CGGRPoint &to) __asm__("FUN_093303a4");
    void drawStippledLine(const CGGRPoint &from, const CGGRPoint &to) __asm__("FUN_09330440");
    void drawLine(const CGGRPointF &from, const CGGRPointF &to) __asm__("FUN_09330508");
    void drawStippledLine(const CGGRPointF &from, const CGGRPointF &to) __asm__("FUN_093305c0");
    void drawSmoothLine(const CGGRPointF &from, const CGGRPointF &to) __asm__("FUN_093306fc");
    void drawSmoothStippledLine(const CGGRPointF &from, const CGGRPointF &to) __asm__("FUN_09331600");
    void drawSmoothLine(const CGGRPoint &from, const CGGRPoint &to) __asm__("FUN_09330e9c");
    void drawSmoothStippledLine(const CGGRPoint &from, const CGGRPoint &to) __asm__("FUN_09331ea4");

protected:
    CGGRRaster m_raster;
    CGGRClipRect m_clip;
    int m_84;
    CGGRVertexArray m_vertices;
    CGGRBackendFlags m_flags;
};

#endif
