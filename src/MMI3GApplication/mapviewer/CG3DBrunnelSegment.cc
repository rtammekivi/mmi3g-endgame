/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZdaPv=0x0807e79c _ZN15SGBrunnelBoundsC1Ev=0x080cd118 _ZN14CGMapLineRangeC1ERKS_=0x092789bc _ZN14CGMapLineFlagsC1ERKS_=0x092788f0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CGBrunnelRouteSegmentC1Eiyii15SGBrunnelOffseth14SGBrunnelStripPK13CGGRLineStyle=0x092dc1d8 _ZN21CGBrunnelRouteSegmentD1Ev=0x092da104 _ZN7CHBListI15SGBrunnelCornerEC1Ev=0x092da044 _ZN7CHBListI15SGBrunnelCornerED1Ev=0x092da0dc _ZN7CHBListI15SGBrunnelVertexEC2ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN19CGBrunnelVertexListD1Ev=0x092a0054 _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN14CGMapLineRangeD1Ev=0x0926a294 glVertexPointer=0x0804b5b8 glTexCoordPointer=0x08048c44 glColorPointer=0x0804c8c0 glDrawArrays=0x08049e50 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"
#include "CGVertexBufferManager.h"
#include "CGGRLineStyle.h"

extern const CHBTraceInfo traceDraw __asm__("d_09d899f4");
extern const CHBTraceInfo traceSetStyle __asm__("d_09d899c4");
extern const char textSegment[] __asm__("s_09a08118");
extern const char textRender[] __asm__("s_09a08148");
extern const char textAllocate[] __asm__("s_09a08178");
extern const char textAllocated[] __asm__("s_09a08198");
extern const char textBind[] __asm__("s_09a081b4");
extern const char textIsChanged[] __asm__("s_09a081c0");
extern const char textLoad[] __asm__("s_09a081d4");
extern const char textSetPointers[] __asm__("s_09a081f8");
extern const char textNewStyle[] __asm__("s_09a08478");

enum { GL_TRIANGLE_STRIP = 5, GL_UNSIGNED_BYTE = 0x1401, GL_FLOAT = 0x1406 };

extern "C" {
void glVertexPointer(int size, int type, int stride, const void *data);
void glTexCoordPointer(int size, int type, int stride, const void *data);
void glColorPointer(int size, int type, int stride, const void *data);
void glDrawArrays(int mode, int first, int count);
}

template <> CHBList<CShortPoint>::CHBList(const CHBList<CShortPoint> &other);
template <> CHBList<SGBrunnelCorner>::CHBList();
template <> CHBList<SGBrunnelCorner>::~CHBList();
template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> SGBrunnelCorner &CHBList<SGBrunnelCorner>::operator[](int index) __asm__("FUN_092daa10");

class CGBrunnelLineColor {
public:
    CGBrunnelLineColor(const CGBrunnelLineColor &other) : m_value(other.m_value) {}
    UInt8 alpha() const { return m_channels[3]; }

private:
    union {
        unsigned m_value;
        UInt8 m_channels[4];
    };
};

class CGBrunnelLineDirection {
public:
    CGBrunnelLineDirection(const CGBrunnelLineDirection &other) : m_value(other.m_value) {}

private:
    float m_value;
};

struct SGBrunnelLineStyle {
    int m_width;
    int m_borderWidth;
    CGBrunnelLineColor m_colors[2];
    int m_isEnabled;
    int m_pattern;
    CGBrunnelLineDirection m_direction;
    int m_isRounded;
};

struct SGBrunnelLineEnd {
    int m_id;
    int m_kind;
    CGMapLineRange m_range;
    int m_width;
    short m_size;
    CGMapLineFlags m_flags;
};

struct SGBrunnelLineStyles {
    int isVisible() const
    {
        return (m_line.m_colors[1].alpha() && m_line.m_borderWidth) ||
               (m_background.m_colors[1].alpha() && m_background.m_borderWidth) ||
               (m_foreground.m_colors[1].alpha() && m_foreground.m_borderWidth);
    }

    SGBrunnelLineStyle m_line;
    SGBrunnelLineStyle m_background;
    SGBrunnelLineStyle m_foreground;
    SGBrunnelLineEnd m_ends[2];
    int m_160;
    int m_164;
};

