/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIP8SG3DTileEC1Ei=0x092f9210 _ZN7CHBListIP8SG3DTileED1Ev=0x092f5014 _ZN7CHBListIP8SG3DTileE6resizeEiRKS1_=0x092ffe3c _ZN13SG3DMeshIndexC1Ev=0x093523f0 _ZN7CHBListI13SG3DMeshIndexE6resizeEiRKS0_=0x09300868 _ZNK7CHBListI13SG3DMeshIndexEixEi=0x092fa7c4 _ZN18CG3DSortedMeshListC1Ei=0x092fa57c _ZN18CG3DSortedMeshListC1Eii=0x092fa628 _ZN18CG3DSortedMeshListD1Ev=0x092fa5a0 */
#include "CG3DRenderer.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" double tan(double value) __asm__("FUN_0804bd44");

extern const CHBTraceInfo traceTriangulateTerrain __asm__("d_09d8a04c");

template <> CG3DTilePointers::CHBList(int capacity);
template <> CG3DTilePointers::~CHBList();
template <> void CHBList<SG3DMeshIndex>::resize(int count, const SG3DMeshIndex &value);
template <> void CG3DTilePointers::resize(int count, SG3DTile *const &value);

struct CG3DCompareMeshIndices {
};

class CG3DSortedMeshList : public CG3DMeshIndexList {
public:
    CG3DSortedMeshList(int allowsDuplicates);
    CG3DSortedMeshList(int allowsDuplicates, int capacity);
    ~CG3DSortedMeshList();
    void removeAll() { resize(0, SG3DMeshIndex()); }

private:
    int m_allowsDuplicates;
    CG3DCompareMeshIndices m_compare;
};

inline SG3DVertex SG3DVertex::operator+(const SG3DVertex &other) const
{
    return SG3DVertex(m_values[0] + other[0], m_values[1] + other[1], m_values[2] + other[2]);
}

inline SG3DVertex SG3DVertex::operator*(double factor) const
{
    return SG3DVertex(m_values[0] * factor, m_values[1] * factor, m_values[2] * factor);
}

inline void SG3DVertex::normalize()
{
    double length = sqrt(x() * x() + y() * y() + z() * z());
    for (unsigned i = 0; i < 3; i++)
        m_values[i] /= length;
    m_values[3] = 1;
}

static inline void setSize(SGGlobePosition &size, double height, double aspect)
{
    size.m_y = height;
    size.m_x = size.m_y * aspect;
}

inline void CG3DFrustum::setPerspective(double angle, double aspect, double nearPlane, double farPlane)
{
    m_near = nearPlane;
    m_far = farPlane;
    double slope = tan(angle * 0.017453292f * 0.5);
    setSize(m_nearSize, m_near * slope, aspect);
    setSize(m_farSize, m_far * slope, aspect);
}

inline void CG3DRenderer::updateFrustum(const CGGlobeCamera &camera)
{
    updateHeight(camera, cameraDistance(reinterpret_cast<const CG3DCamera &>(camera)));
    const double *matrix = camera.viewMatrix();
    double scale = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    float distance = m_mapScale + camera.farPlane() / scale;
    SGFacePosition view = camera.direction();
    SG3DVertex up(0, 0, 1);
    SG3DVertex direction(view.x(), view.y(), view.z(), 0);
    SGGlobePosition center = camera.pose().center();
    SG3DVertex ground(center.x(), center.y(), 0);
    SG3DVertex eye(center.x() - direction[0] * m_mapScale, center.y() - direction[1] * m_mapScale, m_height * heightScale() - direction[2] * m_mapScale);
    m_frustum.setPerspective(camera.angle(), (double)m_context.m_device->m_size.m_x / m_context.m_device->m_size.m_y, 1, distance);
    m_frustum.setScale(SG3DVertex(1, 1, 1));
    m_frustum.setView(eye, direction, up);
    SG3DVertex normal(direction);
    normal.m_values[2] = 0;
    normal.normalize();
    m_frustum.setDepthPlanes(normal, ground + normal * (camera.farPlane() / scale));
}

void CG3DRenderer::triangulateTerrain(const CGGlobeCamera &camera)
{
    CHBTrace trace(&traceTriangulateTerrain);
    SGGlobeVector position(camera.pose().center().x(), camera.pose().center().y());
    CG3DTilePointers tiles(m_grid.count());
    CG3DSortedMeshList indices(0);
    selectTiles(tiles, indices);
    CG3DSortedMeshList neighbours(0, tiles.count());
    if (m_terrain && m_meshSource) {
        m_isCoarse = 0;
        addNeighbours(indices, neighbours);
        selectMeshTiles(tiles, indices, neighbours);
        unsigned short levels = 0;
        if (m_terrain)
            m_terrain->levelCount(levels);
        int available = 0;
        if (m_styles)
            available = m_styles->m_style->m_terrainLevels & 0xffff;
        if (levels - available < m_level)
            m_isFlat = 1;
        else
            m_isFlat = 0;
    } else {
        m_isCoarse = 0;
        m_isFlat = 1;
    }
    doTriangulation(tiles, 0);
    updateFrustum(camera);
    if (!m_isCoarse && m_meshSource) {
        tiles.resize(0, 0);
        indices.removeAll();
        neighbours.removeAll();
        loadedTiles(indices);
        addNeighbours(indices, neighbours);
        indices.removeAll();
        checkDilation(tiles, indices, neighbours, m_frustum);
        while (indices.count()) {
            neighbours.removeAll();
            addNeighbours(indices, neighbours);
            selectMeshTiles(tiles, indices, neighbours);
            if (m_isCoarse)
                break;
            indices.removeAll();
            neighbours.removeAll();
            loadedTiles(indices);
            addNeighbours(indices, neighbours);
            indices.removeAll();
            checkDilation(tiles, indices, neighbours, m_frustum);
        }
        if (tiles.count())
            doTriangulation(tiles, 0);
    }
    if (m_terrain && m_meshSource) {
        neighbours.removeAll();
        loadedTiles(neighbours);
        unsigned short levels = 0;
        if (!m_terrain)
            hbAssertFailed(3255, fileCG3DRenderer);
        else
            m_terrain->levelCount(levels);
        indices.removeAll();
        for (int i = 0; i < neighbours.count(); i++) {
            SG3DMeshIndex index = const_cast<const CG3DSortedMeshList &>(neighbours)[i];
            index.coarsen(levels - 3);
            if (indices.find(index) == -1 && index.isValid())
                indices.insertSorted(index);
        }
        neighbours.removeAll();
        addNeighbours(indices, neighbours);
        if (neighbours.count()) {
            m_terrain->setLocked(1);
            int isFilled = fillArrays(neighbours);
            indices.removeAll();
            addNeighbours(neighbours, indices);
            if (indices.count())
                isFilled = fillArrays(indices) && isFilled;
            m_terrain->setLocked(0);
            if (!isFilled)
                m_terrain->reset();
        }
    }
    m_isStreamed = 0;
}
