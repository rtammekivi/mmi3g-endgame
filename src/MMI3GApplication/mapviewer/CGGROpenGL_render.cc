/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 sprintf=0x0804bf58 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGGRTileListC1Ev=0x092d2da8 _ZN12CGGRTileListD1Ev=0x08d33c3c _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZNK13CG3DRectangle4sizeEv=0x08d0bab8 _ZN14CGGRMarkerListC1Ev=0x092d6938 _ZN14CGGRMarkerListD1Ev=0x092d6950 _ZN14CGGRTileIdListC1Ei=0x08d13284 _ZN14CGGRTileIdListD1Ev=0x08d132a8 _ZN9SGGRColorC1Effff=0x08cf9324 */
#include "CGGlobeRenderer.h"
#include "CGGROpenGL.h"
#include "CG3DRectangleSet.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float floorf(float value) __asm__("FUN_0804cde4");
extern "C" float ceilf(float value) __asm__("FUN_0804c594");

extern const CHBTraceInfo traceRender __asm__("d_09d89860");
extern const char fileCGGROpenGL[] __asm__("d_09a070a0");
extern const char textTileCount[] __asm__("s_09a07620");
extern const char textCounts[] __asm__("s_09a07660");
extern const char textTile[] __asm__("s_09a0768c");
extern const char textAllocatedTile[] __asm__("s_09a076a0");
extern const char textMissingTile[] __asm__("s_09a076bc");

void setScaleRange(float from, float to, float minimum, float maximum) __asm__("FUN_092ac218");
void hbAssertMessage(int line, const char *file, const char *message) __asm__("FUN_0807eea8");
int isValid(const SGGRPosition &size) __asm__("FUN_08d067f0");

enum { DetailLevel = 8, PoisChange = 3, BorderWidth = 2, RefreshModes = 0x96 };

class CGGRMarkerList {
public:
    CGGRMarkerList();
    ~CGGRMarkerList();

private:
    int m_0[4];
};

class CGGRTileIdList {
public:
    CGGRTileIdList(int allowsDuplicates = 0);
    ~CGGRTileIdList();

private:
    int m_0[8];
};

struct SGGRSignArea {
    int right() const { return m_x + m_width; }
    int bottom() const { return m_y + m_height; }

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGGRSignAreas {
    const SGGRSignArea &operator[](int index) const __asm__("FUN_092d5370");
    int count() const { return m_count; }

    int m_count;
    int m_4[3];
};

struct SGGRSignTile {
    int m_id;
    CGGRSignAreas m_areas;
};

struct CGGRSignTiles {
    const SGGRSignTile &operator[](int index) const __asm__("FUN_092d6a2c");
    int count() const { return m_count; }

