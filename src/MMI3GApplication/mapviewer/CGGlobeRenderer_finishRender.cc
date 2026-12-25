/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _FSin=0x0804a10c sqrtf=0x08049788 tanf=0x0804c5b0 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN9CGAGLBase5clearEv=0x08d0e050 _ZN7CHBListIP11SGGlobeTileEC1Ei=0x092e3a64 _ZN7CHBListIP11SGGlobeTileED1Ev=0x092e1468 _ZN7CHBListIP11SGGlobeTileE6insertEiiPKS1_=0x092e765c _ZN7CHBListI12CScreenPointEC1Ev=0x08d12aa8 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CG3DRenderer.h"
#include "CGAGLQnx.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

struct SGStandardFile;

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" float sqrtf(float value);
extern "C" float tanf(float value);
extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" int fprintf(SGStandardFile *file, const char *format, ...) __asm__("FUN_0804a7f0");
extern "C" unsigned glGetError() __asm__("FUN_0804b28c");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
extern "C" void glRotatef(float angle, float x, float y, float z) __asm__("FUN_08049590");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glCullFace(unsigned mode) __asm__("FUN_0804c24c");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
extern "C" void glLightf(unsigned light, unsigned name, float value) __asm__("FUN_0804b05c");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glMaterialfv(unsigned face, unsigned name, const float *values) __asm__("FUN_0804c86c");
extern "C" void glClear(unsigned buffers) __asm__("FUN_0804c47c");
extern "C" void glFinish() __asm__("FUN_080498d8");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glFogf(unsigned name, float value) __asm__("FUN_08048f8c");
extern "C" void glFogfv(unsigned name, const float *values) __asm__("FUN_08048d24");
extern "C" void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
extern "C" void glNormalPointer(unsigned type, int stride, const void *pointer) __asm__("FUN_0804c9a0");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");

extern const CHBTraceInfo traceCGGlobeRendererFinishRender __asm__("d_09d89cb8");
extern const float materialColor[4] __asm__("d_09a09788");
extern SGStandardFile standardError __asm__("d_09a61720");
extern const char textFileError[] __asm__("s_09a09660");
extern const char textError[] __asm__("s_09a09678");

template <> CHBList<SGGlobeTile *>::CHBList(int capacity);
template <> CHBList<SGGlobeTile *>::~CHBList();
template <> void CHBList<SGGlobeTile *>::insert(int index, int count, SGGlobeTile *const *tiles);
template <> CHBList<CScreenPoint>::CHBList();
template <> CHBList<CScreenPoint>::~CHBList();

enum {
    GL_DEPTH_BUFFER_BIT = 0x100,
    GL_FRONT_AND_BACK = 0x408,
    GL_BACK = 0x405,
    GL_CULL_FACE = 0xb44,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LIGHTING = 0xb50,
    GL_DEPTH_TEST = 0xb71,
    GL_NORMALIZE = 0xba1,
    GL_BLEND = 0xbe2,
    GL_PERSPECTIVE_CORRECTION_HINT = 0xc50,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_FOG_HINT = 0xc54,
    GL_FASTEST = 0x1101,
    GL_NICEST = 0x1102,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_SPECULAR = 0x1202,
    GL_POSITION = 0x1203,
    GL_SPOT_DIRECTION = 0x1204,
    GL_SPOT_CUTOFF = 0x1206,
    GL_EMISSION = 0x1600,
    GL_AMBIENT_AND_DIFFUSE = 0x1602,
    GL_MODELVIEW = 0x1700,
    GL_TEXTURE = 0x1702,
    GL_SMOOTH = 0x1d01,
    GL_REPLACE = 0x1e01,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_FOG = 0xb60,
    GL_FOG_START = 0xb63,
    GL_FOG_END = 0xb64,
    GL_FOG_MODE = 0xb65,
    GL_FOG_COLOR = 0xb66,
    GL_TEXTURE_2D = 0xde1,
    GL_FLOAT = 0x1406,
    GL_TRIANGLE_STRIP = 5,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_CLAMP_TO_EDGE = 0x812f,
    GL_ARRAY_BUFFER = 0x8892,
    GL_LIGHT0 = 0x4000,
    GL_LIGHT1 = 0x4001,
    GL_VERTEX_ARRAY = 0x8074,
    GL_NORMAL_ARRAY = 0x8075,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

enum { FogEnabled = 1 };
enum { VertexStride = 32, NormalOffset = 8, PositionOffset = 20 };
enum { TileColumns = 8, TileShift = 3 };

struct SGBackgroundColor {
    unsigned char red() const { return m_channels[2]; }
    unsigned char green() const { return m_channels[1]; }
    unsigned char blue() const { return m_channels[0]; }

