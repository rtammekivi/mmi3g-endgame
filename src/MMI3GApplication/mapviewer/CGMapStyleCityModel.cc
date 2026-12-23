/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN19CGMapStyleCityModelC1EP17CGMapStyleContext=0x092746c4 _ZN14CMapScaleRangeC1ERKfS1_=0x0855793c _ZN14CMapScaleRangeD1Ev=0x08557954 _ZN16CGMapScaleValuesC1Ev=0x081231d0 _ZN17CGMapDetailLevelsC1Ev=0x092746ac _ZN18CGMapLandUseColorsC1Ev=0x092745b8 _ZN16CGMapDetailLevelC1Ev=0x092745d0 _ZN16CGMapDetailLevelD1Ev=0x09274366 _ZN17CGMapLandUseColorC1Ev=0x09274528 _ZN17CGMapLandUseColorD1Ev=0x092743a6 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4blobERK14CGMapStylePathP14CGMapStyleBlob=0x08d1d1fe _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGMapStyleCityModel.h"

extern const CHBTraceInfo cityModelTraceInfo __asm__("d_09d85784");
extern const char cityModelAttributesName[] __asm__("s_099fc8ec");
extern const char cityModelLightName[] __asm__("s_099fc8fc");
extern const char cityModelDetailName[] __asm__("s_099fc90c");
extern const char cityModelLandUseName[] __asm__("s_099fc91c");

static inline float fixedToFloat(int value)
{
    return (float)value * (1.0f / 65536.0f);
}

static inline float fixedToFloat(unsigned value)
{
    return (float)value * (1.0f / 65536.0f);
}

static inline int isSet(const int &value)
{
    return value;
}

CGMapStyleCityModel::CGMapStyleCityModel(CGMapStyleContext *context)
    : m_context(context), m_attributes(0), m_light(0), m_details(0), m_landUses(0), m_range(0.0f, 0.0f), m_height(0.0f), m_44(0.0f),
      m_56(0.0f), m_108(0.0f)
{
}

void CGMapStyleCityModel::update(int isStyleChanged, int isForced)
{
    CHBTrace trace(&cityModelTraceInfo);
    if (isStyleChanged || isSet(isForced)) {
        m_context->m_path.set(cityModelAttributesName, 6);
        const SGMapCityModelAttributes *attributes = m_attributes;
        m_attributes = 0;
        if (m_context->m_properties.cityModelAttributes(m_context->m_path, &m_attributes) == 1 && m_attributes && attributes != m_attributes) {
            m_range.set(fixedToFloat(m_attributes->m_from), fixedToFloat(m_attributes->m_to));
            m_height = fixedToFloat(m_attributes->m_height);
            float nearScale = (float)m_attributes->m_nearScale;
            float farScale = (float)m_attributes->m_farScale;
            m_scales.resize(0);
            m_scales.resize(3, nearScale);
            m_scales.resize(6, farScale);
            m_scales[0] = farScale;
            m_32 = CGMapOpaqueColor(m_attributes->m_colors[0]);
            m_36 = CGMapOpaqueColor(m_attributes->m_colors[1]);
            m_40 = CGMapOpaqueColor(m_attributes->m_colors[2]);
            m_44 = fixedToFloat(m_attributes->m_32);
            m_56 = fixedToFloat(m_attributes->m_36);
            m_60 = CGMapOpaqueColor(m_attributes->m_40);
            m_108 = fixedToFloat(m_attributes->m_44);
        }

        m_context->m_path.set(cityModelLightName, 6);
        const SGMapCityModelLight *light = m_light;
        m_light = 0;
        if (m_context->m_properties.cityModelLight(m_context->m_path, &m_light) == 1 && m_light && light != m_light) {
            m_ambient = CGMapOpaqueColor(m_light->m_ambient);
            m_diffuse = CGMapOpaqueColor(m_light->m_diffuse);
        } else {
            m_ambient = CGMapOpaqueColor(0x333333);
            m_diffuse = CGMapOpaqueColor(0xcccccc);
        }

        const SGMapCityModelDetail *details = m_details;
        m_details = 0;
        m_context->m_path.set(cityModelDetailName, 6);
        CGMapStyleBlob blob;
        if (m_context->m_properties.blob(m_context->m_path, &blob)) {
            unsigned count = m_context->m_properties.cityModelDetails(m_context->m_path, &m_details);
            if (count && m_details && m_details->m_scale < 1000) {
                if (details != m_details || isForced) {
                    m_detailLevels.clear();
                    for (unsigned i = 0; i < count; i++) {
                        if (m_context->m_scale <= m_details[i].m_scale)
                            m_detailLevels.insert(fixedToFloat(m_details[i].m_distance), m_details[i].m_level);
                    }
                }
            } else {
                for (unsigned i = 0; i + 1 < blob.m_size; i += 2)
                    m_detailLevels.add(fixedToFloat(blob.m_data[i]), blob.m_data[i + 1]);
            }
        } else {
            m_detailLevels.clear();
        }

        const SGMapCityModelLandUse *landUses = m_landUses;
        m_landUses = 0;
        m_context->m_path.set(cityModelLandUseName, 6);
        unsigned count = m_context->m_properties.cityModelLandUses(m_context->m_path, &m_landUses);
        if (count && m_landUses) {
            if (landUses != m_landUses) {
                m_landUseColors.clear();
                for (unsigned i = 0; i < count; i++)
                    m_landUseColors.insert(m_landUses[i].m_type, CGMapOpaqueColor(m_landUses[i].m_color));
            }
        } else {
            m_landUseColors.clear();
        }
    }
}
