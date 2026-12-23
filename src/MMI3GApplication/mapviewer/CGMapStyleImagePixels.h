#ifndef CGMAPSTYLEIMAGEPIXELS_H
#define CGMAPSTYLEIMAGEPIXELS_H

#pragma interface
#include "CGMapStyleImages.h"

class CGMapStyleImageLine {
public:
    CGMapStyleImageLine();
    virtual ~CGMapStyleImageLine();
    void resize(int width, int offset) __asm__("FUN_0924494c");
    const unsigned *data() const { return m_data; }

private:
    int m_4[2];
    const unsigned *m_data;
    int m_end;
};

class CGMapStyleColorLine : public CGMapStyleImageLine {
public:
    CGMapStyleColorLine() : m_position(0) {}
    virtual ~CGMapStyleColorLine();

private:
    int m_position;
};

class CGMapStyleAlphaLine : public CGMapStyleImageLine {
public:
    CGMapStyleAlphaLine() : m_position(0) {}
    virtual ~CGMapStyleAlphaLine();

private:
    int m_position;
};

class CGMapStyleImageReader {
public:
    CGMapStyleImageReader(const CGMapStyleImage &image, int x, int y, int firstLine, int lineCount, int stepX,
                          int stepY);
    ~CGMapStyleImageReader();
    int read(CGMapStyleColorLine *colors, CGMapStyleAlphaLine *alphas, int isAlphaFilled) __asm__("FUN_09244540");

private:
    int m_0[7];
};

void copyRgb888(const CGMapStyleImage &image, unsigned char **pixels, int format, int padding);
void copyRgba8888(const CGMapStyleImage &image, unsigned char **pixels, int format, int padding)
    __asm__("FUN_08d1e4e4");
void copyRgba4444(const CGMapStyleImage &image, unsigned char **pixels, int format, int padding)
    __asm__("FUN_08d1e708");
void createImageTexture(const CGMapStyleImage &image, int target, unsigned char **pixels, int format);
void insertImageTexture(const CGMapStyleImage &image, int target, unsigned char *pixels, int x, int y,
                        unsigned stride, unsigned height, int format);
void copyColors16(const CGMapStyleImage &image, unsigned char *pixels);
void copyAlphas(const CGMapStyleImage &image, unsigned char *alphas);
void copyFirstAlphas(const CGMapStyleImage &image, unsigned char **alphas) __asm__("FUN_08d1ec4c");
void copyColors24(const CGMapStyleImage &image, unsigned char *pixels);
void copyColors32(const CGMapStyleImage &image, unsigned char *pixels);
void copyPixels(const CGMapStyleImage &image, int format, unsigned char **pixels, unsigned char **alphas);

#endif
