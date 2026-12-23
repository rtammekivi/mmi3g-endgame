#ifndef CGNAMINGTEXTUREDINITIALIZER_H
#define CGNAMINGTEXTUREDINITIALIZER_H

#pragma interface
#include "CGMapStyleImagePixels.h"
#include "CGNamingText.h"
#include "CGMapDrawContext.h"
#include "CGPRFEngine.h"

struct SGNamingTexture {
    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

class CGNamingTextureManager {
public:
    int upload(SGNamingTexture *texture, const unsigned *pixels, const CScreenSize &size, const CScreenPoint &position, int format)
        __asm__("FUN_092b0790");
};

class CGTextureInitializer {
public:
    CGTextureInitializer();
    virtual ~CGTextureInitializer();
    virtual void initialize(CGNamingTextureManager *textures);
};

class CGNamingImageLoader {
public:
    virtual void loader0();
    virtual void loader1();
    virtual int load(unsigned id, CGMapStyleImage &image, int &format);
    virtual int draw(unsigned id, int target, unsigned *pixels, int x, int y, unsigned width, unsigned height, int format);
    unsigned *lockBuffer(unsigned size) __asm__("FUN_0926b7f0");
    void unlockBuffer() __asm__("FUN_0926b7b0");
};

struct SGNamingImage {
    enum { TypeFill, TypeImage, TypeText, TypeOutline };

    SGNamingImage() : m_position(0, 0), m_next(0) {}
    int x() const { return m_position.m_x; }
    int y() const { return m_position.m_y; }
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    int m_type;
    unsigned m_id;
    unsigned m_color;
    CScreenPoint m_position;
    CScreenRect m_area;
    CGPRFEngine::HorizontalAlignment m_horizontal;
    CGPRFEngine::VerticalAlignment m_vertical;
    unsigned m_first;
    unsigned m_last;
    int m_isOpaque;
    const CGPRFont *m_font;
    SGNamingImage *m_next;
};

class CGNamingTexturedInitializer : public CGTextureInitializer {
public:
    CGNamingTexturedInitializer(CGNamingImageLoader *loader, const SGNamingTexture &texture, const CScreenSize &size);
    virtual ~CGNamingTexturedInitializer();
    virtual void initialize(CGNamingTextureManager *textures) __asm__("FUN_09270c20");
    void setText(const CGNamingText &text) __asm__("FUN_09270b54");

private:
    enum { TargetArgb4444 = 8, GlyphCount = 80 };

    SGNamingImage *appendImage() __asm__("FUN_092710a8");

    CGNamingImageLoader *m_loader;
    SGNamingTexture m_texture;
    CScreenSize m_size;
    SGNamingImage *m_images;
    CGNamingText *m_text;
};

#endif
