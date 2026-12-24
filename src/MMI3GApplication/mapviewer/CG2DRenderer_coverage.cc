/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 memcpy=0x08049910 memset=0x0804b7cc _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN14SGCoverageRectC1ERK11CScreenRect=0x08d0b6cc _ZN17SGCoveragePolygonC1ERK12SGGRPosition=0x093c5574 */
#include "CG2DRenderer.h"
#include "CGGRQuad.h"

extern "C" void *memset(void *data, int value, unsigned size);

struct SGPolygonVertex;

struct SGCoveragePolygon {
    SGCoveragePolygon(const SGGRPosition &position);

    float m_x;
    float m_y;
    SGCoveragePolygon *m_next;
};

struct SGCoverageRect {
    SGCoverageRect(const CScreenRect &area);
    SGGRPosition corner(unsigned corner) const __asm__("FUN_092cfd8c");

    SGGRPosition m_from;
    SGGRPosition m_to;
};

struct SGCornerOrder {
    int m_corners[4];
};

extern const SGCornerOrder cornerOrder __asm__("d_09a0cdf0");
extern const CScreenPoint nullScreenPoint __asm__("d_09a6c514");
void deletePolygon(SGCoveragePolygon *polygon) __asm__("FUN_093c566c");

struct SGCoverageTransform {
    SGCoverageTransform(const SGCoverageTransform &other)
    {
        memset(m_values, 0, sizeof m_values);
        *this = other;
    }
    SGCoverageTransform &operator=(const SGCoverageTransform &other)
    {
        m_values[0][0] = other.m_values[0][0];
        m_values[0][1] = other.m_values[0][1];
        m_values[0][2] = other.m_values[0][2];
        m_values[1][0] = other.m_values[1][0];
        m_values[1][1] = other.m_values[1][1];
        m_values[1][2] = other.m_values[1][2];
        return *this;
    }
    SGGRPosition operator*(const SGGRPosition &position) const __asm__("FUN_092cf3d8");

    double m_values[2][3];
};

unsigned CG2DRenderer::checkCoverage(const SGPolygonTile *const *tiles, unsigned count)
{
    const SGGlobeStyles *styles = m_styles;
    if (!styles)
        return 0;
    const SGCoverageRect &area = CScreenRect(nullScreenPoint, *(const CScreenSize *)&m_context.m_device->m_size);
    SGCoverageTransform transform(*(const SGCoverageTransform *)styles->m_camera.matrix());
    SGCoveragePolygon *polygon = 0;
    SGCoveragePolygon *previous = 0;
    for (int i = 0; i < 4; i++) {
        const SGCornerOrder corners = cornerOrder;
        SGGRPosition corner = area.corner(corners.m_corners[i]);
        SGGRPosition position = transform * corner;
        SGCoveragePolygon *vertex = new SGCoveragePolygon(position);
        if (!i)
            polygon = vertex;
        else
            vertex->m_next = previous;
        previous = vertex;
    }
    if (polygon)
        polygon->m_next = previous;
    int isAreaCovered = isCovered((const SGPolygonVertex *)polygon, tiles, count);
    if (polygon)
        deletePolygon(polygon);
    if (isAreaCovered)
        m_coverage |= Covered;
    return m_coverage;
}
