/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SG25DMatrixC1Ev=0x093c6644 _ZN11SG25DMatrixC1ERKS_=0x093c63b0 _ZN11SG25DBoundsC1Ev=0x080cd118 _FSin=0x0804a10c tanf=0x0804c5b0 ceilf=0x0804c594 sqrtf=0x08049788 fabsf=0x08049f68 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 */
#include "CG25DRenderer.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

extern "C" float tanf(float angle);
extern "C" float ceilf(float value);
extern "C" float sqrtf(float value);
extern "C" float fabsf(float value);
extern "C" float _FSin(float angle, unsigned quadrant);
int roundToInt(double value) __asm__("FUN_09259a98");
double scaleX(const double *matrix) __asm__("FUN_092cfc54");
double scaleY(const double *matrix) __asm__("FUN_092cfc7c");
CScreenRect operator|(const CScreenRect &a, const CScreenRect &b) __asm__("FUN_08d526e0");
int operator!=(const CScreenRect &a, const CScreenRect &b) __asm__("FUN_080bc200");
CScreenRect &moveBack(CScreenRect &area, const CScreenPoint &offset) __asm__("FUN_08d563fc");

extern const CHBTraceInfo traceUpdateViewingFrustum __asm__("d_09d8a2f8");
extern int cameraFlags __asm__("d_09a5f68c");

enum { FlatView = 4 };
enum { CornerCount = 4 };

static inline SG25DPoint operator+(const SG25DPoint &a, const SG25DPoint &b) { return SG25DPoint(a.m_x + b.m_x, a.m_y + b.m_y); }
static inline SG25DPoint operator-(const SG25DPoint &a, const SG25DPoint &b) { return SG25DPoint(a.m_x - b.m_x, a.m_y - b.m_y); }
static inline SG25DPoint operator*(const SG25DPoint &a, float factor) { return SG25DPoint(a.m_x * factor, a.m_y * factor); }

struct SG25DTransform {
    SG25DTransform inverse() const __asm__("FUN_092b2498");
    SG25DPoint operator*(const SG25DPoint &corner) const __asm__("FUN_092e0da0");

    double m_values[2][3];
};

class SG25DBounds {
public:
    SG25DBounds();
    void extend(const SG25DPoint &corner) __asm__("FUN_080cd5ec");
    const SG25DPoint &position() const { return m_minimum; }
    SG25DPoint size() const __asm__("FUN_092e3c3c");

private:
    SG25DPoint m_minimum;
    SG25DPoint m_maximum;
};

struct SG25DTileSource {
    CScreenPoint tileSize() const __asm__("FUN_09323a54");
};

struct SG25DLight {
    enum { Size = 4 };

