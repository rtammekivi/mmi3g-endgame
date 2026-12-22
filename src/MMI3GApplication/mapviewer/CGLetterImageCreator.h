#ifndef CGLETTERIMAGECREATOR_H
#define CGLETTERIMAGECREATOR_H

#pragma interface

#include "CGPRFont.h"

inline void *operator new(unsigned, void *memory) { return memory; }

class CGLetterDevice;
class CGLetterDrawContext;
class CGLetterImage;

struct CGLetterBlock {
    enum { LetterAmount = 8 };

    CGLetterBlock();

    CScreenRect m_rects[LetterAmount];
    CGLetterImage *m_image;
};

struct CGLetterPage {
    enum { BlockAmount = 1536 };

    CGLetterPage();
    CGLetterImage *getImage(unsigned code, CScreenRect &rect, CGLetterDrawContext *context, CGLetterDevice *device) __asm__("FUN_08cfac84");

    virtual ~CGLetterPage();

    CGLetterBlock *m_blocks[BlockAmount];
    const CGPRFont *m_font;
    UInt16 m_angle;
    UInt8 m_rotation;
};

struct CGLetterPageList {
    CGLetterPageList();

    UInt16 m_amount;
    CGLetterPage *m_pages;
};

class CGLetterImageCache {
public:
    enum { FontAmount = 50 };

    CGLetterImageCache();
    bool drawLetter(unsigned code, const CGPRFont *font, int angle, const CScreenPoint &position, CGLetterDrawContext *context, const unsigned &color, int isRotated) __asm__("FUN_08cfb088");
    bool drawLetter(unsigned code, const CGPRFont *font, UInt16 angle, const CScreenPoint &position, CGLetterDevice *device, const CScreenSize &size, const CGColor &color, const CScreenRect *clip) __asm__("FUN_08cfb42c");
    CGLetterImage *getImage(const CGPRFont *font, unsigned code, UInt16 angle, CScreenRect &rect, CGLetterDrawContext *context) __asm__("FUN_08cfaf0c");
    CGLetterImage *getImage(const CGPRFont *font, unsigned code, UInt16 angle, CScreenRect &rect, CGLetterDevice *device) __asm__("FUN_08cfb2b0");

    CGLetterPageList m_fonts[FontAmount];
    UInt16 m_background;
};

extern unsigned char isLetterCacheReady __asm__("d_09d0b580");
extern CGLetterImageCache letterCache __asm__("d_09d0b588");
extern int letterGap __asm__("d_09a5ae94");

inline CGLetterImageCache &getLetterCache()
{
    if (!isLetterCacheReady) {
        new (&letterCache) CGLetterImageCache;
        isLetterCacheReady = true;
    }
    return letterCache;
}

#endif