    union {
        unsigned m_value;
        unsigned char m_channels[4];
    };
};

SGBackgroundColor backgroundColor(const CGAGLQnx *graphics) __asm__("FUN_08d0e040");

static inline float sine(float angle) { return _FSin(angle, 0); }
static inline float cosine(float angle) { return _FSin(angle, 1); }
static inline double sine(double angle) { return _Sin(angle, 0); }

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

static inline SGGlobePosition operator-(const SGGlobePosition &a, const SGGlobePosition &b)
{
    return SGGlobePosition(a.x() - b.x(), a.y() - b.y());
}

static inline double lengthOf(const double *matrix)
{
    return sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
}

static inline void checkError(CHBTrace &trace, int line)
{
    unsigned error = glGetError();
    if (error) {
        fprintf(&standardError, textFileError, fileCGGlobeRenderer, line, error);
        trace.warning(textError, line, error);
    }
}

static inline void mapToGlobe(float longitude, float latitude, float &normalX, float &normalY, float &normalZ, float &x, float &y, float &z, float curvature)
{
    if (curvature < 0 || curvature > 1.0f)
        hbAssertFailed(225, fileCGGlobeRenderer);
    float stretch = (1.0f - curvature) * 4125296.0f / 6366197.5f + curvature;
    if (curvature > 0) {
        float root = sqrtf(curvature);
        float yaw = longitude * root;
        float pitch = latitude * root;
        float radius = cosine(pitch);
        normalX = sine(yaw) * radius;
        normalZ = cosine(yaw) * radius;
        normalY = sine(pitch);
        x = normalX * 6366197.5f / root * stretch;
        y = normalY * 6366197.5f / root;
        z = normalZ * 6366197.5f / root * stretch;
    } else {
        normalX = 0;
        normalY = 0;
        normalZ = 1.0f;
        x = longitude * 6366197.5f * stretch;
        y = latitude * 6366197.5f;
        z = 0;
    }
}

void CGGlobeRenderer::finishRender()
{
    CHBTrace trace(&traceCGGlobeRendererFinishRender);
    if (!m_7544 && m_projection) {
        if (m_7704)
            reinterpret_cast<CG3DTerrain *>(m_7704)->reset();
        m_7544 = 1;
        double scale = lengthOf(m_projection->viewMatrix());
        SGGlobePosition center = m_projection->pose().center();
        m_7588 = center - SGGlobePosition(m_heightArea.x(), m_heightArea.y());
        if (m_styles && m_styles->m_isLightVisible) {
            SGGlobePosition position = m_styles->m_lightPosition;
            SGGlobeTransform inverse = reinterpret_cast<const SGGlobeTransform *>(m_projection->viewMatrix())->inverse();
            position = inverse * position;
            m_light.place(SGGlobeVector(position.x(), position.y()), -m_projection->pose().heading(), scale, this);
            m_7620 = m_light.height() / m_heightScale;
        } else {
            float height;
            SGGlobeVector position(center.x(), center.y());
            if (heightAt(height, position))
                m_7620 = height;
        }
        m_7244 = m_7620 * scale;
        m_context.surface()->m_target.lock();
        float distance = switchRenderToScreen();
        checkError(trace, 1971);
        glEnableClientState(GL_VERTEX_ARRAY);
        m_scale = distance / scale;
        m_context.graphics()->clear();
        glEnable(GL_DEPTH_TEST);
        glDepthMask(1);
        glDisable(GL_CULL_FACE);
        glDisable(GL_LIGHTING);
        clear();
        glPushMatrix();
        const SGGlobePose &pose = m_projection->pose();
        glScalef(scale, scale, scale);
        glRotatef(m_projection->pose().heading(), 0, 0, 1.0f);
        {
            float normalX;
            float normalY;
            float normalZ;
            float x;
            float y;
            float z;
            mapToGlobe(pose.center().x() / 4125296.0f, pose.center().y() / 6366197.5f, normalX, normalY, normalZ, x, y, z, m_7656);
            if (m_7656 > 0) {
                float latitude = -pose.center().y() / 111111.109375;
                float longitude = pose.center().x() / 72000.0;
                glRotatef(-latitude * sqrtf(m_7656), 1.0f, 0, 0);
                glRotatef(-longitude * sqrtf(m_7656), 0, 1.0f, 0);
                glTranslatef(-x, -y, -z);
            } else {
                glTranslatef(-x, -y, 0);
            }
        }
        if (m_hasTint > 0) {
            float intensity = 1.0f;
            SGLightVector diffuse;
            diffuse.m_values[3] = 1.0f;
            diffuse.m_values[0] = (1.0f - m_tintRed) * m_tintStrength * intensity;
            diffuse.m_values[1] = (1.0f - m_tintGreen) * m_tintStrength * intensity;
            diffuse.m_values[2] = (1.0f - m_tintBlue) * m_tintStrength * intensity;
            SGLightVector direction;
            direction.m_values[2] = -1.0f;
            SGLightVector ambient;
            ambient.m_values[3] = 1.0f;
            glEnable(GL_LIGHT1);
            float height = 0;
            SGGlobeVector target(m_highlightTargetX, m_highlightTargetY);
            if (heightAt(height, target)) {
                SGLightVector position;
                position.m_values[3] = 1.0f;
                position.m_values[0] = m_highlightTargetX;
                position.m_values[1] = m_highlightTargetY;
                position.m_values[2] = height + 100.0 / scale;
                glLightfv(GL_LIGHT1, GL_POSITION, position.m_values);
            }
            glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 20.0f);
            glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, direction.m_values);
            glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse.m_values);
            glLightfv(GL_LIGHT1, GL_AMBIENT, ambient.m_values);
        } else {
            glDisable(GL_LIGHT1);
        }
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnableClientState(GL_NORMAL_ARRAY);
        float material[4];
        memcpy(material, materialColor, sizeof material);
        SGLightVector none;
        none.m_values[3] = 1.0f;
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, material);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, none.m_values);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none.m_values);
        glEnableClientState(GL_NORMAL_ARRAY);
        glEnable(GL_NORMALIZE);
        glShadeModel(GL_SMOOTH);
        glEnable(GL_LIGHTING);
        float nearPlane = m_projection->nearPlane();
        float farPlane = m_scale * scale + m_projection->farPlane();
        SGFacePosition view = m_projection->direction();
        SG3DVertex direction(view.x(), view.y(), view.z(), 0);
        SG3DVertex eye(m_7588.x() - direction.x() * m_scale, m_7588.y() - direction.y() * m_scale, m_7620 - direction.z() * m_scale);
        int startOffset = 0;
        int startStep = 1;
        SG3DVertex up(0, 0, 1);
        {
            SGGlobeVector spacing(0.0072f, 1.0f / 90);
            CGGlobeFrustum &frustum = reinterpret_cast<CGGlobeFrustum &>(m_layers);
            frustum.setPerspective(m_projection->angle(), (float)m_context.m_device->m_size.m_x / m_context.m_device->m_size.m_y, nearPlane, farPlane);
            CGGlobeVector front(view.x(), view.y(), view.z(), 0);
            CGGlobeVector top(0, 0, 1.0f);
            CGGlobeVector origin(center.x() * scale - distance * direction.x(), center.y() * scale - distance * direction.y(),
                m_7620 * scale - direction.z() * distance);
            double length = lengthOf(m_camera.matrix());
            frustum.setScale(CGGlobeVector(length, length, length));
            frustum.setView(origin, front, top);
        }
        CHBList<SGGlobeTile *> tiles(TileCount);
        int x;
        int y;
        int i;
        SGGlobeVector position(m_projection->pose().center().x(), m_projection->pose().center().y());
        cellAt(x, y, position, m_level);
        x = wrap(x, TileColumns);
        y = wrap(y, TileColumns);
        CHBList<CScreenPoint> corners;
        int offsetX = startOffset;
        int offsetY = startOffset;
        int stepX = startOffset;
        int stepY = startStep;
        int remaining = startStep;
        int length = startStep;
        CScreenPoint start(x, y);
        for (i = 0; i < TileCount; i++) {
            SGGlobeTile &tile = m_tiles[wrap(x + offsetX, TileColumns) + wrap(y + offsetY, TileColumns) * TileColumns];
            if (((m_hasBuffer && tile.hasVertices()) || !m_hasBuffer) && tile.isVisible()) {
                SGGlobeTile *visible = &tile;
                tiles.insert(tiles.count(), 1, &visible);
            }
            stepSpiral(offsetX, offsetY, stepX, stepY, remaining, length);
        }
        doTriangulation(m_scale, tiles, 1);
        doTriangulation(m_scale, tiles, 0);
        hbClockTime(&m_deadline);
        m_deadline += (unsigned)m_7932;
        SGBackgroundColor background = backgroundColor(m_context.graphics());
        if (m_fogMode == FogEnabled) {
            SGLightVector color;
            color[0] = background.red() / 255.0f;
            color[1] = background.green() / 255.0f;
            color[2] = background.blue() / 255.0f;
            glEnable(GL_FOG);
            glFogf(GL_FOG_MODE, GL_LINEAR);
            glFogf(GL_FOG_START, distance + m_7548 * sine(tilt(m_projection) / 180.0f * 3.141592653589793) * 0.9f);
            glFogf(GL_FOG_END, distance + m_7548 * sine(tilt(m_projection) / 180.0f * 3.141592653589793));
            glFogfv(GL_FOG_COLOR, color.m_values);
            glHint(GL_FOG_HINT, GL_FASTEST);
        }
        glCullFace(GL_BACK);
        glEnable(GL_CULL_FACE);
        glMatrixMode(GL_TEXTURE);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        checkError(trace, 2183);
        glTranslatef(0, 0, m_7620);
        glScalef(1.0f, 1.0f, m_heightScale);
        glTranslatef(0, 0, -m_7620);
        if (m_hasBuffer && m_hasBufferObjects)
            glBindBufferOES(GL_ARRAY_BUFFER, m_buffer);
        for (i = 0; i < TileCount; i++) {
            const SGGlobeTile &tile = m_tiles[i];
            if (tile.isVisible() && tile.m_level == m_level && tile.m_vertexCount) {
                if (tile.m_state == 2)
                    hbAssertFailed(2205, fileCGGlobeRenderer);
                if (tile.m_visibility == 2)
                    hbAssertFailed(2206, fileCGGlobeRenderer);
                glEnable(GL_TEXTURE_2D);
                if (m_isCaptured) {
                    glBindTexture(GL_TEXTURE_2D, m_captureTexture);
                    m_context.m_surface->bind(m_capture);
                    glMatrixMode(GL_TEXTURE);
                    glLoadIdentity();
                    glMatrixMode(GL_MODELVIEW);
                } else if (tile.m_visibility == 1) {
                    glBindTexture(GL_TEXTURE_2D, m_ids[m_firstLevel]);
                } else if (tile.m_visibility == 0) {
                    glBindTexture(GL_TEXTURE_2D, m_ids[0]);
                } else {
                    glBindTexture(GL_TEXTURE_2D, m_ids[tile.m_textureLevel]);
                }
                setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
                glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                glEnableClientState(GL_TEXTURE_COORD_ARRAY);
                glEnableClientState(GL_NORMAL_ARRAY);
                if (m_hasBuffer && m_hasBufferObjects) {
                    glTexCoordPointer(2, GL_FLOAT, VertexStride, (const char *)((int)tile.m_vertices - (int)&m_vertexData[0]));
                    glNormalPointer(GL_FLOAT, VertexStride, (const char *)((int)tile.m_vertices - (int)&m_vertexData[0]) + NormalOffset);
                    glVertexPointer(3, GL_FLOAT, VertexStride, (const char *)((int)tile.m_vertices - (int)&m_vertexData[0]) + PositionOffset);
                } else {
                    glTexCoordPointer(2, GL_FLOAT, VertexStride, (const char *)tile.m_vertices);
                    glNormalPointer(GL_FLOAT, VertexStride, (const char *)tile.m_vertices + NormalOffset);
                    glVertexPointer(3, GL_FLOAT, VertexStride, (const char *)tile.m_vertices + PositionOffset);
                }
                glDrawArrays(GL_TRIANGLE_STRIP, 0, tile.m_vertexCount);
                glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                if (m_isCaptured) {
                    m_context.m_surface->unbind(m_capture);
                    glBindTexture(GL_TEXTURE_2D, m_ids[0]);
                }
            }
        }
        if (m_hasBuffer && m_hasBufferObjects)
            glBindBufferOES(GL_ARRAY_BUFFER, 0);
        glDisableClientState(GL_NORMAL_ARRAY);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        float radius = m_7548 / scale;
        if (m_styles->m_style->m_skyStyle)
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        drawModels();
        if (m_styles && m_styles->m_isLightVisible && m_projection) {
            glPushMatrix();
            glEnable(GL_LIGHTING);
            glScalef(1.0f, 1.0f, 1.0f / m_heightScale);
            m_light.draw(tilt(m_projection), m_styles->m_style, m_816);
            glPopMatrix();
        }
        drawTexturedFaces(reinterpret_cast<const SGFaceCenter &>(center), radius);
        if (m_styles) {
            float height = 0;
            SGGlobeVector position(m_styles->m_position.x(), m_styles->m_position.y());
            if (heightAt(height, position) != 1)
                height = 0;
            draw3DCarsor(m_styles, 1, tilt(m_projection), height);
        }
        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        glDepthMask(0);
        glPopMatrix();
        glPopMatrix();
        int triangles = m_vertexCount / 8;
        if (!m_hasBuffer) {
            if (triangles) {
                float ratio = (float)triangles / m_7628;
                if (ratio != 2.0f) {
                    ratio = ratio * 0.25f + 0.75f;
                    m_7632 *= ratio;
                    if (m_7632 < 0.5f)
                        m_7632 = 0.5f;
                    if (m_7632 > 50.0f)
                        m_7632 = 50.0f;
                } else {
                    m_7632 = 50.0f;
                }
            }
        }
        if (m_context.graphics()->clientVersion() == CGAGLBase::PbufferMode || !m_context.graphics()->clientVersion())
            glFinish();
        m_context.graphics()->makeUncurrent();
        m_context.surface()->m_target.unlock();
    }
    if (!m_isTriangulated) {
        m_redrawDelay = 1000;
    } else if (m_styles) {
        CGSceneryData *scenery = m_styles->m_scenery;
        if (scenery && (scenery->hasNewContainers() || scenery->hasNewImages()))
            m_redrawDelay = 1000;
    }
}
