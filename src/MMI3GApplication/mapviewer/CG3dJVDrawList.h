#ifndef CG3DJVDRAWLIST_H
#define CG3DJVDRAWLIST_H

#pragma interface

#include "CG3dGeometry.h"

class CG3dJVDrawList {
public:
    CG3dJVDrawList();
    void clear() __asm__("FUN_080c3dec");
    int addTriangle(const CG3dVertex *vertices, const void *material, unsigned short flags) __asm__("FUN_080c3e10");
    void draw(const void *style) __asm__("FUN_080c3f04");

private:
    enum { CoordinateAmount = 3, CornerAmount = 3, VertexAmount = 40, EntryAmount = 30, Triangles = 11 };

    struct CEntry {
        CEntry() : m_first(0), m_amount(0), m_mode(0), m_material(0), m_flags(0) {}

        unsigned char m_first;
        unsigned char m_amount;
        unsigned char m_mode;
        const void *m_material;
        unsigned short m_flags;
    };

    float m_coordinates[VertexAmount * CoordinateAmount];
    CEntry m_entries[EntryAmount];
    unsigned char m_vertexAmount;
    unsigned char m_entryAmount;
    signed char m_selected;
    unsigned char m_isDrawn;
};

#endif
