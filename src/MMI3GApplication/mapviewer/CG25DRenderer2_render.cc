/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN9CGAGLBase5clearEv=0x08d0e050 _ZN8CGAGLQnx4blitEP12CGSurfaceQnxRK11CScreenRectS1_RK12CScreenPoint=0x08d07b9c _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN16CG2DTileListBaseC2Ev=0x0805f2ec _ZN16CG2DTileListBaseD2Ev=0x0805f374 _ZN12CGGlobeSignsC1Ev=0x092e4938 _ZN12CGGlobeSignsD1Ev=0x092e4958 */
#include "CG25DRenderer2.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glMultMatrixf(const float *matrix) __asm__("FUN_08049ea4");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern "C" int glGetError() __asm__("FUN_0804b28c");
void toMatrix(const double *affine, float *matrix) __asm__("FUN_09259994");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");

extern const CHBTraceInfo traceRender __asm__("d_09d8a228");
extern const char textTileCount[] __asm__("s_09a0c100");
extern const char textRendering[] __asm__("s_09a0c138");
extern const char textTileError[] __asm__("s_09a0c148");
extern const char textRenderError[] __asm__("s_09a0c16c");
extern int tileRendererFlags __asm__("d_09a5f684");
extern CScreenPoint markedPoint __asm__("d_09d8a1e4");

enum {
    GL_LINE_LOOP = 2,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_DEPTH_TEST = 0xb71,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_NICEST = 0x1102,
    GL_FLOAT = 0x1406,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702
};

enum { ShowArea = 1, SmoothLines = 8, MarkLines = 16 };
enum { CameraChange = 1, PositionChange = 8 };
enum { Border = 30, AllLayers = 31 };

struct SG25DFactory {
    int m_0[6];
    int m_hasLevels;
    int m_28[336];
    int m_level;
    unsigned m_features;
    int m_1380[3];
    float m_longestLine;

    int level() const { return m_hasLevels ? m_level : 0; }
    float longestLine() const { return m_longestLine; }
    unsigned features() const { return m_features; }
};

struct CG25DCorner : SGGRPoint {
    CG25DCorner() : SGGRPoint(0, 0) {}
    CG25DCorner(double x, double y) : SGGRPoint(x, y) {}
    ~CG25DCorner() {}
};

class CGGRCancelFlag;

class CG25DTileDrawer {
public:
    void setTiles(const class CG2DTileList &tiles) __asm__("FUN_092b35e0");
    void draw(const double *view, const SGGRPoint *corners, CGSurfaceQnx *surface, float zoom, float longest, const CGGRCancelFlag *cancelFlag,
        CGMapPainter *painter, int flags, int kind, int level, int width, int markedStyle, unsigned char layers, unsigned features) __asm__("FUN_092b33a4");
};

class CGGlobeSigns {
public:
    CGGlobeSigns();
    ~CGGlobeSigns();

private:
    int m_0[4];
};

struct CG2DTileListBase {
    CG2DTileListBase();
    ~CG2DTileListBase();

    int m_count;
    int m_capacity;
    CGGRTile **m_data;
    CGGRTile *m_default;
};

class CG2DTileList : public CG2DTileListBase {
public:
    CG2DTileList() { m_default = 0; }
    int count() const { return m_count; }
    void append(CGGRTile *tile) { insert(m_count, 1, &tile); }

private:
    void insert(int index, int count, CGGRTile *const *tiles) __asm__("FUN_0805f480");
};

struct SG25DMatrixValues {
    float m_values[16];
};

struct SG25DVertices {
    SG25DVertices() { memset(m_values, 0, sizeof m_values); }

    float m_values[16];
};

static inline bool isEqual(const CScreenSize &a, const CScreenSize &b)
{
    return a.width() == b.width() && a.height() == b.height();
}

static inline int isTrue(int value)
{
    if (value)
        return 1;
    return 0;
}

static inline int isSet(int value)
{
    return value != 0;
}

static inline void setSize(CScreenRect &area, const CScreenSize &size)
{
    area.m_size = size;
    area.normalize();
}

