#ifndef CGSCENERYMATERIALINDEX_H
#define CGSCENERYMATERIALINDEX_H

#pragma interface

#include "CGSceneryGeometry.h"

struct CGSceneryMaterialIndex {
    CGSceneryMaterialIndex();
    ~CGSceneryMaterialIndex();
    const CGSceneryMaterialEntry &operator[](int index) const __asm__("FUN_0936c220");
    int find(const CGSceneryMaterialEntry &entry) const __asm__("FUN_0936d524");
    int insert(const CGSceneryMaterialEntry &entry) __asm__("FUN_0936e1e4");
    int indexOf(const CGSceneryMaterial &material) const { return find(CGSceneryMaterialEntry(material, 0)); }
    int insert(const CGSceneryMaterial &material, const int &mesh) { return insert(CGSceneryMaterialEntry(material, mesh)); }
    int count() const { return m_count; }

    int m_count;
    int m_4[18];
};

#endif
