#ifndef CGDBTILEELEMENTS_H
#define CGDBTILEELEMENTS_H

#pragma interface

#include "CGnTrace.h"

class CGdbElementType {
public:
    CGdbElementType(int value);

    unsigned m_value;
};

class CGdbTileElements;

struct SGdbTileElement {
    void clear() __asm__("FUN_0924f568");
    int left() const __asm__("FUN_08cb3d04");
    int bottom() const __asm__("FUN_08cb3d08");
    int right() const __asm__("FUN_08cb3d0c");
    int top() const __asm__("FUN_08cb3d10");
    unsigned getWayAttributes() const __asm__("FUN_0924f574");
    unsigned getAreaAttributes() const __asm__("FUN_0924f5d0");
    CGdbElementType getPointAttributes() const __asm__("FUN_0924f608");
    unsigned getClass() const __asm__("FUN_0924f634");
    const char *getText(const CGdbTileElements *elements) const __asm__("FUN_0924f6ec");
    const char *getName(const CGdbTileElements *elements, char &type) const __asm__("FUN_0924f710");
    char *copyName(const CGdbTileElements *elements, int language, char *name, int size, char &type) const
        __asm__("FUN_0924f74c");

    int hasRanges() const { return m_rangeOffset != -1; }
    unsigned getStringIndex() const { return static_cast<unsigned short>(m_nameIndex); }

    unsigned char m_type;
    unsigned char m_minimumScale;
    unsigned char m_maximumScale;
    unsigned char m_3;
    short m_order;
    short m_6;
    short m_8;
    short m_rangeOffset;
    unsigned short m_numberOfPoints;
    short m_nameIndex;
    unsigned char m_nameKind;
    signed char m_nameType;
    int m_attributes;
    int m_24[6];
};

enum { GdbArea = 0, GdbWay = 1, GdbPoint = 2 };

struct SGdbTileIndexEntry {
    unsigned short m_element;
    unsigned short m_text;
    unsigned short m_nameKind;
    unsigned char m_minimumScale;
    unsigned char m_maximumScale;
    unsigned char m_name;
    unsigned char m_9[3];
};

int compareNameParts(const char *first, const char *second) __asm__("FUN_0924f828");

class CGdbTileElements {
public:
    void clear(int isFilled) __asm__("FUN_0924fe60");
    const SGdbTileElement *getElement(unsigned index) const __asm__("FUN_0924b600");
    const SGdbTileIndexEntry *getIndexEntry(unsigned index) const __asm__("FUN_0924b688");
    const char *getString(unsigned index) const __asm__("FUN_0925043c");
    int compareNames(const SGdbTileElement *element, unsigned short name, const CGdbTileElements *otherElements,
                     const SGdbTileElement *otherElement, unsigned short otherName) const __asm__("FUN_0924f878");

    unsigned short getNamedElement(unsigned index) const
    {
        const char *elements = reinterpret_cast<const char *>(this) + m_nameOrderOffset;
        return reinterpret_cast<const unsigned short *>(elements)[index];
    }
    unsigned getNumberOfElements() const { return m_numberOfElements; }
    int getScale(unsigned index) const
    {
        return (m_scaleOffset && index <= 63) + 0
                   ? *reinterpret_cast<const int *>(m_scaleOffset + reinterpret_cast<const char *>(this) + index * 4)
                   : 0;
    }
    int getDefaultScale(unsigned index) const { return index <= 15 ? m_defaultScales[index] : 0; }
    int hasPoints() const { return m_numberOfPoints != 0; }
    int hasWays() const { return m_numberOfWays != 0; }
    int hasAreas() const { return m_numberOfAreas != 0; }

    int m_0;
    unsigned char m_version;
    unsigned char m_5;
    unsigned short m_numberOfElements;
    unsigned short m_numberOfNamedElements;
    unsigned short m_numberOfIndexEntries;
    unsigned short m_firstPoint;
    unsigned short m_firstWay;
    unsigned short m_firstArea;
    unsigned short m_firstRoad;
    unsigned short m_firstBridge;
    unsigned short m_pointIndex;
    unsigned short m_wayIndex;
    unsigned short m_areaIndex;
    unsigned short m_numberOfPoints;
    unsigned short m_numberOfWays;
    unsigned short m_numberOfAreas;
    unsigned short m_numberOfRoads;
    unsigned short m_numberOfBridges;
    unsigned short m_38;
    int m_40;
    int m_44;
    int m_48;
    unsigned short m_52;
    unsigned short m_54;
    unsigned short m_56;
    unsigned short m_58;
    int m_60[4];
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    unsigned short m_elementOffset;
    unsigned m_paintOrderOffset;
    int m_nameOrderOffset;
    int m_104[2];
    int m_indexOffset;
    int m_scaleOffset;
    int m_defaultScales[16];
};

#endif