    SG25DLight(float x, float y, float z, const float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    const float &operator[](unsigned index) const
    {
        if (index >= Size)
            hbAssertFailed(331, fileCG25DRenderer);
        return m_values[index];
    }
    SG25DLight &operator=(const SG25DLight &other)
    {
        if (&other != this) {
            for (int i = 0; i < Size; i++)
                m_values[i] = other[i];
        }
        return *this;
    }

    float m_values[Size];
};

struct SGFaceWindow {
    float m_x;
    float m_y;
    float m_z;
    float m_depth;
};

class CGFaceView : public CGFaceRenderer {
public:
    SGFaceWindow windowPosition(const SGFacePosition &position) const __asm__("FUN_092adefc");
    void begin(const CGGlobeCamera &camera, const SGGlobeDevice &device, int isOrthographic, float scale) __asm__("FUN_092af280");
    void setView(CGTextureManager *textures, float depth, float yaw, float pitch, float radius, const SGFacePosition &eye, const SGGlobePosition &center,
        const SG25DLight &light, unsigned screenFaceCount, unsigned faceCount, float referenceDepth) __asm__("FUN_092ad4c4");
};

static inline SG25DMatrix translation(const SGFacePosition &offset)
{
    SG25DMatrix matrix;
    matrix.setTranslation(offset);
    return matrix;
}

static inline int exceeds(const CScreenRect &area, CScreenRect previous) { return previous != (area | previous); }

static inline void setSize(SGGlobeAngles &size, float height, float aspect)
{
    size.m_y = height;
    size.m_x = size.m_y * aspect;
}

inline void CGGlobeFrustum::setPerspective(float angle, float aspect, float nearPlane, float farPlane)
{
    m_near = nearPlane;
    m_far = farPlane;
    float slope = tanf(angle * 0.017453292f * 0.5f);
    setSize(m_nearSize, m_near * slope, aspect);
    setSize(m_farSize, m_far * slope, aspect);
}

int CG25DRenderer::setCamera(const CGGlobeCamera *camera)
{
    CHBTrace trace(&traceUpdateViewingFrustum);
    CScreenPoint offset = reinterpret_cast<const CScreenPoint &>(camera->pose().pixel()) - reinterpret_cast<const CScreenPoint &>(m_projection.pose().pixel());
    SG25DPoint move(offset.x(), offset.y());
    const float limit = 5.0f;
    float pitch;
    if (camera->distance() > m_skyScale) {
        pitch = (camera->distance() * 0.5f + m_skyScale) / 1.5f;
        if (fabsf(m_skyScale - pitch) < limit) {
            float step = pitch > m_skyScale ? limit : -limit;
            const float next = fabsf(camera->distance() - m_skyScale) > fabsf(step) ? m_skyScale + step : camera->distance();
            pitch = next;
        }
        m_skyScale = pitch;
    } else {
        m_skyScale = camera->distance();
    }
    m_projection = *camera;
    float width = m_context.m_device->m_size.m_x;
    float height = m_context.m_device->m_size.m_y;
    m_slope = tanf(camera->angle() / 360.0f * 3.1415927f);
    m_aspect = width / height * m_slope;
    m_mapScale = width * 0.5f / m_aspect;
    float far = m_projection.farPlane() + m_mapScale;
    float tilt = m_skyScale / 180.0f * 3.1415927f;
    SG25DMatrix rotation;
    rotation.setRotationX(tilt);
    SGFacePosition position(0, 0, m_mapScale);
    int isFlat = (cameraFlags & FlatView) > 0;
    float factor = isFlat ? 8.0f : 1.0f;
    float near = m_projection.nearPlane();
    float offsetX = m_projection.offset().x() - width * 0.5f;
    float offsetY = m_projection.offset().y() - height * 0.5f;
    float centerX = offsetX / (width * 0.5f);
    float centerY = offsetY / (height * 0.5f);
    m_projectionMatrix.setFrustum(-m_aspect * (centerX + 1.0f) * near * factor, m_aspect * (1.0f - centerX) * near * factor,
        m_slope * (1.0f - centerY) * near * factor, -m_slope * (centerY + 1.0f) * near * factor, near * factor, far * factor);
    m_projectionMatrix = m_projectionMatrix * translation(-position * factor);
    m_viewMatrix = isFlat ? translation(SGFacePosition(width * -0.5f - offsetX, height * -0.5f - offsetY, 0))
                                                           : rotation * translation(SGFacePosition(width * -0.5f - offsetX, height * -0.5f - offsetY, 0));

    SGFacePosition eye = rotation * position;
    float upper = m_projection.offset().y() / m_mapScale;
    float lower = (height - m_projection.offset().y()) / m_mapScale;
    SGFacePosition lowerNormal = rotation * SGFacePosition(0, 1, -lower);
    SGFacePosition upperNormal = rotation * SGFacePosition(0, -1, -upper);
    float bottom = eye.y() + eye.z() * (lowerNormal.z() / lowerNormal.y());
    float top;
    if (upperNormal.y() * eye.y() + eye.z() * upperNormal.z() > (far - m_mapScale) * upperNormal.y())
        top = eye.y() + eye.z() * (upperNormal.z() / upperNormal.y());
    else
        top = far - m_mapScale;
    const float farHeight = -top * eye.y() / m_mapScale;
    int farWidth = (int)ceilf(m_context.m_device->m_size.m_x * (farHeight + m_mapScale) / m_mapScale);
    int nearWidth = (int)ceilf(m_context.m_device->m_size.m_x * (m_mapScale - bottom * eye.y() / m_mapScale) / m_mapScale);
    m_fogLevel = (int)ceilf(eye.z() + upperNormal.y() / upperNormal.z() * (eye.y() - top));
    top -= offsetY;
    bottom -= offsetY;
    m_area.setHeight((int)ceilf(top - bottom));
    m_area.m_origin = CScreenPoint((int)((width - farWidth) * 0.5f * (centerX + 1.0f)), (int)(height * 0.5f - top));
    m_area.setWidth(farWidth);
    m_3668 = nearWidth;
    int leftInset = (int)((m_area.size().width() - nearWidth) * 0.5f * (centerX + 1.0f));
    int rightInset = (int)((nearWidth - m_area.size().width()) * 0.5f * (1.0f - centerX));
    SG25DTransform inverse = reinterpret_cast<const SG25DTransform *>(camera->viewMatrix())->inverse();
    int right = m_area.right();
    int bottomRow = m_area.y();
    SG25DPoint corners[CornerCount] = {
        SG25DPoint(right, bottomRow),
        SG25DPoint(right + rightInset, bottomRow + m_area.size().height()),
        SG25DPoint(m_area.x() + leftInset, m_area.y() + m_area.size().height()),
        SG25DPoint(m_area.x(), m_area.y())
    };
    m_eyeHeight = eye.z();
    SG25DBounds bounds;
    const SG25DTileSource &tiles = reinterpret_cast<const SG25DTileSource &>(m_tiles);
    float tileWidth = tiles.tileSize().x();
    float tileHeight = tiles.tileSize().y();
    float length = sqrtf(move.x() * move.x() + move.y() * move.y());
    if (length < 1.0f)
        length = 1.0f;
    SG25DPoint ahead(move.x() / length * tileWidth, move.y() / length * tileHeight);
    CScreenPoint &aheadPixel = m_3988;
    aheadPixel.m_x = roundToInt(ahead.x());
    aheadPixel.m_y = roundToInt(ahead.y());
    for (int i = 0; i < CornerCount; i++) {
        corners[i] = inverse * corners[i];
        m_corners[i] = corners[i];
        bounds.extend(corners[i]);
        m_textureCorners[i] = m_corners[i] + ahead;
    }
    CScreenPoint &texturePosition = m_texturePosition;
    texturePosition.m_x = (int)(m_projection.pose().center().x() + 0.5);
    texturePosition.m_y = (int)(m_projection.pose().center().y() + 0.5);
    SG25DPoint axis = (m_corners[3] - m_corners[0]) * 0.5f + m_corners[0] - ((m_corners[2] - m_corners[1]) * 0.5f + m_corners[1]);
    float scale = 1.0f / sqrtf(axis.x() * axis.x() + axis.y() * axis.y());
    axis.m_x *= scale;
    axis.m_y *= scale;
    float zoom = 1.0f / m_textureScale;
    float depth = m_projection.farPlane();
    CScreenPoint &textureSize = m_textureSize;
    textureSize.m_x = (int)(axis.x() * depth * zoom * 0.5f + 0.5f);
    textureSize.m_y = (int)(axis.y() * depth * zoom * 0.5f + 0.5f);
    CScreenRect visible(CScreenPoint((int)bounds.position().x(), (int)bounds.position().y()),
        CScreenSize((int)bounds.size().x(), (int)bounds.size().y()));
    CScreenRect previous = reinterpret_cast<const CScreenRect &>(m_naming.m_bufferedRect);
    if (previous != (visible | previous)) {
        int extent = visible.size().width() > visible.size().height() ? visible.size().width() : visible.size().height();
        int margin = (extent + 9) / 10;
        const CScreenSize &inner = visible.size();
        CScreenSize &size = previous.m_size;
        size.m_width = inner.width() + margin * 2;
        previous.normalize();
        size.m_height = inner.height() + margin * 2;
        previous.normalize();
        previous.m_origin = visible.origin();
        moveBack(previous, CScreenPoint(margin, margin));
        m_naming.m_4 = 1;
        reinterpret_cast<CScreenRect &>(m_naming.m_bufferedRect) = previous;
    }

    float scaleHorizontal = scaleX(m_projection.matrix());
    float scaleVertical = scaleY(m_projection.matrix());
    SGFacePosition scales(scaleHorizontal, scaleVertical, scaleY(m_projection.matrix()));
    const SGGlobePosition &center = m_projection.pose().position();
    CGGlobeFrustum &frustum = reinterpret_cast<CGGlobeFrustum &>(m_layers);
    frustum.setPerspective(m_projection.angle(), width / height, m_projection.nearPlane(), m_mapScale + m_projection.farPlane());
    frustum.setScale(CGGlobeVector(scales.x(), scales.y(), scales.z()));
    SGFacePosition direction = m_projection.direction();
    CGGlobeVector origin(center.x() / scales.x() - direction.x() * m_mapScale, center.y() / scales.y() - direction.y() * m_mapScale, -direction.z() * m_mapScale);
    frustum.setView(origin, CGGlobeVector(direction.x(), direction.y(), direction.z()), CGGlobeVector(0, 0, 1.0f));
    if (m_styles) {
        const SGGlobeStyle *style = m_styles->m_style;
        double angle = (float)style->m_lightAngle;
        float ratio = 1.0f / style->m_lightRatio;
        if (ratio >= 1.0f)
            ratio = 0.9f;
        SG25DLight &light = reinterpret_cast<SG25DLight &>(m_lightPosition);
        float radians = angle * 3.14159265358979323846 / 180.0;
        float x = _FSin(radians, 0);
        float y = -_FSin(radians, 1);
        long long unit = 1;
        light = SG25DLight(x, y, ratio / sqrtf((float)unit - ratio * ratio), 0);
    }
    SGGlobePosition viewCenter = m_projection.pose().center();
    SGFacePosition ground(m_projection.pose().center().x(), m_projection.pose().center().y(), 0);
    SGFaceWindow window = static_cast<CGFaceView *>(m_faceRenderer.m_renderer)->windowPosition(ground);
    SGFacePosition viewDirection = m_projection.direction();
    SGFacePosition viewEye(viewCenter.x() - viewDirection.x() * m_mapScale, viewCenter.y() - viewDirection.y() * m_mapScale, 0 - viewDirection.z() * m_mapScale);
    static_cast<CGFaceView *>(m_faceRenderer.m_renderer)->setView(m_textures, scales.y(), -m_projection.pose().heading(), m_skyScale, m_projection.farPlane() * scales.y(), viewEye,
        viewCenter, reinterpret_cast<const SG25DLight &>(m_lightPosition), m_context.m_images->count() * 2, m_context.m_images->count() * 2, window.m_depth);
    static_cast<CGFaceView *>(m_faceRenderer.m_renderer)->begin(m_projection, *m_context.m_device, 0, 0);
    return 1;
}
