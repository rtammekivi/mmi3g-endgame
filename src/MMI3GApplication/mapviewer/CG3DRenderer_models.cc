/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZNK7CHBListIiEixEi=0x080d3950 */
#include "CG3DRenderer.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");

extern int terrainOptions __asm__("d_09a5f67c");

enum {
    GL_CULL_FACE = 0xb44,
    GL_LIGHTING = 0xb50,
    GL_BLEND = 0xbe2,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_LIGHT0 = 0x4000
};

enum { HideModels = 0x800, ModelConfiguration = 3 };

template <> const int &CHBList<int>::operator[](int index) const;

class CGSceneryData {
public:
    int isEnabled() const __asm__("FUN_08d12a18");
};

struct SG3DScaleLevel {
    float m_scale;
    int m_level;
};

class CG3DScaleLevels {
public:
    int count() const { return m_count; }
    const SG3DScaleLevel &at(int index) const __asm__("FUN_08d37a70");

private:
    int m_count;
};

struct SG3DLighting : public SGGlobeLighting {
    const CG3DScaleLevels &modelScales() const { return m_modelScales; }

    int m_56[14];
    CG3DScaleLevels m_modelScales;
};

struct SG3DSceneryView {
    int m_0[3];
    CGSceneryData *m_scenery;
    int m_16[6];
    const SGGlobeStyle *m_style;
};

struct SG3DStyleView {
    const SG3DSceneryView &view() const { return reinterpret_cast<const SG3DSceneryView &>(m_styles->m_348[8]); }
    CGSceneryData *scenery() const { return view().m_scenery; }
    const SGGlobeStyle *style() const { return view().m_style; }

    int m_0[3];
    const SGGlobeStyles *m_styles;
};

struct SG3DResources {
    CGTextureManager *m_textures;
    CGGlobeTunnels *m_tunnels;
    int m_8[2];
    CGGlobeModels *m_models;
};

static inline int red(int color) { return color >> 16 & 0xff; }
static inline int green(int color) { return color >> 8 & 0xff; }
static inline int blue(int color) { return color & 0xff; }

static inline float largestScale(const CG3DScaleLevels &levels)
{
    float largest = 0;
    for (int i = 0; i < levels.count(); i++) {
        float scale = 1.0f / levels.at(i).m_scale;
        if (scale > largest)
            largest = scale;
    }
    return largest;
}

void CG3DRenderer::drawModels()
{
    if (!m_models)
        return;
    const SG3DStyleView &view = reinterpret_cast<const SG3DStyleView &>(m_656[11]);
    if (!view.m_styles || (terrainOptions & HideModels) > 0 || !view.scenery() || !view.scenery()->isEnabled())
        return;
    const SGGlobeStyle *style = view.style();
    float ratio = style->m_lightRatio / 255.0f;
    const SGGlobeLighting &lighting = style->m_lighting;
    SGLightVector ambient;
    ambient.m_values[3] = 1.0f;
    ambient.m_values[0] = red(lighting.m_ambientColor & 0xffffff) * ratio;
    ambient.m_values[1] = green(lighting.m_ambientColor & 0xffffff) * ratio;
    ambient.m_values[2] = blue(lighting.m_ambientColor & 0xffffff) * ratio;
    SGLightVector diffuse;
    diffuse.m_values[3] = 1.0f;
    diffuse.m_values[0] = red(lighting.m_diffuseColor & 0xffffff) * ratio;
    diffuse.m_values[1] = green(lighting.m_diffuseColor & 0xffffff) * ratio;
    diffuse.m_values[2] = blue(lighting.m_diffuseColor & 0xffffff) * ratio;
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse.m_values);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient.m_values);
    float largest = largestScale(static_cast<const SG3DLighting &>(view.style()->m_lighting).modelScales());
    const double *matrix = m_styles->m_camera.matrix();
    float length = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    if (largest > length) {
        SGGlobeContext &context = m_context;
        glPushMatrix();
        glEnable(GL_LIGHTING);
        int configuration = (*m_configurations)[ModelConfiguration];
        context.m_surface->setConfiguration(configuration);
        reinterpret_cast<SG3DResources &>(m_textures).m_models->draw(m_layers, SGGlobeLight(0.0072f, 1.0f / 90, 0.01f), SGGlobePoint(0, 0), m_mapScale / length, this);
        context.m_surface->resetConfiguration();
        glEnable(GL_CULL_FACE);
        reinterpret_cast<SG3DResources &>(m_textures).m_models->finish();
        glDisable(GL_LIGHTING);
        glDisable(GL_CULL_FACE);
        glDisable(GL_BLEND);
        glPopMatrix();
    }
}
