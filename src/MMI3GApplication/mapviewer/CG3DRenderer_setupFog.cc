/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _FSin=0x0804a10c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CGFaceRenderer.h"
#include "CGGMemTracker.h"
#include "CHBTrace.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glFogf(unsigned name, float value) __asm__("FUN_08048f8c");
extern "C" void glFogfv(unsigned name, const float *values) __asm__("FUN_08048d24");
extern "C" void glPixelStorei(unsigned name, int value) __asm__("FUN_08048e58");
extern "C" void glGenTextures(int count, unsigned *textures) __asm__("FUN_0804922c");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glActiveTexture(unsigned texture) __asm__("FUN_0804d0f4");
extern "C" void glTexImage2D(unsigned target, int level, int internalFormat, int width, int height, int border, unsigned format, unsigned type,
    const void *pixels) __asm__("FUN_080490f8");
extern void (*glTexGeniOES)(unsigned coordinate, unsigned name, int value) __asm__("d_09a5af48");
extern void (*glTexGenfvOES)(unsigned coordinate, unsigned name, const float *values) __asm__("d_09a5af54");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const CHBTraceInfo traceCG3DRendererSetupFog __asm__("d_09d89fb0");

enum {
    GL_FOG_START = 0xb63,
    GL_FOG_END = 0xb64,
    GL_FOG_MODE = 0xb65,
    GL_FOG_COLOR = 0xb66,
    GL_TEXTURE_GEN_S = 0xc60,
    GL_TEXTURE_GEN_T = 0xc61,
    GL_UNPACK_ALIGNMENT = 0xcf5,
    GL_TEXTURE_2D = 0xde1,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_RGBA = 0x1908,
    GL_S = 0x2000,
    GL_T = 0x2001,
    GL_DECAL = 0x2101,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_EYE_LINEAR = 0x2400,
    GL_TEXTURE_GEN_MODE = 0x2500,
    GL_EYE_PLANE = 0x2502,
    GL_NEAREST = 0x2600,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_CLAMP_TO_EDGE = 0x812f,
    GL_TEXTURE0 = 0x84c0,
    GL_TEXTURE1 = 0x84c1
};

enum { FogPlain = 1, FogTextured = 3 };
enum { FogTextureSize = 256 };

struct SGFogColor {
    unsigned red() const { return m_color >> 16 & 0xff; }
    unsigned green() const { return m_color >> 8 & 0xff; }
    unsigned blue() const { return m_color & 0xff; }

    unsigned m_color;
    int m_depth;
};

struct SGFogStyle {
    int depth() const { return m_colors[m_count - 1].m_depth; }

    int m_0[2];
    int m_count;
    int m_12;
    SGFogColor m_colors[1];
};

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
const SGFogStyle *fogOf(void *sky) __asm__("FUN_09273658");

static inline const SGGlobePose &poseOf(const CG3DCamera *camera)
{
    return reinterpret_cast<const CGGlobeCamera *>(camera)->pose();
}

static inline double sine(double angle) { return _Sin(angle, 0); }
static inline double toRadians(double degrees) { return degrees / 57.29577951308232; }

