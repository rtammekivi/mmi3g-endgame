#ifndef CGCOLOR_H
#define CGCOLOR_H

#pragma interface

typedef unsigned char UInt8;

class CGScaledColor;

class CGColor {
public:
    CGColor();
    explicit CGColor(int value);
    CGColor(UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha);
    void setComponents(UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha) __asm__("FUN_08cf93ae");
    void assign(UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha) { setComponents(red, green, blue, alpha); }
    UInt8 red() const { return m_red; }
    UInt8 green() const { return m_green; }
    UInt8 blue() const { return m_blue; }
    UInt8 alpha() const { return m_alpha; }
    void clear() __asm__("FUN_08cf92cc");
    UInt8 getComponent(float value) const __asm__("FUN_08cf92ec");
    void set(float red, float green, float blue, float alpha) __asm__("FUN_08cf9324");
    void select() const __asm__("FUN_08cf93d0");
    CGScaledColor scale(float factor) const __asm__("FUN_08cf9444");

    union {
        unsigned m_value;
        struct {
            UInt8 m_blue;
            UInt8 m_green;
            UInt8 m_red;
            UInt8 m_alpha;
        };
    };
};

class CGScaledColor : public CGColor {
public:
    CGScaledColor(UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha) : CGColor(red, green, blue, alpha) {}
};

#endif