static inline void setArea(CScreenRect &area, const CScreenPoint &origin, const CScreenSize &size)
{
    area.m_origin = origin;
    area.m_size = size;
    area.normalize();
}

int CG25DRenderer2::render(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera &camera, unsigned changes, int isForced, SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRender);
    m_4028 = 0;
    if (m_target.m_kind == Onscreen) {
        if (!(isEqual(m_surfaceArea.size(), m_context.surface()->size()) > 0)) {
            m_surfaceArea.m_origin = CScreenPoint(Border, Border);
            setSize(m_surfaceArea, m_context.surface()->size());
            createSurface(CScreenSize(m_surfaceArea.size().width() + 2 * Border, m_surfaceArea.size().height() + 2 * Border));
        }
    } else if (m_target.m_kind == Offscreen) {
        if (!(isEqual(m_surfaceArea.size(), m_context.surface()->size()) > 0)) {
            setSize(m_surfaceArea, m_context.surface()->size());
            createSurface(m_surfaceArea.size());
        }
    } else {
        setSize(m_surfaceArea, m_context.surface()->size());
    }
    int isMapStyleMissing = !m_mapStyle && styles;
    if (isMapStyleMissing)
        m_mapStyle = styles->m_mapStyle;
    if (styles)
        m_style = styles->m_style;
    m_styles = styles;
    if (styles)
        m_heading = styles->m_camera.pose().heading();
    const double *view = camera.viewMatrix();
    double scale = sqrt(view[0] * view[0] + view[3] * view[3]);
    unsigned areaChanges = 0;
    if (styles)
        areaChanges = styles->m_mode;
    const SGGlobePoint &pixel = camera.pose().pixel();
    const SGGlobePoint &lastPixel = m_camera.pose().pixel();
    CScreenPoint offset(pixel.m_x - lastPixel.m_x, pixel.m_y - lastPixel.m_y);
    int turn = camera.pose().heading() - m_camera.pose().heading();
    int isUnchanged = 0;
    if (m_target.m_kind == Onscreen && !m_hasSurface) {
        if (!isForced && !offset.x() && !offset.y() && !turn && camera.distance() == m_camera.distance())
            isUnchanged = 1;
    }
    int isReused = isUnchanged;
    if (m_scale > scale * 1.01f || m_scale < scale * 0.99f) {
        m_scale = scale;
        m_highlight.resetArea();
        isReused = 0;
    }
    CG2DTileList list;
    int isChanged = m_tileCount != count;
    int isIncomplete = 0;
    m_tileCount = count;
    if (trace.isEnabled(64))
        trace.debug(textTileCount, count, isTrue(isReused), isTrue(m_hasSurface));
    if (tiles) {
        for (unsigned i = 0; i < count; i++) {
            if (tiles[i]) {
                list.append(tiles[i]);
                if (!tiles[i]->m_68) {
                    isIncomplete = 1;
                    isChanged = 1;
                }
            }
        }
    }
    if (!isReused) {
        trace.info(textRendering);
        CScreenPoint position(0, 0);
        if (offset.x() || offset.y())
            areaChanges |= PositionChange;
        if (camera.distance() != m_camera.distance() || turn)
            areaChanges |= CameraChange;
        m_hasSurface = 0;
        setCamera(camera);
        ((CG25DTileDrawer &)m_surfaces).setTiles(list);
        m_buffer->m_target.lock();
        beginMapDrawing();
        m_context.graphics()->clear();
        clearBuffer();
        CG25DCorner corners[4];
        for (unsigned i = 0; i < 4; i++)
            corners[i] = CG25DCorner(m_corners[i].x(), m_corners[i].y());
        m_store.restore();
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        m_painter->disable(GL_DEPTH_TEST);
        int flags;
        if (m_context.graphics()->clientVersion() == 2 || (tileRendererFlags & SmoothLines) > 0)
            flags = 2;
        else
            flags = 0;
        flags |= (tileRendererFlags & MarkLines) > 0 ? 1 : 0;
        if (list.count()) {
            float zoom = m_styles ? m_styles->m_camera.pose().zoom() : 0;
            int level = ((const SG25DFactory *)m_context.m_factory)->level();
            ((CG25DTileDrawer &)m_surfaces).draw(camera.viewMatrix(), corners, m_buffer, zoom, ((const SG25DFactory *)m_context.m_factory)->longestLine(),
                (const CGGRCancelFlag *)&m_4028, m_painter, flags, 0, level, 0, 0, AllLayers, ((const SG25DFactory *)m_context.m_factory)->features());
        }
        if (int error = glGetError())
            trace.error(textTileError, glErrorName(error));
        if ((tileRendererFlags & ShowArea) > 0) {
            CScreenRect area(m_highlight.area());
            float points[16] = {m_corners[0].x(), m_corners[0].y(), m_corners[1].x(), m_corners[1].y(), m_corners[2].x(), m_corners[2].y(), m_corners[3].x(), m_corners[3].y(),
                area.x(), area.y(), area.x() + area.size().width(), area.y(), area.x() + area.size().width(), area.y() + area.size().height(), area.x(), area.y() + area.size().height()};
            m_painter->setVertexPointer(2, GL_FLOAT, 0, points);
            m_painter->pushMatrix();
            float matrix[16];
            toMatrix(camera.viewMatrix(), matrix);
            m_painter->multiplyMatrix(matrix);
            m_painter->setColor(0, 0, 1.0f, 1.0f);
            m_painter->drawArrays(GL_LINE_LOOP, 0, 4);
            m_painter->setColor(1.0f, 1.0f, 0, 1.0f);
            m_painter->drawArrays(GL_LINE_LOOP, 4, 4);
            m_painter->popMatrix();
        }
        m_buffer->m_target.unlock();
    } else {
        m_painter->begin(m_buffer);
    }
    if (m_target.m_kind == Onscreen && m_target.hasSurface()) {
        CScreenPoint origin(0, 0);
        m_context.graphics()->blit(m_buffer, m_surfaceArea, m_context.surface(), origin);
    }
    m_context.surface()->m_target.lock();
    m_context.graphics()->makeCurrent(m_context.surface());
    if (m_context.graphics()->pixelFormat()) {
        m_painter->setMatrixMode(GL_TEXTURE);
        m_painter->loadIdentity();
        m_painter->setMatrixMode(GL_PROJECTION);
        m_painter->loadIdentity();
        m_painter->setMatrixMode(GL_MODELVIEW);
        m_painter->pushMatrix();
        m_painter->loadIdentity();
        drawStyle(m_context.surface(), m_surfaceArea);
        m_painter->setMatrixMode(GL_PROJECTION);
        m_painter->loadIdentity();
        m_painter->loadMatrix(m_projectionMatrix);
        m_painter->setMatrixMode(GL_MODELVIEW);
        m_painter->popMatrix();
    } else {
        drawStyle(m_context.surface(), m_surfaceArea);
    }
    if (m_farHeight > 1.0f)
        drawBackground();
    if (markedPoint.x() >= 0) {
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        float matrix[16];
        toMatrix(camera.viewMatrix(), matrix);
        glMultMatrixf(matrix);
        CScreenPoint point(markedPoint);
        convertFromScreen(point);
        convertFromMap(point);
        float size = 50.0f / m_scale;
        float points[8] = {point.x(), point.y() - size, point.x() + size, point.y(), point.x(), point.y() + size, point.x() - size, point.y()};
        glColor4f(0, 0, 0, 1.0f);
        glVertexPointer(2, GL_FLOAT, 0, points);
        glDrawArrays(GL_LINE_LOOP, 0, 4);
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
    }
    if (int error = glGetError())
        trace.error(textRenderError, glErrorName(error));
    m_painter->finish();
    m_context.surface()->m_target.unlock();
    m_highlight.setChanges(areaChanges, isChanged, isIncomplete);
    {
        CGGlobeSigns signs;
        int hasNewSigns = takeSigns(signs);
        m_highlight.doNaming(m_context.m_surface, m_camera, this, tiles, count, offset, (unsigned)m_camera.pose().zoom(), signs, hasNewSigns);
    }
    m_isFinished = 0;
    return 1;
}
