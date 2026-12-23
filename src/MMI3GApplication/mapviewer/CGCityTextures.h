#ifndef CGCITYTEXTURES_H
#define CGCITYTEXTURES_H

#include "CGSceneryGeometry.h"

class CGCityTextures {
public:
    int isUpdateNeeded() const __asm__("FUN_09367bfc");
    int bind(const CGSceneryTextureId &texture, const int *layout) __asm__("FUN_0936929c");

private:
    int m_0[56];
};

#endif
