#ifndef CTILEACCESSOR_H
#define CTILEACCESSOR_H

#pragma interface

#include "CGHydraInterface.h"
#include "CGnTrace.h"

struct STilePoint {
    int m_x;
    int m_y;
    int m_height;
    short m_12;
    unsigned short m_identifier;
};

struct STileRect {
    void clear() __asm__("FUN_092467c8");

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct STileBasicAttributes {
    enum { CodeType = 0, CodeClass = 1, CodeLevel = 2, CodeKind = 3 };

    void clearCodes()
    {
        m_codes[0] = 0;
        m_codes[1] = 0;
        m_codes[2] = 0;
        m_codes[3] = 0;
    }
    void setForm(int form) { m_18 = form; }
    void clear(int none)
    {
        m_8 = none;
        m_12 = none;
        m_16 = none;
        m_18 = none;
        m_19 = false;
        m_20 = none;
        m_22 = false;
        m_23 = false;
        m_24 = false;
        m_25 = false;
        m_26 = false;
        m_27 = false;
        m_28 = false;
        m_29 = -1;
        m_30 = false;
    }

    unsigned short m_codes[4];
    int m_8;
    int m_12;
    short m_16;
    signed char m_18;
    unsigned char m_19;
    short m_20;
    signed char m_22;
    bool m_23;
    unsigned char m_24;
    unsigned char m_25;
    unsigned char m_26;
    unsigned char m_27;
    unsigned char m_28;
    signed char m_29;
    bool m_30;
};

class IPointsReceiver {
public:
    virtual int addPoint(unsigned short index, int x, int y, short height);
    virtual int addPoint(unsigned short index, int x, int y, unsigned short flags);
    virtual int addPoint(unsigned short index, int x, int y, short height, unsigned short identifier) = 0;
};

class CPointArrayReceiver : public IPointsReceiver {
public:
    CPointArrayReceiver(unsigned short first, unsigned short size, STilePoint *points) __asm__("FUN_09246da8");
    virtual int addPoint(unsigned short index, int x, int y, short height);
    virtual int addPoint(unsigned short index, int x, int y, unsigned short flags);
    virtual int addPoint(unsigned short index, int x, int y, short height, unsigned short identifier);

    unsigned short m_first;
    unsigned short m_size;
    STilePoint *m_points;
};

class CTileAccessor {
public:
    CTileAccessor();
    virtual ~CTileAccessor();
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual unsigned getNumberOfElements() const;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual int getForm(unsigned elementIndex) const;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual bool getNamedElement(unsigned index, unsigned short &element, unsigned short &name,
                                 unsigned short *count) const = 0;
    virtual void slot25() = 0;
    virtual int getDisplayName(unsigned elementIndex, unsigned nameIndex, void *context, unsigned size, char *name,
                               unsigned short *type, bool *isLast) const;
    virtual void slot27() = 0;
    virtual void getBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const;
    virtual int getExtendedAttribute(unsigned elementIndex) const;
    virtual void getBoundings(unsigned elementIndex, STileRect &rect) const;
    virtual unsigned getNumberOfPoints(unsigned elementIndex) const;
    virtual unsigned getPoints(unsigned elementIndex, unsigned short first, unsigned step,
                               IPointsReceiver &receiver) const;
    virtual void slot33() = 0;
    virtual unsigned getTmcRanges(unsigned elementIndex) const;

    unsigned readPoints(unsigned elementIndex, unsigned short first, unsigned step, unsigned short size,
                              STilePoint *points) const;
};

#endif
