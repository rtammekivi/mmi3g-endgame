/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _FSin=0x0804a10c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSkyRenderer.h"
#include "CGGMemTracker.h"
#include "CGMapStyleSky.h"
#include "CGMapView.h"

extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glTranslatef(float x, float y, float z) __asm__("FUN_0804cd58");
extern "C" void glRotatef(float angle, float x, float y, float z) __asm__("FUN_08049590");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

extern CGGMemTracker memTracker __asm__("d_09d0b444");
extern const char fileCGSkyRenderer[] __asm__("s_09a09eb0");
extern const char consumerSkyRenderer[] __asm__("s_09a09f14");

enum {
    GL_CULL_FACE = 0xb44,
    GL_FOG = 0xb60,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_COLOR_ARRAY = 0x8076,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

enum { SkyPlain = 1, SkyGlowing = 2 };
enum { StripVertexCount = 34 };

class CGSkyMemoryScope {
public:
    CGSkyMemoryScope(const char *consumer) { memTracker.pushConsumer(CHBString(consumer)); }
    ~CGSkyMemoryScope() { memTracker.popConsumer(); }
};

static inline double carOffsetX(const CGMapProjection *projection)
{
    return projection->carOffset().m_x;
}

void CGSkyRenderer::draw(CGMapStyleSky *sky, const CGMapProjection *projection, int mode, float heightScale, float bottom, const CGMapPosition &position,
    double depthScale, float radius, float angle)
{
    const SGMapStyleSky *style = sky->sky();
    const SGMapStyleSkyGlow *glow = sky->glow();
    int isVisible = glow && style;
    if (isVisible && style->m_colors) {
        glDisable(GL_FOG);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_CULL_FACE);
        glPushMatrix();
        float y = position.m_y;
        glTranslatef(position.m_x, y, 0);
        glRotatef(-(short)projection->camera().m_rotation, 0, 0, 1.0f);
        int steps = 17;
        float stepsPerTurn = 5760.0f;
        stepsPerTurn /= angle;
        int hasBase = 0;
        int count = style->m_colorCount;
        if (mode != SkyPlain)
            hasBase = 1;
        float turnRadius = radius / projection->range();
        float *textureCoords = 0;
        const CGSkyImage *image = reinterpret_cast<const CGSkyImage *>(sky->icon());
        int repeats = 0;
        int turnRepeats = 0;
        int textureHeight = 1;
        if (image) {
            if (count != 2)
                hbAssertFailed(106, fileCGSkyRenderer);
            textureCoords = new float[72];
            float length = 2 * radius * 3.14159265358979323846 * image->height() / image->width();
            float depth = (style->m_colors[count - 1].m_depth - style->m_colors[0].m_depth) / depthScale;
            repeats = (int)(length / depth + 0.5f);
            if (!repeats)
                repeats = 1;
            float turnLength = 2 * turnRadius * 3.14159265358979323846 * image->height() / image->width();
            turnRepeats = (int)(turnLength / depth + 0.5f);
            if (!turnRepeats)
                turnRepeats = 1;
            textureHeight = image->height();
        }
        int bandCount = count + hasBase;
        float *vertices = new float[bandCount * 36 * 3];
        float *colors = new float[bandCount * 36 * 4];
        glColor4f(0, 0, 1.0f, 1.0f);
        glEnableClientState(GL_COLOR_ARRAY);
        int i;
        int offset = (int)(steps * (carOffsetX(projection) / projection->viewport().extent().x()));
        for (i = 0; i < steps; i++) {
            float turn = (i - offset) / stepsPerTurn;
            float direction = 2 * turn * 3.14159265358979323846;
            vertices[i * 6] = _FSin(direction, 0) * radius;
            vertices[i * 6 + 1] = _FSin(direction, 1) * radius;
            vertices[i * 6 + 2] = (radius + 5000.0f) / heightScale;
            colors[i * 8] = style->m_colors[count - 1].red() / 255.0f;
            colors[i * 8 + 1] = style->m_colors[count - 1].green() / 255.0f;
            colors[i * 8 + 2] = style->m_colors[count - 1].blue() / 255.0f;
            colors[i * 8 + 3] = 0.25f;
            vertices[i * 6 + 3] = vertices[i * 6];
            vertices[i * 6 + 4] = vertices[i * 6 + 1];
            vertices[i * 6 + 5] = bottom + style->m_colors[count - 1].m_depth / (heightScale * depthScale);
            colors[i * 8 + 4] = colors[i * 8];
            colors[i * 8 + 5] = colors[i * 8 + 1];
            colors[i * 8 + 6] = colors[i * 8 + 2];
            colors[i * 8 + 7] = colors[i * 8 + 3];
            if (textureCoords) {
                vertices[(steps + i) * 6] = vertices[i * 6];
                vertices[(steps + i) * 6 + 1] = vertices[i * 6 + 1];
                vertices[(steps + i) * 6 + 2] = bottom + style->m_colors[count - 1].m_depth / (heightScale * depthScale);
                textureCoords[i * 4] = turn * repeats + (short)projection->camera().m_rotation * turnRepeats / 360.0f;
                textureCoords[i * 4 + 1] = 0.0f + 0.5f / textureHeight;
                vertices[(steps + i) * 6 + 3] = vertices[i * 6];
                vertices[(steps + i) * 6 + 4] = vertices[i * 6 + 1];
                vertices[(steps + i) * 6 + 5] = bottom + style->m_colors[0].m_depth / (heightScale * depthScale);
                textureCoords[i * 4 + 2] = textureCoords[i * 4];
                textureCoords[i * 4 + 3] = 1.0f - 0.5f / textureHeight;
            } else {
                for (int j = count - 2; j >= 0; j--) {
                    int band = count - 1 - j;
                    vertices[(steps * band + i) * 6] = vertices[i * 6];
                    vertices[(steps * band + i) * 6 + 1] = vertices[i * 6 + 1];
                    vertices[(steps * band + i) * 6 + 2] = vertices[(steps * (band - 1) + i) * 6 + 5];
                    colors[(steps * band + i) * 8] = colors[(steps * (band - 1) + i) * 8 + 4];
                    colors[(steps * band + i) * 8 + 1] = colors[(steps * (band - 1) + i) * 8 + 5];
                    colors[(steps * band + i) * 8 + 2] = colors[(steps * (band - 1) + i) * 8 + 6];
                    colors[(steps * band + i) * 8 + 3] = colors[(steps * (band - 1) + i) * 8 + 7];
                    vertices[(steps * band + i) * 6 + 3] = vertices[i * 6];
                    vertices[(steps * band + i) * 6 + 4] = vertices[i * 6 + 1];
                    vertices[(steps * band + i) * 6 + 5] = bottom + style->m_colors[j].m_depth / (heightScale * depthScale);
                    colors[(steps * band + i) * 8 + 4] = style->m_colors[j].red() / 255.0f;
                    colors[(steps * band + i) * 8 + 5] = style->m_colors[j].green() / 255.0f;
                    colors[(steps * band + i) * 8 + 6] = style->m_colors[j].blue() / 255.0f;
                    colors[(steps * band + i) * 8 + 7] = 0.25f;
                }
            }
            if (hasBase == 1) {
                vertices[(steps * count + i) * 6] = vertices[i * 6];
                vertices[(steps * count + i) * 6 + 1] = vertices[i * 6 + 1];
                vertices[(steps * count + i) * 6 + 2] = bottom + style->m_colors[0].m_depth / (heightScale * depthScale);
                colors[(steps * count + i) * 8] = style->m_colors[0].red() / 255.0f;
                colors[(steps * count + i) * 8 + 1] = style->m_colors[0].green() / 255.0f;
                colors[(steps * count + i) * 8 + 2] = style->m_colors[0].blue() / 255.0f;
                colors[(steps * count + i) * 8 + 3] = 0.25f;
                vertices[(steps * count + i) * 6 + 3] = vertices[i * 6];
                vertices[(steps * count + i) * 6 + 4] = vertices[i * 6 + 1];
                vertices[(steps * count + i) * 6 + 5] = vertices[(steps * count + i) * 6 + 2] - 500.0 / (heightScale * depthScale);
                colors[(steps * count + i) * 8 + 4] = colors[(steps * count + i) * 8];
                colors[(steps * count + i) * 8 + 5] = colors[(steps * count + i) * 8 + 1];
                colors[(steps * count + i) * 8 + 6] = colors[(steps * count + i) * 8 + 2];
                colors[(steps * count + i) * 8 + 7] = colors[(steps * count + i) * 8 + 3];
            }
        }
        drawStrip(colors, vertices, StripVertexCount);
        int isTextured = image && textureCoords;
        if (isTextured) {
            if (image->m_id != m_imageId) {
                CGSkyMemoryScope scope(consumerSkyRenderer);
                releaseTexture();
                loadTexture(image);
                m_imageId = image->m_id;
            }
            glDisableClientState(GL_COLOR_ARRAY);
            glColor4f(1.0f, 0, 0, 0.25f);
            glBindTexture(GL_TEXTURE_2D, m_texture);
            glEnable(GL_TEXTURE_2D);
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            drawTexturedStrip(textureCoords, &vertices[steps * 6], StripVertexCount);
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
            glDisable(GL_TEXTURE_2D);
            glEnableClientState(GL_COLOR_ARRAY);
        } else {
            for (int band = 1; band < count; band++)
                drawStrip(&colors[steps * band * 8], &vertices[steps * band * 6], StripVertexCount);
        }
        if (hasBase == 1) {
            drawStrip(&colors[steps * count * 8], &vertices[steps * count * 6], StripVertexCount);
            if (mode == SkyGlowing) {
                glEnable(GL_BLEND);
                float step = (1.0f - glow->m_scale) / projection->range();
                float scale = 1.0f - step;
                for (i = 1; i < glow->m_count; i++) {
                    glScalef(scale, scale, 1.0f);
                    drawStrip(colors, vertices, StripVertexCount);
                    int isTextured = image && textureCoords;
                    if (isTextured) {
                        if (image->m_id != m_imageId) {
                            CGSkyMemoryScope scope(consumerSkyRenderer);
                            releaseTexture();
                            loadTexture(image);
                            m_imageId = image->m_id;
                        }
                        glDisableClientState(GL_COLOR_ARRAY);
                        glColor4f(1.0f, 0, 0, 0.25f);
                        glBindTexture(GL_TEXTURE_2D, m_texture);
                        glEnable(GL_TEXTURE_2D);
                        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
                        setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                        setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                        drawTexturedStrip(textureCoords, &vertices[steps * 6], StripVertexCount);
                        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                        glDisable(GL_TEXTURE_2D);
                        glEnableClientState(GL_COLOR_ARRAY);
                    } else {
                        for (int band = 1; band < count; band++)
                            drawStrip(&colors[steps * band * 8], &vertices[steps * band * 6], StripVertexCount);
                    }
                    drawStrip(&colors[steps * count * 8], &vertices[steps * count * 6], StripVertexCount);
                }
                glDisable(GL_BLEND);
            }
        }
        if (vertices)
            delete[] vertices;
        if (colors)
            delete[] colors;
        if (textureCoords)
            delete[] textureCoords;
        glDisableClientState(GL_COLOR_ARRAY);
        glPopMatrix();
    }
}
