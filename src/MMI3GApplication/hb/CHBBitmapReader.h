#ifndef CHBBITMAPREADER_H
#define CHBBITMAPREADER_H

#pragma interface
#include "CHBXimBitmapImplementation.h"

class CHBBitmapLine {
public:
    CHBBitmapLine();
    virtual ~CHBBitmapLine();
    void reserve(unsigned capacity, int isKept) __asm__("FUN_092448dc");

    unsigned m_capacity;
    unsigned m_length;
    unsigned *m_data;
    unsigned *m_end;
    int m_format;
};

struct CHBBitmapWindow {
    unsigned set(const CHBBitmapImplementation &bitmap, unsigned top, unsigned left, unsigned right, int lines)
        __asm__("FUN_09244628");

    unsigned m_left;
    unsigned m_right;
    unsigned m_lines;
    unsigned m_width;
};

class CHBBitmapReader {
public:
    void open(CHBBitmapImplementation &bitmap, unsigned top, unsigned left, unsigned right, int lines, int hasColor,
              int hasAlpha) __asm__("FUN_0924467c");
    int read(CHBBitmapLine *colors, CHBBitmapLine *alphas, unsigned opaque) __asm__("FUN_09244540");

private:
    enum { AlphaFormat = 8 };

    CHBBitmapWindow m_window;
    CHBColorStream *m_colorStream;
    CHBAlphaStream *m_alphaStream;
    int m_colorFormat;
};

#endif
