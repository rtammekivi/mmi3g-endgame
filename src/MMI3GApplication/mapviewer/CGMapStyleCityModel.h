#ifndef CGMAPSTYLECITYMODEL_H
#define CGMAPSTYLECITYMODEL_H

#pragma interface
#include "CGMapStyleContext.h"

struct SGMapCityModelAttributes {
    int m_from;
    int m_to;
    int m_height;
    int m_nearScale;
    int m_farScale;
    unsigned m_colors[3];
    int m_32;
    int m_36;
    unsigned m_40;
    unsigned m_44;
};

struct SGMapCityModelLight {
    unsigned m_ambient;
    unsigned m_diffuse;
};

struct SGMapCityModelDetail {
    unsigned m_scale;
    int m_distance;
    unsigned m_level;
};

struct SGMapCityModelLandUse {
    unsigned m_type;
    unsigned m_color;
};

class CMapScaleRange {
public:
    CMapScaleRange(const float &from, const float &to);
    ~CMapScaleRange();
    float from() const { return m_from; }
    float to() const { return m_to; }
    void set(const float &from, const float &to) { *this = CMapScaleRange(from, to); }
    CMapScaleRange &operator=(const CMapScaleRange &other) __asm__("FUN_09274330");

private:
    float m_from;
    float m_to;
};

class CGMapOpaqueColor {
public:
    CGMapOpaqueColor(unsigned rgb = 0) : m_value(rgb | 0xff000000) {}
    ~CGMapOpaqueColor() {}
    unsigned value() const { return m_value; }

private:
    unsigned m_value;
};

class CGMapScaleValues {
public:
    CGMapScaleValues();
    void resize(int count, const float &value = 0.0f) __asm__("FUN_0855f058");
    float &operator[](int index) __asm__("FUN_081139e0");
    const float &operator[](int index) const __asm__("FUN_08124e74");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    float *m_data;
    float m_default;
};

struct CGMapDetailLevel {
    CGMapDetailLevel();
    ~CGMapDetailLevel();

    float m_distance;
    unsigned m_level;
};

class CGMapDetailLevels {
public:
    CGMapDetailLevels();
    void clear() { resize(0, CGMapDetailLevel()); }
    void resize(int count, const CGMapDetailLevel &value) __asm__("FUN_09274aa8");
    void add(const float &distance, const unsigned &level) { insert(distance, level); }
    void insert(const float &distance, const unsigned &level) __asm__("FUN_09274c54");
    const CGMapDetailLevel &operator[](int index) const __asm__("FUN_08d37a70");
    int count() const { return m_count; }
    unsigned levelsAt(float distance) const
    {
        int i = m_count - 1;
        while (i >= 0 && (*this)[i].m_distance > distance)
            i--;
        unsigned level = 0;
        if (i >= 0)
            level = (*this)[i].m_level;
        return level;
    }

private:
    int m_count;
    int m_4[6];
};

struct CGMapLandUseColor {
    CGMapLandUseColor();
    ~CGMapLandUseColor();

    unsigned m_type;
    CGMapOpaqueColor m_color;
};

class CGMapLandUseColors {
public:
    CGMapLandUseColors();
    void clear() { resize(0, CGMapLandUseColor()); }
    void resize(int count, const CGMapLandUseColor &value) __asm__("FUN_092750b4");
    void insert(const unsigned &type, const CGMapOpaqueColor &color) __asm__("FUN_09274f84");
    int count() const { return m_count; }
    const CGMapLandUseColor &operator[](int index) const __asm__("FUN_092744b8");

private:
    int m_count;
    int m_4[6];
};

class CGMapStyleCityModel {
public:
    CGMapStyleCityModel(CGMapStyleContext *context);
    void update(int isStyleChanged, int isForced) __asm__("FUN_09275138");
    float from() const { return m_range.from(); }
    float to() const { return m_range.to(); }
    float height() const { return m_height; }
    const CGMapOpaqueColor &ambient() const { return m_32; }
    const CGMapOpaqueColor &diffuse() const { return m_36; }
    const CGMapOpaqueColor &specular() const { return m_40; }
    float shininess() const { return m_44; }
    const CGMapOpaqueColor &landUseColor() const { return m_60; }
    const CGMapLandUseColors &landUseColors() const { return m_landUseColors; }
    float landUseHeight() const { return m_56; }
    float scale(unsigned type) const { return type < (unsigned)m_scales.count() ? m_scales[type] : 1.0f; }
    const CGMapDetailLevels &detailLevels() const { return m_detailLevels; }

private:
    CGMapStyleContext *m_context;
    const SGMapCityModelAttributes *m_attributes;
    const SGMapCityModelLight *m_light;
    const SGMapCityModelDetail *m_details;
    const SGMapCityModelLandUse *m_landUses;
    CMapScaleRange m_range;
    float m_height;
    CGMapOpaqueColor m_32;
    CGMapOpaqueColor m_36;
    CGMapOpaqueColor m_40;
    float m_44;
    CGMapOpaqueColor m_ambient;
    CGMapOpaqueColor m_diffuse;
    float m_56;
    CGMapOpaqueColor m_60;
    CGMapLandUseColors m_landUseColors;
    CGMapScaleValues m_scales;
    float m_108;
    CGMapDetailLevels m_detailLevels;
};

#endif
