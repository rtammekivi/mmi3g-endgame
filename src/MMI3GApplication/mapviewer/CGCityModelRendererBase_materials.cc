/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN11CHBMapEntryIj20CGCityMaterialColorsEC1ERKjRKS0_=0x09363074 _ZGVZ17highlightMaterialvE8material=0x09d8c3d4 _ZZ17highlightMaterialvE8material=0x09d8c3dc _ZN11CHBMapEntryIj20CGCityMaterialColorsED1Ev=0x0936309a _ZN20CGCityMaterialColorsC1ERK11CGCityColorS2_=0x0936b118 _ZN20CGCityMaterialColorsC1Ev=0x0936b0c0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 */
extern "C" void *memset(void *to, int value, unsigned size);
#include "CHBTrace.h"
#include "CGCityModelRendererBase.h"

enum {
    GL_FRONT_AND_BACK = 0x0408,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_SPECULAR = 0x1202,
    GL_SHININESS = 0x1601,
};

extern "C" void glMaterialfv(unsigned face, unsigned name, const float *values) __asm__("FUN_0804c86c");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");

extern const CHBTraceInfo traceSetMaterial __asm__("d_09d8c38c");
extern const CHBTraceInfo traceSetLandUseMaterial __asm__("d_09d8c380");
extern const char textSetMaterial[] __asm__("s_09a17830");
extern const char textLandUse[] __asm__("s_09a17b04");

struct CGCityMaterialValues {
    CGCityMaterialValues() { memset(this, 0, sizeof(*this)); }

    void set(const CGCityColor &color, float alpha)
    {
        m_red = (color.rgb() >> 16 & 0xff) / 255.0f;
        m_green = (color.rgb() >> 8 & 0xff) / 255.0f;
        m_blue = (color.rgb() & 0xff) / 255.0f;
        m_alpha = color.transparency() / 255.0f * alpha;
    }

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

void CGCityModelRendererBase::setMaterial(const CGCityMaterialColors &material, float alpha)
{
    CHBTrace trace(&traceSetMaterial);
    if (m_material.compare(material) != 0 || m_alpha != alpha) {
        trace.info(textSetMaterial, alpha, material.isInvisible() ^ 1, material.ambient().rgb(),
                   material.ambient().transparency(), material.diffuse().rgb(), material.diffuse().transparency(),
                   material.specular().rgb(), material.specular().transparency(), material.m_shininess);
        CGCityMaterialValues ambient;
        ambient.set(material.ambient(), alpha);
        CGCityMaterialValues specular;
        specular.set(material.specular(), alpha);
        CGCityMaterialValues diffuse;
        diffuse.set(material.diffuse(), alpha);
        float shininess = material.m_shininess;
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, &ambient.m_red);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, &specular.m_red);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, &diffuse.m_red);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, &shininess);
        glColor4f(diffuse.m_red, diffuse.m_green, diffuse.m_blue, diffuse.m_alpha);
        m_alpha = alpha;
        m_material = material;
    }
}

static inline const CGCityMaterialColors &highlightMaterial()
{
    static CGCityMaterialColors material(0xffffffff, 0xffffffff);
    return material;
}

void CGCityModelRendererBase::setMaterial(const CGCityMaterialColors &material, int isHighlighted, float alpha)
{
    const CGCityMaterialColors &highlight = highlightMaterial();
    setMaterial(isHighlighted ? highlight : material.isInvisible() ? m_defaultMaterial : material, alpha);
}

const CGCityMaterialColors &CGCityModelRendererBase::landUseMaterial(unsigned type) const
{
    int index = m_landUseMaterials.find(CGCityLandUseMaterial(type, CGCityMaterialColors()));
    return index >= 0 ? m_landUseMaterials[index].value() : m_defaultLandUseMaterial;
}

void CGCityModelRendererBase::setLandUseMaterial(const CGCityMaterialColors &material, unsigned type)
{
    CHBTrace trace(&traceSetLandUseMaterial);
    trace.info(textLandUse, type);
    setMaterial(material.isInvisible() ? landUseMaterial(type) : material, 1.0f);
}

template CGCityLandUseMaterial::CHBMapEntry(const unsigned &key, const CGCityMaterialColors &value);

void CGCityModelRendererBase::resetState()
{
    memset(&m_texture, 0, sizeof(m_texture));
    m_material = CGCityMaterialColors();
    m_alpha = 0;
    m_isTextureActive = 0;
}
