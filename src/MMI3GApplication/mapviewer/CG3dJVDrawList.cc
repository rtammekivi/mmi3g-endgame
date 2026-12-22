/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CG3dJVDrawListC1Ev=0x080c3d8c */
#include "CG3dJVDrawList.h"

CG3dJVDrawList::CG3dJVDrawList() : m_vertexAmount(0), m_entryAmount(0), m_selected(-1), m_isDrawn(0)
{
    m_entries[0].m_amount = 0;
    m_coordinates[0] = 0.0f;
}

int CG3dJVDrawList::addTriangle(const CG3dVertex *vertices, const void *material, unsigned short flags)
{
    int isAdded = 0;
    unsigned amount = CornerAmount;
    if (vertices != 0 && amount > 0 && m_entryAmount < EntryAmount && amount < VertexAmount - m_vertexAmount) {
        m_entries[m_entryAmount].m_first = m_vertexAmount;
        m_entries[m_entryAmount].m_amount = amount;
        m_entries[m_entryAmount].m_mode = Triangles;
        m_entries[m_entryAmount].m_material = material;
        m_entries[m_entryAmount].m_flags = flags;
        const int start = m_vertexAmount * CoordinateAmount;
        m_vertexAmount += amount;
        m_entryAmount++;
        for (unsigned short i = 0; i < amount; i++) {
            const int corner = i;
            *reinterpret_cast<CG3dVertex *>(&m_coordinates[start + corner * CoordinateAmount]) = vertices[corner];
        }
        isAdded = 1;
    }
    return isAdded;
}
