#ifndef CG25DRENDERER2_H
#define CG25DRENDERER2_H

#pragma interface

#include "CGGlobeRenderer.h"

struct SG25DTarget {
    int isOffscreen() const { return m_isOffscreen != 0; }
    int isValid() const { return isOffscreen() && m_size->m_x && m_size->m_y; }

    int m_0[7];
    int m_isOffscreen;
    SGGlobePoint *m_size;
};

class CG25DRenderer2 : public CGGlobeRendererBase, public CGGlobeListener {
public:
    void fromMap(SGGlobePoint &point) const __asm__("FUN_093078f4");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_0930785c");
    void transform(SGGlobePosition &position) const __asm__("FUN_09307624");
    void cleanupSurface() __asm__("FUN_09306f20");

private:
    int m_828[784];
    SG25DTarget m_target;
};

#endif