    int m_count;
};

class CGGRSignSource {
public:
    virtual const CGGRSignTiles &tiles();
};

class CGGRSignLayer {
public:
    int update(CGGRTileList &tiles, int isRefresh) __asm__("FUN_093342dc");
};

struct SGGRScaleRange {
    float m_firstScale;
    float m_lastScale;
    float m_minimum;
    float m_maximum;
};

struct SGGRMapStyle {
    int m_0[468];
    SGGRScaleRange m_scales;
};

struct SGGRCorner : SGGRPoint {
    SGGRCorner(double x, double y) : SGGRPoint(x, y) {}
    ~SGGRCorner() {}
};

void CGGROpenGL::render(CGGRTile **tiles, int count, const CGGlobeCamera *camera, int mode, int isForced, SGGlobeStyles *styles)
{
    CHBTrace trace(&traceRender);
    trace.info(textTileCount, count);
    CGGRLock lock(m_mutex);
    if (m_isDrawing)
        hbAssertFailed(867, fileCGGROpenGL);
    m_isDrawing = 1;
    m_oldTiles = tiles;
    m_tileCount = count;
    m_capture = (CGGRCaptureTarget *)styles;
    capture();
    if (styles) {
        const SGGRScaleRange &scales = ((const SGGRMapStyle *)styles->m_style)->m_scales;
        setScaleRange(scales.m_firstScale, scales.m_lastScale, scales.m_minimum, scales.m_maximum);
    }
    switchRenderer();
    bool isReady = tiles && styles;
    if (isReady && count) {
        CGGRTileList list;
        list.insert(0, count, tiles);
        if (((CGGRSignLayer *)styles->m_overlay)->update(list, (styles->m_mode & RefreshModes) != 0))
            styles->setPois(PoisChange);
    }
    if (m_renderer) {
        pthread_mutex_lock((CHBMutex *)&m_captureMutex);
        if (!m_dirtyArea.isEmpty()) {
            m_dirtyMargin += 2;
            if (styles) {
                double margin = m_dirtyMargin + 2;
                const double *matrix = camera->viewMatrix();
                double scale = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
                m_dirtyArea.grow((int)(margin / (scale * 2 * styles->m_camera.pose().zoom() / styles->m_276[6])));
            }
            CGPixel size = m_dirtyArea.size();
            CScreenPoint position(m_dirtyArea.left(), m_dirtyArea.top());
            m_renderer->unused63(CScreenRect(position, CScreenSize(size.x(), size.y())));
            m_dirtyArea.clear();
            m_dirtyMargin = 0;
        }
        pthread_mutex_unlock((CHBMutex *)&m_captureMutex);
        if (styles && styles->m_396 && m_signSource) {
            CGGRMarkerList markers;
            CGGRTileIdList ids;
            const CGGRSignTiles &signTiles = m_signSource->tiles();
            for (int i = 0; i < signTiles.count(); i++) {
                const CGGRSignAreas &areas = signTiles[i].m_areas;
                for (int j = 0; j < areas.count(); j++) {
                    CScreenPoint topLeft((int)floorf(areas[j].m_x * 0.0072f), (int)floorf(areas[j].m_y / 90.0f));
                    CScreenPoint bottomRight((int)ceilf(areas[j].right() * 0.0072f), (int)ceilf(areas[j].bottom() / 90.0f));
                    CScreenPoint size = bottomRight - topLeft;
                    m_renderer->unused63(CScreenRect(topLeft, CScreenSize(size.m_x, size.m_y)));
                }
            }
        }
        if (m_renderer)
            ((CGGlobeRendererBase *)m_renderer)->updateScenery((CGGRJobQueue *)&m_tileCache);
        unsigned tileCount = this->tileCount();
        for (unsigned i = 0; i < tileCount; i++) {
            CGGRTile *tile = this->tile(i);
            if (tile && m_tiles.find(tile) < 0) {
                char text[500];
                sprintf(text, textCounts, m_tileCount, m_newTiles.count());
                trace.error(text);
                hbAssertMessage(967, fileCGGROpenGL, text);
                for (unsigned j = 0; j < tileCount; j++)
                    trace.error(textTile, j, this->tile(j));
                for (int j = 0; j < m_tiles.count(); j++) {
                    const CGGRTile *allocated = m_tiles[j];
                    if (allocated) {
                        int level = allocated->data().level();
                        trace.error(textAllocatedTile, j, level, allocated->data().id());
                    } else {
                        trace.error(textMissingTile, j);
                    }
                }
            }
        }
        if (isValid(m_frame.m_size))
            m_renderer->render(tiles, count, camera, mode, isForced, styles);
    }
    reinterpret_cast<SGGlobeTransform &>(m_view) = *(const SGGlobeTransform *)camera->viewMatrix();
    while (m_releasedTiles)
        m_releasedTiles->release();
    if (tiles) {
        unsigned tileCount = this->tileCount();
        for (unsigned i = 0; i < tileCount; i++) {
            CGGRTile *tile = this->tile(i);
            if (tile)
                tile->finishJobs();
        }
    }
    if (trace.isEnabled(DetailLevel) && m_hasBounds) {
        int width = BorderWidth;
        SGGRColor color(1.0f, 1.0f, 0.0f, 1.0f);
        SGGRCorner corners[4] = { SGGRCorner(0, 0), SGGRCorner(m_frame.m_size.x(), 0), SGGRCorner(m_frame.m_size.x(), m_frame.m_size.y()), SGGRCorner(0, m_frame.m_size.y()) };
        for (int i = 0; i < 4; i++)
            camera->toMap((SGGlobePosition &)corners[i], 1);
        m_painter.drawRectangle(corners[0], corners[1], color, width);
        m_painter.drawRectangle(corners[1], corners[2], color, width);
        m_painter.drawRectangle(corners[2], corners[3], color, width);
        m_painter.drawRectangle(corners[3], corners[0], color, width);
        m_painter.finish();
        m_hasBounds = 0;
    }
}
