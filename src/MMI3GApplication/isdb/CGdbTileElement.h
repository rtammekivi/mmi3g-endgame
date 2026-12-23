#ifndef CGDBTILEELEMENT_H
#define CGDBTILEELEMENT_H

#include "CBlockIterator.h"
#include "CGdbRoutePartDescription.h"

#pragma interface

struct TGdbLineAttributes {
    TGdbLineAttributes();

    void set(unsigned value) __asm__("FUN_08cb3b54");

    unsigned m_category : 6;
    unsigned m_class : 3;
    unsigned m_direction : 2;
    unsigned m_bit11 : 1;
    unsigned m_bit12 : 1;
    unsigned m_bit13 : 1;
    unsigned m_bit14 : 1;
    unsigned m_geometry : 2;
    unsigned m_bits17 : 3;
    unsigned m_bits20 : 3;
    unsigned m_bit23 : 1;
    unsigned m_bit24 : 1;
    unsigned m_bits25 : 2;
    unsigned m_bits27 : 2;
    unsigned m_bit29 : 1;
    unsigned m_bit30 : 1;
    unsigned m_reserved : 1;
};

struct TGdbAreaAttributes {
    TGdbAreaAttributes();

    void set(unsigned value) __asm__("FUN_08cb3cb0");

    unsigned m_category : 6;
    unsigned m_bit6 : 1;
    unsigned m_bit7 : 1;
    unsigned m_bits8 : 12;
    unsigned m_reserved : 12;
};

class CGdbTileElementData {
public:
    const unsigned char *getHeader() const { return (const unsigned char *)&m_0; }
    const unsigned char *getBase() const { return getHeader() + m_headerSize; }
    const unsigned char *getElements() const { return getBase() + m_elementOffset; }
    const unsigned char *getTexts() const { return getBase() + m_textOffset; }
    const unsigned char *getNames() const { return getBase() + m_nameOffset; }

    unsigned short m_0;
    unsigned short m_headerSize;
    unsigned short m_elementOffset;
    unsigned short m_6;
    unsigned short m_nameOffset;
    unsigned short m_textOffset;
    int m_12[10];
};

class CGdbTileElementBag : public CHeapObject {
public:
    CGdbTileElementBag();
    virtual ~CGdbTileElementBag();

    int getPosition(const unsigned char *data) const
    {
        return data - m_data.getElements() + m_filePosition + (m_data.getElements() - m_data.getBase());
    }

    CGdbTileElementData m_data;
    int m_filePosition;
};

struct TGdbElementInfo {
    void setGeometry(int geometry) __asm__("FUN_08cb3d20");
    void setBounds(int left, int bottom, int right, int top) __asm__("FUN_08cb3d14");

    char m_form;
    char m_scale;
    char m_minimum;
    char m_maximum;
    short m_attribute;
    short m_index;
    short m_elementOffset;
    short m_pointOffset;
    short m_pointAmount;
    short m_name;
    int m_16;
    int m_type;
    int m_24;
    short m_geometry;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

class CGdbTileData;

class CGdbDirection {
public:
    CGdbDirection() {}
    ~CGdbDirection() {}

    short m_angle;
};

struct TGdbTileCorner {
    int isNull() const { return m_x == 0 && m_y == 0; }

    int m_x;
    int m_y;
};

struct TGdbTileBounds {
    int isNull() const { return m_lowerLeft.isNull() && m_upperRight.isNull(); }

    TGdbTileCorner m_lowerLeft;
    TGdbTileCorner m_upperRight;
};

class CGdbTileGeometry {
public:
    enum { TypeArea, TypeLine, TypeSymbol };

    CGdbTileGeometry();
    CGdbTileGeometry(const CGdbTileData *data);
    ~CGdbTileGeometry();
    void open(const CGdbTileElementData *data) __asm__("FUN_09253334");
    void openTile(const CGdbTileData *data) __asm__("FUN_09253334");
    void setElement(const TGdbBagElement *element) __asm__("FUN_09253294");
    int findNearestNode(int firstPoint, int lastPoint, int &x, int &y, CGdbDirection &direction, int &nodeIndex) __asm__("FUN_09251d10");
    int findPrecisePosition(int x, int y, int nodeIndex, int *preciseX, int *preciseY) __asm__("FUN_0925211c");
    void start() __asm__("FUN_09250f4c");
    void close() __asm__("FUN_09253418");
    void restart() __asm__("FUN_09250eac");
    int getNextPoint(int &x, int &y) __asm__("FUN_0925113c");
    void setPoints(int type, int offset, unsigned short pointAmount, int angleType, int hasEdges, int isFace)
        __asm__("FUN_092526f0");
    void calculateBounds() __asm__("FUN_09251be8");
    int getAverageAngle() const __asm__("FUN_092513b4");
    unsigned short getSize() const { return m_size; }
    bool isWithoutBounds() const { return m_bounds.isNull(); }

    int m_0[10];
    unsigned short m_pointAmount;
    int m_44[3];
    short m_56;
    unsigned short m_size;
    int m_60[5];
    TGdbTileBounds m_bounds;
    int m_pointIndex;
    int m_100[3];
    short m_112;
    short m_angle;
    int m_height;
    int m_width;
    int m_124[5];
};

class CGdbTilePointIterator {
public:
    CGdbTilePointIterator();

    void open(const unsigned char *data) __asm__("FUN_09252434");
    void setData(const unsigned char *data) __asm__("FUN_09252440");
    void readHeader() __asm__("FUN_09252288");
    int getSize() const __asm__("FUN_09252470");

    int m_0[47];
};

struct TGdbSymbolAttributes {
    void set(unsigned value) __asm__("FUN_08caab44");

    int m_value;
};

class CGdbTileElementIterator : public CBlockIterator {
public:
    CGdbTileElementIterator(const CGdbElementBagPointer &bag);

    void initialize() __asm__("FUN_08cb3e70");
    int isValid() const __asm__("FUN_08cb3d26");
    int getElementOffset() const __asm__("FUN_08cb3d40");
    int getInfo(TGdbElementInfo &info) const __asm__("FUN_08cb3d8c");
    int readSymbol() __asm__("FUN_08cb3f28");
    int next() __asm__("FUN_08cb3f90");

    unsigned char m_form;
    char m_scale;
    char m_minimum;
    char m_maximum;
    short m_attribute;
    int m_name;
    int m_type;
    int m_24;
    TGdbLineAttributes m_lineAttributes;
    TGdbAreaAttributes m_areaAttributes;
    TGdbSymbolAttributes m_symbolAttributes;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    int m_index;
    int m_dataOffset;
    int m_geometryType;
    int m_pointAmount;
    int m_x;
    int m_y;
    int m_angle;
    unsigned char m_width;
    unsigned char m_height;
    CGdbElementBagPointer m_bag;
    int m_remaining;
    const unsigned char *m_elementStart;
    const unsigned char *m_pointStart;
    int m_104[128];
    CGdbTileGeometry m_geometry;
    CGdbTilePointIterator m_points;
    short m_lastForm;
    int m_lastName;
    int m_lastType;
    int m_960;
};

#endif
