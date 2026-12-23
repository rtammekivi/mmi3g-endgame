#ifndef CGDRAWSTYLE_H
#define CGDRAWSTYLE_H

#pragma interface

struct CGDrawColor {
    CGDrawColor();
    CGDrawColor(int color);

    int m_color;
};

struct CGDrawColorPair {
    CGDrawColorPair(const signed char &first, const signed char &second);
    CGDrawColorPair(const CGDrawColorPair &other);
    ~CGDrawColorPair();

    signed char m_first;
    signed char m_second;
};

struct CGDrawFont {
    CGDrawFont();
    CGDrawFont(const CGDrawFont &other);
    ~CGDrawFont();

    int m_family;
    int m_size;
    int m_weight;
    short m_width;
    short m_height;
};

struct CGDrawOffset {
    CGDrawOffset(int offset = 0) : m_offset(offset) {}
    CGDrawOffset(const CGDrawOffset &other) : m_offset(other.m_offset) {}

    float m_offset;
};

struct CGDrawLineStyle {
    CGDrawLineStyle();

    int m_width;
    int m_outline;
    CGDrawColor m_colors[2];
    int m_scale;
    int m_pattern;
    CGDrawOffset m_offset;
    int m_flags;
};

struct CGDrawTextStyle {
    CGDrawTextStyle();

    CGDrawColor m_color;
    CGDrawColor m_outlineColor;
    CGDrawFont m_font;
    int m_alignment;
    short m_angle;
    CGDrawColorPair m_shadow;
};

struct CGDrawStyle {
    CGDrawStyle();

    CGDrawLineStyle m_line;
    CGDrawLineStyle m_outline;
    CGDrawLineStyle m_glow;
    CGDrawTextStyle m_texts[2];
    int m_flags;
    CGDrawColor m_background;
};

struct CGDrawSymbolArea {
    CGDrawSymbolArea() : m_width(0), m_height(0), m_angle(0), m_flags(0), m_first(0), m_last(0) {}

    int m_width;
    int m_height;
    short m_angle;
    short m_flags;
    int m_first;
    int m_last;
};

struct CGDrawSymbolStyle {
    CGDrawSymbolStyle();

    int m_x;
    int m_y;
    int m_z;
    CGDrawSymbolArea m_area;
};

#endif
