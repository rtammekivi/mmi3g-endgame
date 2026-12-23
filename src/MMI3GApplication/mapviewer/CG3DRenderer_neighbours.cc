/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK7CHBListI13SG3DMeshIndexEixEi=0x092fa7c4 _ZN13SG3DMeshIndexC1Ev=0x093523f0 */
#include "CG3DRenderer.h"

struct SG3DNeighbour {
    SG3DNeighbour(int x, int y) : m_x(x), m_y(y) {}
    ~SG3DNeighbour() {}

    int m_x;
    int m_y;
};

void CG3DRenderer::addNeighbours(const CG3DMeshIndexList &indices, CG3DMeshIndexList &neighbours) const
{
    SG3DNeighbour offsets[] = {SG3DNeighbour(1, 1), SG3DNeighbour(0, 1), SG3DNeighbour(-1, 1), SG3DNeighbour(-1, 0), SG3DNeighbour(-1, -1), SG3DNeighbour(0, -1), SG3DNeighbour(1, -1), SG3DNeighbour(1, 0)};
    int i;
    for (i = 0; i < indices.count(); i++) {
        const SG3DMeshIndex &index = indices[i];
        SG3DMeshIndex neighbour;
        neighbour.m_level = index.m_level;
        for (int j = 0; j < 8; j++) {
            neighbour.m_cell = SG3DPoint(index.m_cell.m_x + offsets[j].m_x, index.m_cell.m_y + offsets[j].m_y);
            if (neighbours.find(neighbour) == -1 && neighbour.isValid())
                neighbours.insertSorted(neighbour);
        }
    }
    for (i = 0; i < indices.count(); i++) {
        const SG3DMeshIndex &index = indices[i];
        if (neighbours.find(index) != -1)
            neighbours.remove(index);
    }
}
