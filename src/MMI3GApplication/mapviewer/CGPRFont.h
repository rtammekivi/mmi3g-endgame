#ifndef CGPRFONT_H
#define CGPRFONT_H

#pragma interface

#include "CGMapJVRenderer.h"

typedef unsigned char UInt8;
typedef unsigned short UInt16;

struct CGPRFDirection {
    CGPRFDirection(float x, float y) : m_x(x), m_y(y) {}
    explicit CGPRFDirection(const CScreenPoint &point) : m_x(point.m_x), m_y(point.m_y) {}
    CGPRFDirection(const CGPRFDirection &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGPRFDirection &operator=(const CGPRFDirection &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    CGPRFDirection &operator+=(const CGPRFDirection &other)
    {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }

    float m_x;
    float m_y;
};

struct CGPRFGlyph {
    CGPRFGlyph() : m_position(0, 0), m_size(0, 0), m_origin(0, 0), m_direction(0.0f, 0.0f), m_angle(0), m_quadrant(0), m_56(0) {}
    ~CGPRFGlyph() {}
    short width() const { return m_quadrant & 1 ? m_height : m_width; }
    short height() const { return m_quadrant & 1 ? m_width : m_height; }
    int left() const { return m_position.m_x; }
    int top() const { return m_position.m_y; }
    int right() const
    {
        int x = m_position.m_x;
        return x + width();
    }
    int bottom() const
    {
        int y = m_position.m_y;
        return y + height();
    }
    void getExtent(int &left, int &top, int &right, int &bottom) const __asm__("FUN_08cfeed4");

    CScreenPoint m_position;
    CScreenSize m_size;
    CScreenPoint m_origin;
    short m_width;
    short m_height;
    short m_advanceX;
    short m_advanceY;
    CGPRFDirection m_direction;
    const char *m_data;
    int m_angle;
    int m_48;
    UInt16 m_code;
    UInt8 m_quadrant;
    int m_56;
};

class CGPRFGlyphReader {
public:
    CGPRFGlyphReader(const CGPRFGlyph &glyph) : m_glyph(&glyph), m_data(glyph.m_data), m_isLow(0) {}
    void moveTo(int x, int y) __asm__("FUN_08cfe1d8");
    int getPixel() const __asm__("FUN_08cfe2d0");
    void advance() __asm__("FUN_08cfe2fc");

private:
    const CGPRFGlyph *m_glyph;
    const char *m_data;
    int m_isLow;
};

class CGPRFAngle {
public:
    CGPRFAngle(int degrees) : m_degrees(degrees) {}
    CGPRFAngle(const CGPRFAngle &other) : m_degrees(other.m_degrees) {}
    CGPRFAngle &operator=(const CGPRFAngle &other)
    {
        m_degrees = other.m_degrees;
        return *this;
    }
    CGPRFAngle &operator=(float degrees)
    {
        m_degrees = degrees;
        return *this;
    }
    CGPRFAngle &operator/=(const CGPRFAngle &divisor)
    {
        m_degrees /= divisor.m_degrees;
        return *this;
    }
    int round() const { return m_degrees < 0 ? static_cast<int>(m_degrees - 0.5) : static_cast<int>(m_degrees + 0.5); }

private:
    float m_degrees;
};

class CGPRFFloat {
public:
    CGPRFFloat(int value) : m_value(value) {}
    CGPRFFloat(float value) : m_value(value) {}
    CGPRFFloat(const CGPRFFloat &other) : m_value(other.m_value) {}
    CGPRFFloat &operator=(const CGPRFFloat &other)
    {
        m_value = other.m_value;
        return *this;
    }
    CGPRFFloat operator*(const CGPRFFloat &other) const { return CGPRFFloat(m_value * other.m_value); }
    CGPRFFloat operator+(const CGPRFFloat &other) const { return CGPRFFloat(m_value + other.m_value); }
    CGPRFFloat operator-(const CGPRFFloat &other) const { return CGPRFFloat(m_value - other.m_value); }
    CGPRFFloat operator-() const { return CGPRFFloat(-m_value); }
    int round() const { return m_value < 0 ? static_cast<int>(m_value - 0.5) : static_cast<int>(m_value + 0.5); }
    int toInt() const { return static_cast<int>(m_value); }
    float value() const { return m_value; }

private:
    float m_value;
};

class CGPRFont {
public:
    enum { FullCircle = 360, QuarterCircle = 90 };

    CGPRFont(const UInt8 *data, const UInt8 *codes, const char *name, UInt8 bitsPerPixel, int weight, int style, int version);
    virtual UInt16 getAngle(int angle) const __asm__("FUN_08cfe178");
    virtual ~CGPRFont();
    virtual int getRotation(int angle, UInt8 &quadrant) const __asm__("FUN_08cfebf0");

    UInt16 findGlyph(unsigned code) const __asm__("FUN_08cfe03c");
    bool overlaps(const CGPRFGlyph &first, const CGPRFGlyph &second, int isExact) const __asm__("FUN_08cfe374");
    bool placeGlyph(CGPRFGlyph &glyph) const __asm__("FUN_08cfe4f8");
    void getBaseline(unsigned code, CScreenPoint &baseline) const __asm__("FUN_08cfe670");
    int rotateGlyph(unsigned code, CGPRFGlyph &glyph, int angle, int rotation, int isDirectionWanted, int *advance) const __asm__("FUN_08cfe6f0");
    bool loadGlyph(CGPRFGlyph &glyph) const __asm__("FUN_08cfec84");
    bool createGlyph(unsigned code, CGPRFGlyph &glyph, int angle, int isDirectionWanted, int *advance, int isExact) const __asm__("FUN_08cfed3c");
    static bool areCrossing(const CGPRFGlyph &first, const CGPRFGlyph &second) __asm__("FUN_08cfef10");
    void getBounds(unsigned code, CScreenRect &bounds) const __asm__("FUN_08cff0bc");

    const char *name() const { return m_name; }
    UInt8 id() const { return m_id; }
    void setId(UInt8 id) { m_id = id; }
    int size() const { return m_size; }
    int weight() const { return m_weight; }
    int style() const { return m_style; }
    UInt8 rotationAmount() const { return m_rotationAmount; }
    UInt8 rotationStep() const { return m_rotationStep; }

private:
    UInt16 m_entryAmount;
    UInt16 m_6;
    UInt16 m_defaultGlyph;
    const UInt8 *m_entries;
    UInt16 m_firstCode;
    UInt16 m_lastCode;
    UInt16 *m_glyphIndexes;
    UInt16 m_size;
    UInt8 m_rotationAmount;
    UInt8 m_rotationStep;
    CGPRFAngle m_angleStep;
    int m_isRotated;
    CScreenRect m_bounds;
    const UInt8 **m_glyphs;
    UInt8 m_rotations[FullCircle];
    int m_weight;
    int m_style;
    UInt8 m_bitsPerPixel;
    char m_name[32];
    UInt8 m_id;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CGPRFShort {
    operator int() const { return (m_high << 8) | m_low; }

    signed char m_high;
    signed char m_low;
};

inline unsigned readGlyphOffset(const UInt8 *&data)
{
    unsigned value = *data++ << 24;
    value |= *data++ << 16;
    value |= *data++ << 8;
    value |= *data;
    return value;
}

#endif
