#ifndef CGSHADOWIMAGES_H
#define CGSHADOWIMAGES_H

#include "CGGRImage.h"

#pragma interface

enum { AlphaImage = 7 };

#define ATLEASTZERO(x) ((x) >= 0 ? (x) : 0)

class CGImageFactory {
public:
    virtual ~CGImageFactory();
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual CGImage *createImage(int width, int height, int type, unsigned char *pixels) = 0;
};

struct CGShadowImage {
    CGShadowImage(const unsigned short &key, CGImage *const &image) __asm__("FUN_08d0e2bc");
    ~CGShadowImage() __asm__("FUN_08d0e2d2");

    unsigned short m_key;
    CGImage *m_image;
};

class CGShadowImageTable {
public:
    int find(const CGShadowImage &image) const __asm__("FUN_08d0e584");
    int insertSorted(const CGShadowImage &image) __asm__("FUN_08d0e7d0");
    const CGShadowImage &at(int index) const __asm__("FUN_08d0e3b4");

private:
    int m_data[8];
};

class CGShadowCache {
public:
    CGImage *cornerImage(CGImageFactory *factory, int radius, int opacity);

private:
    int indexOf(const unsigned short &key) const { return m_images.find(CGShadowImage(key, 0)); }

    int m_0[5];
    CGShadowImageTable m_images;
};

#endif