void CG3DRenderer::setupFog(float distance)
{
    CHBTrace trace(&traceCG3DRendererSetupFog);
    if (!m_isPerspective) {
        if (m_fogKind == FogPlain && m_projection) {
            SGBackgroundColor background = backgroundColor(m_context.graphics());
            SGLightVector color;
            color[3] = 1.0f;
            color[0] = background.red() / 255.0f;
            color[1] = background.green() / 255.0f;
            color[2] = background.blue() / 255.0f;
            glFogf(GL_FOG_MODE, GL_LINEAR);
            glFogf(GL_FOG_START, distance + m_depth * sine(toRadians(tilt(m_projection))) * 0.8f);
            glFogf(GL_FOG_END, distance + m_depth * sine(toRadians(tilt(m_projection))) * 0.95f);
            glFogfv(GL_FOG_COLOR, color.m_values);
        }
        if (m_styles && m_projection) {
            void *sky = m_styles->m_style->m_skyStyle;
            bool isTextured = m_fogKind == FogTextured && sky;
            if (isTextured) {
                int depth = 1;
                const SGFogStyle *fog = fogOf(sky);
                if (fog) {
                    depth = fog->depth();
                    depth -= fog->m_colors[0].m_depth;
                    if (!m_fogTexture || fog != m_fogStyle) {
                        int size = FogTextureSize;
                        unsigned *pixels = new unsigned[size * size];
                        int count = fog->m_count;
                        float scale = (float)size / depth;
                        float offset = -fog->m_colors[0].m_depth * scale;
                        int *rows = new int[count];
                        rows[0] = 0;
                        rows[count - 1] = size - 1;
                        for (int i = 1; i < count - 1; i++)
                            rows[i] = (int)(fog->m_colors[i].m_depth * scale + offset);
                        int index = 0;
                        for (int row = 0; row < size; row++) {
                            float weight = (float)(rows[index + 1] - row) / (rows[index + 1] - rows[index]);
                            float nextWeight = 1.0f - weight;
                            const SGFogColor &next = fog->m_colors[index + 1];
                            const SGFogColor &color = fog->m_colors[index];
                            int red = (int)(nextWeight * next.red() + weight * color.red());
                            int green = (int)(nextWeight * next.green() + weight * color.green());
                            int blue = (int)(nextWeight * next.blue() + weight * color.blue());
                            for (int column = 0; column < size; column++)
                                pixels[row * size + column] = red | green << 8 | blue << 16 | column << 24;
                            if (row >= rows[index + 1])
                                index++;
                        }
                        delete[] rows;
                        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
                        if (!m_fogTexture)
                            glGenTextures(1, &m_fogTexture);
                        else
                            memTracker.freeMglDeleteTextures(1, (int *)&m_fogTexture);
                        memTracker.setTexture(m_fogTexture);
                        glBindTexture(GL_TEXTURE_2D, m_fogTexture);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                        memTracker.allocMglTexImage2D(0, GL_RGBA, size, size, 0, GL_UNSIGNED_BYTE);
                        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
                        delete[] pixels;
                        m_fogStyle = fog;
                    }
                }
                glActiveTexture(GL_TEXTURE1);
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, m_fogTexture);
                setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
                float heading = toRadians(poseOf(m_projection).heading());
                float height = m_projection->height();
                const SGGlobePosition &center = poseOf(m_projection).center();
                SGFacePosition target(center.x() + height / m_3492 * _FSin(heading, 0),
                    center.y() + height / m_3492 * _FSin(heading, 1), 0);
                SGFacePosition eye = reinterpret_cast<const CGGlobeCamera *>(m_projection)->eye();
                eye.m_z = eye.z() / (m_scale * m_heightFactor * m_heightScale);
                SGFacePosition direction = target - eye;
                SGFacePosition up(0, 0, 1.0f);
                SGFacePosition side = direction.cross(up);
                SGFacePosition normal = side.cross(direction);
                normal.normalize();
                SGLightVector plane;
                plane[0] = normal.m_x / normal.m_z * m_3492 / depth * (m_scale * m_heightFactor * m_heightScale);
                plane[1] = normal.m_y / normal.m_z * m_3492 / depth * (m_scale * m_heightFactor * m_heightScale);
                plane[2] = m_3492 / depth * (m_scale * m_heightFactor * m_heightScale);
                plane[3] = -(plane[0] * target.m_x + plane[1] * target.m_y + plane[2] * m_height);
                glEnable(GL_TEXTURE_GEN_T);
                glTexGeniOES(GL_T, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
                glTexGenfvOES(GL_T, GL_EYE_PLANE, plane.m_values);
                SGLightVector slope;
                slope.m_values[0] = _FSin(heading, 0) * m_3492 * 0.009f;
                slope.m_values[1] = _FSin(heading, 1) * m_3492 * 0.009f;
                slope.m_values[3] = -0.009f * height - (slope.m_values[0] * center.x() + slope.m_values[1] * center.y()) + 1.0;
                glEnable(GL_TEXTURE_GEN_S);
                glTexGeniOES(GL_S, GL_TEXTURE_GEN_MODE, GL_EYE_LINEAR);
                glTexGenfvOES(GL_S, GL_EYE_PLANE, slope.m_values);
                glActiveTexture(GL_TEXTURE0);
            }
        }
    }
}
