/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .rodata=0x09a0a21c __fpscr_values=0x09a61230 memset=0x0804b7cc memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12SGLightColorC1Ei=0x08cf939e */
#include "CGGlobeRenderer.h"
#include "CG3DGLModel.h"
#include "CHBTrace.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glColorPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804c8c0");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
extern "C" void glRotatef(float angle, float x, float y, float z) __asm__("FUN_08049590");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");

extern const CHBTraceInfo traceDraw __asm__("d_09d89d34");

struct SGLightAxisColor {
    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

enum {
    GL_LINES = 1,
    GL_LINE_STRIP = 3,
    GL_LINE_SMOOTH = 0xb20,
    GL_FOG = 0xb60,
    GL_DEPTH_TEST = 0xb71,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_SPECULAR = 0x1202,
    GL_POSITION = 0x1203,
    GL_FLOAT = 0x1406,
    GL_LIGHT0 = 0x4000,
    GL_NORMAL_ARRAY = 0x8075,
    GL_COLOR_ARRAY = 0x8076
};

enum { CircleSegments = 16, AxisCount = 4 };

class SGLightColor : public CGColor {
public:
    SGLightColor(int color);
};

struct SGLightModelLighting {
    int m_x;
    int m_y;
    int m_z;
    int m_w;
    unsigned m_ambient;
    unsigned m_diffuse;
    unsigned m_specular;
    int m_shadow;
};

struct SGLightModel {
    int m_0[4];
    const SGLightModelLighting *m_lighting;
    int m_20;
    CG3DGLModel *m_model;
};

struct SGLightVertex {
    float m_values[3];
};

static inline int isMissing(const void *object) { return !object; }
static inline double perScale(double size, const double &scale) { return size / scale; }
static inline double sine(double angle) { return _Sin(angle, 0); }
static inline double cosine(double angle) { return _Sin(angle, 1); }
static inline double toRadians(double degrees) { return degrees * 3.14159265358979323846 / 180; }
static inline float toFloat(int fixed) { return fixed >> 16; }
static inline float red(unsigned color) { return (color >> 16 & 0xff) / 255.0f; }
static inline float green(unsigned color) { return (color >> 8 & 0xff) / 255.0f; }
static inline float blue(unsigned color) { return (color & 0xff) / 255.0f; }
static inline float alpha(unsigned color) { return (color >> 24) / 255.0f; }

static inline void setColor(SGLightVector &vector, const unsigned &color)
{
    vector.m_values[0] = red(color);
    vector.m_values[1] = green(color);
    vector.m_values[2] = blue(color);
    vector.m_values[3] = alpha(color);
}

void CGGlobeLight::draw(float, SGGlobeStyle *style, int buffers)
{
    CHBTrace trace(&traceDraw);
    const SGLightModel &light = reinterpret_cast<const SGLightModel &>(style->m_2184);
    CG3DGLModel *model = light.m_model;
    if (m_12 || isMissing(model)) {
        int i;
        int segments = CircleSegments;
        float length = perScale(300.0, m_scale);
        glDisable(GL_FOG);
        glDisable(GL_TEXTURE_2D);
        glDisableClientState(GL_NORMAL_ARRAY);
        float color[] = {0, 112 / 255.0f, 248 / 255.0f, 1.0f};
        glColor4f(color[0], color[1], color[2], color[3]);
        glDepthMask(0);
        glPushMatrix();
        glTranslatef(m_position.m_x, m_position.m_y, m_height);
        glRotatef(m_angle, 0, 0, 1.0f);
        SGLightVertex *vertices = new SGLightVertex[32];
        SGLightAxisColor *colors = new SGLightAxisColor[8];
        for (i = 0; i < AxisCount; i++) {
            colors[i * 2].m_red = color[0];
            colors[i * 2].m_green = color[1];
            colors[i * 2].m_blue = color[2];
            colors[i * 2].m_alpha = 0;
            colors[i * 2 + 1].m_red = color[0];
            colors[i * 2 + 1].m_green = color[1];
            colors[i * 2 + 1].m_blue = color[2];
            colors[i * 2 + 1].m_alpha = color[3];
        }
        float radius = m_radius / m_scale;
        for (i = 0; i < segments; i++) {
            double size = radius;
            double angle = i / 15.0f * 2 * 3.14159265358979323846;
            vertices[i].m_values[0] = sine(angle) * size;
            vertices[i].m_values[1] = cosine(angle) * size;
            vertices[i].m_values[2] = 5.0 / m_scale;
        }
        vertices[i].m_values[0] = length;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = radius;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = -length;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = -radius;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = length;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = radius;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = -length;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = -radius;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = radius;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = radius * 0.5f;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 0;
        i++;
        vertices[i].m_values[0] = -radius;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = radius * -0.5f;
        vertices[i].m_values[1] = 0;
        vertices[i].m_values[2] = 0;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = radius;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = radius * 0.5f;
        vertices[i].m_values[2] = 0;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = -radius;
        vertices[i].m_values[2] = 5.0 / m_scale;
        i++;
        vertices[i].m_values[0] = 0;
        vertices[i].m_values[1] = radius * -0.5f;
        vertices[i].m_values[2] = 0;
        i++;
        glEnable(GL_LINE_SMOOTH);
        glEnable(GL_BLEND);
        if (m_0)
            glDisable(GL_DEPTH_TEST);
        const SGLightVertex *axes = vertices + CircleSegments;
        glVertexPointer(3, GL_FLOAT, 0, axes + 8);
        glDrawArrays(GL_LINES, 0, 8);
        glVertexPointer(3, GL_FLOAT, 0, vertices);
        glDrawArrays(GL_LINE_STRIP, 0, CircleSegments);
        if (m_0)
            glEnable(GL_DEPTH_TEST);
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(4, GL_FLOAT, 0, colors);
        glVertexPointer(3, GL_FLOAT, 0, axes);
        glDrawArrays(GL_LINES, 0, 8);
        glDisableClientState(GL_COLOR_ARRAY);
        glDisable(GL_LINE_SMOOTH);
        glDisable(GL_BLEND);
        glDepthMask(1);
        if (m_0)
            glDisable(GL_DEPTH_TEST);
        delete[] vertices;
        delete[] colors;
        glPopMatrix();
    } else {
        const SGLightModelLighting *lighting = light.m_lighting;
        trace.info("light %p", lighting);
        glPushMatrix();
        glTranslatef(m_position.m_x, m_position.m_y, m_height);
        glRotatef(m_angle + 180.0f, 0, 0, 1.0f);
        float scale = 1.0 / m_scale;
        glScalef(scale, scale, scale);
        if (lighting) {
            SGLightVector position;
            position.m_values[0] = toFloat(lighting->m_x);
            position.m_values[1] = toFloat(lighting->m_y);
            position.m_values[2] = toFloat(lighting->m_z);
            position.m_values[3] = toFloat(lighting->m_w);
            SGLightVector ambient;
            setColor(ambient, lighting->m_ambient);
            SGLightVector diffuse;
            setColor(diffuse, lighting->m_diffuse);
            SGLightVector specular;
            setColor(specular, lighting->m_specular);
            glLightfv(GL_LIGHT0, GL_AMBIENT, ambient.m_values);
            glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse.m_values);
            glLightfv(GL_LIGHT0, GL_SPECULAR, specular.m_values);
            glLightfv(GL_LIGHT0, GL_POSITION, position.m_values);
            trace.info("position %4.2f %4.2f %4.2f %4.2f", position.m_values[0], position.m_values[1], position.m_values[2], position.m_values[3]);
            trace.info("ambientlight %4.2f %4.2f %4.2f %4.2f", ambient.m_values[0], ambient.m_values[1], ambient.m_values[2], ambient.m_values[3]);
            trace.info("diffuselight %4.2f %4.2f %4.2f %4.2f", diffuse.m_values[0], diffuse.m_values[1], diffuse.m_values[2], diffuse.m_values[3]);
            trace.info("specular %4.2f %4.2f %4.2f %4.2f", specular.m_values[0], specular.m_values[1], specular.m_values[2], specular.m_values[3]);
            glEnable(GL_LIGHT0);
            if (lighting->m_shadow) {
                trace.info("render shadow");
                float degrees = m_angle;
                SGModelVector direction;
                double angle = toRadians(degrees);
                direction.m_x = -cosine(angle) * (lighting->m_x >> 16);
                direction.m_y = -sine(angle) * (lighting->m_y >> 16);
                direction.m_z = lighting->m_z >> 16;
                model->drawShadow(direction, SGLightColor(lighting->m_shadow));
            }
        }
        model->draw((CGVertexBufferManager *)buffers, 1);
        glPopMatrix();
    }
}
