#ifndef CG2DRENDERER_H
#define CG2DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CGGRImageInstance.h"

extern const char fileCG2DRenderer[] __asm__("s_09a0ccec");

class CG2DTransform {
public:
    void apply(SGGlobePosition &position) const __asm__("FUN_08d5999c");
    double x() const { return m_values[2]; }
    double y() const { return m_values[5]; }

private:
    double m_values[6];
};

struct SG2DSharedTiles {
    int m_0[254];
    int m_count;
};

class CG2DBuffer {
public:
    void invalidate() __asm__("FUN_09321180");
    void create(class CG2DRenderer *renderer, int isCleared) __asm__("FUN_09321198");

private:
    int m_0[9];
};

class CG2DRenderer : public CGGlobeRendererBase, public CGGlobeListener {
public:
    enum { SurfaceChange = 1, StyleChange, TileChange = 2068 };

    void fromMap(SGGlobePoint &point) const __asm__("FUN_09313c88");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_09313be4");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_09313b48");
    void toView(SGGlobePoint &point) const __asm__("FUN_0931320c");
    CScreenRect visibleArea() const __asm__("FUN_09313eb8");
    CGGRImageInstanceGroup *beginGroup(int kind) __asm__("FUN_09312b48");
    void endGroup() __asm__("FUN_0931310c");
    void drawGroup(CGGRImageInstanceGroup *group, const CScreenRect &area) __asm__("FUN_09312e70");
    void drawGroupShadows(CGGRImageInstanceGroup *group, const CScreenRect &area) __asm__("FUN_09312ed0");
    void createSurface() __asm__("FUN_09312cb8");
    int invalidate(unsigned changes) __asm__("FUN_09313270");

private:
    CScreenPoint viewOffset() const { return CScreenPoint((int)m_view.x(), (int)m_view.y()); }

    int m_828[12];
    CG2DTransform m_view;
    CG2DTransform m_inverse;
    int m_972[682];
    CGSurfaceQnx m_surface;
    int m_3852[17];
    int m_hasTiles;
    int m_3924[13];
    CGGRImageInstanceGroup *m_group;
    int m_3980[17];
    CG2DBuffer m_buffer;
    int m_groupCount;
};

#endif