inline CGBrunnelBuffer::~CGBrunnelBuffer()
{
    if (m_buffer)
        m_manager->free(m_buffer);
}

CGBrunnelRouteSegment::CGBrunnelRouteSegment(const int level, const unsigned long long tile, const int element, int options, SGBrunnelOffset offset,
    unsigned char width, SGBrunnelStrip strip, const CGGRLineStyle *style)
    : m_useCount(1), m_strip(strip), m_options(options), m_offset(offset), m_412(width), m_isRoute(0), m_hasBeenPassed(0),
      m_isChanged(1), m_routeStyle(0), m_style(0), m_436(1.0f), m_isNew(1)
{
    m_buffer.m_textures = (void *)style;
    m_buffer.m_buffer = 0;
    m_buffer.m_manager = 0;
    m_buffer.m_isChanged = 1;
    m_key.m_level = level;
    m_key.m_tile = tile;
    m_key.m_element = element;
    m_start = strip.m_left[0];
    m_end = strip.m_left[strip.m_left.count() - 1];
    for (int i = 0; i < strip.m_left.count(); i++)
        m_bounds.extend(SGBrunnelPoint2(strip.m_left[i].m_x, strip.m_left[i].m_y));
    createCorners();
}

CGBrunnelRouteSegment::~CGBrunnelRouteSegment()
{
}

void CGBrunnelRouteSegment::draw(CGVertexBufferManager *manager)
{
    CHBTrace trace(&traceDraw);
    CHBList<SGBrunnelVertex> &points = m_strip.m_left;
    double startX = points[0].m_x;
    double startY = points[0].m_y;
    double startZ = points[0].m_z;
    double endX = points[points.count() - 1].m_x;
    double endY = points[points.count() - 1].m_y;
    double endZ = points[points.count() - 1].m_z;
    trace.info(textSegment, startX, startY, startZ, endX, endY, endZ);
    trace.info(textRender, m_key.m_element, m_corners.count() * sizeof(SGBrunnelCorner));
    if (manager)
        m_buffer.m_manager = manager;
    if (m_buffer.m_manager) {
        int size = m_corners.count() * sizeof(SGBrunnelCorner);
        if (!m_buffer.m_buffer) {
            trace.info(textAllocate);
            if (size) {
                int buffer = m_buffer.m_manager->allocate(size);
                trace.info(textAllocated, m_buffer.m_buffer, size);
                if (buffer)
                    m_buffer.m_buffer = buffer;
            }
        } else {
            trace.info(textBind, m_buffer.m_buffer);
            m_buffer.m_manager->bind(m_buffer.m_buffer);
        }
        trace.info(textIsChanged, m_buffer.m_isChanged);
        if (m_buffer.m_isChanged) {
            trace.info(textLoad, m_buffer.m_buffer, size);
            const SGBrunnelCorner *corners = &m_corners[0];
            m_buffer.m_manager->upload(0, size, corners);
        }
        m_buffer.m_isChanged = 0;
    }
    if (m_buffer.m_manager) {
        trace.info(textSetPointers);
        glVertexPointer(3, GL_FLOAT, sizeof(SGBrunnelCorner), m_buffer.m_manager->data());
        glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SGBrunnelCorner), m_buffer.m_manager->data() + 12);
        glTexCoordPointer(2, GL_FLOAT, sizeof(SGBrunnelCorner), m_buffer.m_manager->data() + 16);
    } else {
        glVertexPointer(3, GL_FLOAT, sizeof(SGBrunnelCorner), &m_corners[0]);
        glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SGBrunnelCorner), &m_corners[0].m_color);
        glTexCoordPointer(2, GL_FLOAT, sizeof(SGBrunnelCorner), &m_corners[0].m_u);
    }
    glDrawArrays(GL_TRIANGLE_STRIP, 0, m_corners.count());
    if (m_buffer.m_manager)
        m_buffer.m_manager->unbind();
    m_isNew = 0;
}

void CGBrunnelRouteSegment::setStyle(const CGGRLineStyle *style)
{
    CHBTrace trace(&traceSetStyle);
    if (style) {
        SGBrunnelLineStyles styles = reinterpret_cast<const SGBrunnelLineStyles &>(style->styles());
        if (styles.isVisible()) {
            trace.info(textNewStyle);
            m_style = style;
        }
    }
}
