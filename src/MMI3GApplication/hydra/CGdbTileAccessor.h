#ifndef CGDBTILEACCESSOR_H
#define CGDBTILEACCESSOR_H

#pragma interface

#include "CGdbNameLanguage.h"
#include "CGdbTileElements.h"
#include "CGdbTmcRangeReader.h"
#include "CTileAccessor.h"

struct SGdbTileHeader {
    int isUnicode() const { return m_isUnicode != 0; }

    unsigned short m_0;
    unsigned short m_size;
    unsigned short m_dataSize;
    unsigned short m_sectionSize;
    char m_8[7];
    unsigned char m_isUnicode;
    char m_16;
    unsigned char m_shift;
    char m_18[18];
    int m_left;
    int m_bottom;
};

const char *sectionEnd(const SGdbTileHeader *header) __asm__("FUN_08caac34");

struct SGdbNamingItem {
    unsigned short m_element;
    unsigned short m_nameKind;
    unsigned m_size;
    int m_minimumScale;
    int m_maximumScale;
    char m_language[4];
    unsigned short m_count;
};

struct SGdbTmcRange {
    CGdbTmcLocation m_location;
    unsigned short m_first;
    unsigned short m_last;
};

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
    unsigned copyPoints(unsigned elementIndex, unsigned short first, int isRaw, IPointsReceiver &receiver) const
        __asm__("FUN_0924c164");
    unsigned readNumberOfNames(unsigned elementIndex) const __asm__("FUN_0924cbf4");

    void readBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const __asm__("FUN_0924bb64");
    bool readNamedElement(unsigned index, unsigned short &element, unsigned short &name, unsigned short *count) const
        __asm__("FUN_0924ca4c");

    unsigned short readTmcRanges(unsigned elementIndex, unsigned short first, unsigned short size,
                                 SGdbTmcRange *ranges) const __asm__("FUN_0924c774");
    unsigned readDisplayName(unsigned elementIndex, unsigned short nameIndex, SGdbNameOptions options, unsigned size,
                             char *name, unsigned short *type, char *language) const __asm__("FUN_0924ce10");
    bool readNamingItem(unsigned index, SGdbNameOptions options, unsigned size, char *name, SGdbNamingItem &item) const
        __asm__("FUN_0924d388");

    int m_4;
    const SGdbTileHeader *m_tile;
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
