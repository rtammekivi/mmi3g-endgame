/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN14CGTexturedFaceC1Eifffffifi=0x092ac270 _ZN14CGTexturedFaceD1Ev=0x092ac3f8 _ZNK7CGImage4dataERPhS1_iRi=0x08d0f258 _ZN7CGColorC1Ei=0x08cf939e _ZN19CGGlobeRendererBase12draw3DCarsorEP13SGGlobeStylesiff=0x0931c4dc */
#include "CG2DOverlay.h"
#include "CG3DGLModel.h"
#include "CGFaceRenderer.h"
#include "CGTextureManager.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBlendFunc(unsigned source, unsigned target) __asm__("FUN_0804d084");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
extern "C" void glRotatef(float angle, float x, float y, float z) __asm__("FUN_08049590");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glDepthMask(unsigned char isWritten) __asm__("FUN_0804a064");
extern "C" void glDepthFunc(unsigned function) __asm__("FUN_0804bdd0");
extern "C" void glColorMask(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) __asm__("FUN_0804a1b4");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceRender3DCarsor __asm__("d_09d8a594");
extern const char fileCGRenderer[] __asm__("s_09a0d9b8");
extern const char textBitmapSize[] __asm__("s_09a0d9d4");

enum {
    GL_LEQUAL = 0x203,
    GL_GEQUAL = 0x206,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_CULL_FACE = 0xb44,
    GL_LIGHTING = 0xb50,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_SPECULAR = 0x1202,
    GL_POSITION = 0x1203,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LIGHT0 = 0x4000,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

enum { Rgba4444 = 11 };

struct SGFixed {
    short integer() const { return m_value >> 16; }

    int m_value;
};

struct SGLightColor {
    unsigned red() const { return m_value >> 16 & 0xff; }
    unsigned green() const { return m_value >> 8 & 0xff; }
    unsigned blue() const { return m_value & 0xff; }
    unsigned alpha() const { return m_value >> 24; }

    unsigned m_value;
};

struct SGCarsorLight {
    SGFixed m_position[4];
    SGLightColor m_ambient;
    SGLightColor m_diffuse;
    SGLightColor m_specular;
    int m_shadowColor;
};

static inline void setColor(SGLightVector &values, const SGLightColor &color)
{
    values.m_values[0] = color.red() / 255.0f;
    values.m_values[1] = color.green() / 255.0f;
    values.m_values[2] = color.blue() / 255.0f;
    values.m_values[3] = color.alpha() / 255.0f;
}

void CGGlobeRendererBase::draw3DCarsor(SGGlobeStyles *const styles, int isBitmapDrawn, float distance, float depth)
{
    CHBTrace trace(&traceRender3DCarsor);
    CG3DGLModel *model = styles->m_style->carsorModel().m_model;
    CScreenPoint position = styles->carPosition();
    const double *matrix = styles->m_camera.viewMatrix();
    float scale = 1.0 / sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    if (!model) {
        if (isBitmapDrawn) {
            CScreenPoint anchor(0, 0);
            CGImage *image = styles->m_style->carsorIcon(0, anchor);
            if (styles->m_hasCarsor) {
                bool isReady = m_textures && image;
                if (isReady) {
                    if (image->id() != m_carsorImage) {
                        m_carsorImage = image->id();
                        if (m_carsorFace) {
                            m_textures->release(m_texture);
                            delete m_carsorFace;
                            m_carsorFace = 0;
                        }
                    }
                    if (!m_carsorFace) {
                        SGTextureSize size(image->width(), image->height());
                        trace.info(textBitmapSize, image->width(), image->height());
                        if (allocateTexture(size, m_texture)) {
                            unsigned char *pixels = 0;
                            unsigned char *alpha = 0;
                            int alignment = image->width() & 1 ? 2 : 4;
                            int isOwned;
                            image->data(pixels, alpha, Rgba4444, isOwned);
                            if (alpha) {
                                hbAssertFailed(537, fileCGRenderer);
                                delete[] alpha;
                            }
                            if (m_textures->update(m_texture, pixels, size, SGTexturePosition(), alignment)) {
                                m_carsorFace = new CGTexturedFace((int)&m_texture, styles->m_camera.pixelSize(), 0, 0, 0, 0, 1, 6.0f, 0);
                            }
                            if (isOwned && pixels)
                                delete[] pixels;
                        }
                    }
                    if (m_carsorFace) {
                        m_carsorFace->setAnchor(-anchor.x(), -anchor.y());
                        m_carsorFace->setPosition(position.x(), position.y(), depth);
                        int angle = styles->m_direction + 180;
                        m_carsorFace->m_scale = scale;
                        glEnable(GL_TEXTURE_2D);
                        glEnable(GL_BLEND);
                        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
                        setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
                        glPushMatrix();
                        m_carsorFace->draw(m_textures, angle, 0, 0);
                        glPopMatrix();
                        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                        glDisable(GL_TEXTURE_2D);
                        glDisable(GL_BLEND);
                    }
                }
            }
        } else {
            drawCarsor(styles);
        }
    } else {
        begin3DCarsor(styles->m_style);
        const SGCarsorLight *light = styles->m_style->carsorModel().m_light;
        if (light) {
            SGLightVector place;
            place.m_values[0] = light->m_position[0].integer();
            place.m_values[1] = light->m_position[1].integer();
            place.m_values[2] = light->m_position[2].integer();
            place.m_values[3] = light->m_position[3].integer();
            SGLightVector ambient;
            setColor(ambient, light->m_ambient);
            SGLightVector diffuse;
            setColor(diffuse, light->m_diffuse);
            SGLightVector specular;
            setColor(specular, light->m_specular);
            glLightfv(GL_LIGHT0, GL_AMBIENT, ambient.m_values);
            glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse.m_values);
            glLightfv(GL_LIGHT0, GL_SPECULAR, specular.m_values);
            glLightfv(GL_LIGHT0, GL_POSITION, place.m_values);
            glEnable(GL_LIGHT0);
        }
        glPushMatrix();
        glTranslatef(position.x(), position.y(), depth);
        glRotatef(styles->m_direction + 180, 0, 0, 1.0f);
        glScalef(scale, scale, scale);
        if (light && light->m_shadowColor) {
            int heading = styles->m_direction;
            SGModelVector direction;
            double angle = heading * 3.14159265358979323846 / 180.0;
            direction.m_x = -_Sin(angle, 1) * light->m_position[0].integer();
            direction.m_y = -_Sin(angle, 0) * light->m_position[1].integer();
            direction.m_z = light->m_position[2].integer();
            model->drawShadow(direction, CGColor(light->m_shadowColor));
        }
        glTranslatef(0, 0, 0.1f);
        glDisable(GL_LIGHTING);
        glDepthMask(1);
        glDepthFunc(GL_GEQUAL);
        glColorMask(0, 0, 0, 0);
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        model->draw((CGVertexBufferManager *)m_816, 1);
        glColorMask(1, 1, 1, 1);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_LIGHTING);
        glDepthMask(1);
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        model->draw((CGVertexBufferManager *)m_816, 1);
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glPopMatrix();
        end3DCarsor();
    }
}
