#ifndef CGDBTILEACCESSOR_H
#define CGDBTILEACCESSOR_H

#pragma interface

#include "CGdbTileElements.h"
#include "CTileAccessor.h"

enum { TileAreas = 1, TileWays = 2, TileElements = 3, TileRoads = 4, TileBridges = 5 };

class CGdbTileAccessor : public CTileAccessor {
public:
    CGdbTileAccessor(const void *tile, const CGdbTileElements *elements);
    unsigned readNumberOfLayerElements(int layer) const __asm__("FUN_0924b6f0");
    unsigned readFirstLayerElement(int layer) const __asm__("FUN_0924b784");
    int readLayerIndex(int layer) const __asm__("FUN_0924b84c");
    unsigned readFirstDrawnElement(int layer) const __asm__("FUN_0924b914");
    int readLastDrawnElement(int layer) const __asm__("FUN_0924b9a8");
    int readForm(unsigned elementIndex) const __asm__("FUN_0924ba50");
    unsigned readAttribute(unsigned elementIndex, int attribute) const __asm__("FUN_0924befc");
    void readBoundings(unsigned elementIndex, STileRect &rect) const __asm__("FUN_0924c00c");
    unsigned readNumberOfPoints(unsigned elementIndex) const __asm__("FUN_0924c0d0");
    unsigned readNumberOfNames(unsigned elementIndex) const __asm__("FUN_0924cbf4");

    void readBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const __asm__("FUN_0924bb64");
    bool readNamedElement(unsigned index, unsigned short &element, unsigned short &name, unsigned short *count) const
        __asm__("FUN_0924ca4c");

    int m_4;
    const void *m_tile;
    const CGdbTileElements *m_elements;
    unsigned short m_numberOfElements;
};

struct SGdbNameReference {
    const CGdbTileAccessor *m_accessor;
    unsigned short m_element;
    unsigned short m_name;
};

int compareNameReferences(const SGdbNameReference &first, const SGdbNameReference &second) __asm__("FUN_0924d644");

#endif
