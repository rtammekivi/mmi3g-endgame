#ifndef CGMAPSTYLEIMAGES_H
#define CGMAPSTYLEIMAGES_H

#pragma interface
#include "CGMapStyleResourceParser.h"

struct SGMapStyleSize {
    int m_width;
    int m_height;
};

struct SGMapStyleBitmap {
    int m_0[3];
    SGMapStyleSize m_size;
    int m_20[3];
    int m_alphaDepth;
};

extern SGMapStyleBitmap emptyBitmap __asm__("d_09d0ad18");

class CGMapStyleImage {
public:
    CGMapStyleImage() : m_bitmap(&emptyBitmap) {}
    ~CGMapStyleImage();
    CGMapStyleImage &operator=(const CGMapStyleImage &other) __asm__("FUN_08c74f38");
    int width() const { return m_bitmap->m_size.m_width; }
    int height() const { return m_bitmap->m_size.m_height; }
    const SGMapStyleSize &size() const { return m_bitmap->m_size; }
    int hasAlpha() const { return m_bitmap->m_alphaDepth != 0; }

private:
    SGMapStyleBitmap *m_bitmap;
};

struct SGMapStyleImageData {
    unsigned char m_0[34];
    unsigned char m_format;
};

class CGMapStyleImageDecoder {
public:
    CGMapStyleImage decode(const SGMapStyleImageData *data, int length) __asm__("FUN_09244240");

private:
    int m_0[6];
};

class CGMapStyleImages : public CGMapStyleResourceParser {
public:
    CGMapStyleImages(const SGMapStyleHeader *header);
    ~CGMapStyleImages();
    bool load(unsigned key, CGMapStyleImage *image);
    bool load(unsigned key, CGMapStyleImage *image, int *format);

private:
    CGMapStyleImageDecoder m_decoder;
};

#endif
