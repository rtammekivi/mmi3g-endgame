#ifndef CGCITYMATERIALCOLORS_H
#define CGCITYMATERIALCOLORS_H

#include "CHBSortedList.h"

struct CGCityColor {
    CGCityColor(unsigned value) : m_value(value) {}
    CGCityColor(const CGCityColor &other) : m_value(other.m_value) {}

    int rgb() const { return m_value & 0xffffff; }
    int transparency() const { return (int)m_value >> 24 & 0xff; }

    unsigned m_value;
};

struct CGCityMaterialColors {
    CGCityMaterialColors();
    CGCityMaterialColors(const CGCityColor &ambient, const CGCityColor &diffuse);

    CGCityMaterialColors &operator=(const CGCityMaterialColors &other)
    {
        m_ambient = other.m_ambient;
        m_diffuse = other.m_diffuse;
        m_specular = other.m_specular;
        m_shininess = other.m_shininess;
        return *this;
    }

    const CGCityColor &ambient() const { return m_ambient; }
    const CGCityColor &diffuse() const { return m_diffuse; }
    const CGCityColor &specular() const { return m_specular; }
    unsigned char shininess() const { return m_shininess; }

    void setSpecular(const CGCityColor &specular, unsigned char shininess)
    {
        m_specular = specular;
        m_shininess = shininess;
    }

    int isInvisible() const __asm__("FUN_0936b150");
    int compare(const CGCityMaterialColors &other) const __asm__("FUN_0936af00");

    CGCityColor m_ambient;
    CGCityColor m_diffuse;
    CGCityColor m_specular;
    unsigned char m_shininess;
};

typedef CHBMapEntry<unsigned, CGCityMaterialColors> CGCityLandUseMaterial;
template <> CGCityLandUseMaterial::CHBMapEntry();
template <> CGCityLandUseMaterial::~CHBMapEntry();

struct CGCityLandUseMaterials {
    CGCityLandUseMaterials();
    ~CGCityLandUseMaterials();
    void resize(int count, const CGCityLandUseMaterial &value) __asm__("FUN_093663bc");
    void reserve(int capacity) __asm__("FUN_093662ec");
    int insertSorted(const CGCityLandUseMaterial &entry) __asm__("FUN_09366a70");
    int find(const CGCityLandUseMaterial &entry) const __asm__("FUN_093665a8");
    const CGCityLandUseMaterial &operator[](int index) const __asm__("FUN_09364824");

    int m_0[10];
};

#endif
