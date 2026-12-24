/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CHBMapEntryIj20CGCityMaterialColorsEC1Ev=0x0936485c _ZN11CHBMapEntryIj20CGCityMaterialColorsED1Ev=0x0936309a _ZN11CHBMapEntryIj20CGCityMaterialColorsEC1ERKjRKS0_=0x09363074 _ZN20CGCityMaterialColorsC1Ev=0x0936b0c0 */
#include "CGCityModelRendererBase.h"

extern template CGCityLandUseMaterial::CHBMapEntry(const unsigned &key, const CGCityMaterialColors &value);

void CGCityModelRendererBase::setStyle(const CGMapStyleCityModel *style)
{
    m_defaultMaterial.m_ambient = CGCityColor(style->ambient().value());
    m_defaultMaterial.m_diffuse = CGCityColor(style->diffuse().value());
    m_defaultMaterial.m_specular = CGCityColor(style->specular().value());
    m_defaultMaterial.m_shininess = (unsigned char)style->shininess();
    m_defaultLandUseMaterial.m_ambient = CGCityColor(style->landUseColor().value());
    m_defaultLandUseMaterial.m_diffuse = CGCityColor(style->landUseColor().value());
    m_defaultLandUseMaterial.setSpecular(CGCityColor(0xff000000), 0);
    const CGMapLandUseColors &colors = style->landUseColors();
    m_landUseMaterials.resize(0, CGCityLandUseMaterial());
    m_landUseMaterials.reserve(colors.count());
    for (int i = 0; i < colors.count(); i++) {
        const CGMapLandUseColor &color = colors[i];
        CGCityMaterialColors material;
        material.m_ambient.m_value = color.m_color.value();
        material.m_diffuse.m_value = color.m_color.value();
        material.setSpecular(CGCityColor(0xff000000), 0);
        m_landUseMaterials.insertSorted(CGCityLandUseMaterial(color.m_type, material));
    }
    m_style = style;
}
