#ifndef CGGRIMAGE_H
#define CGGRIMAGE_H

#include "../browser/gf.h"
#include "CGSceneryTileLists.h"

#pragma interface

class CHBMutex;
class CGAGLQnx;
class CGSurfaceQnx;

class CGSurfaceColor {
public:
    unsigned value() const { return m_value; }
    unsigned char alpha() const { return m_channels[3]; }

private:
    union {
        unsigned m_value;
        unsigned char m_channels[4];
    };
};

struct CGVector {
    CGVector() : m_x(0), m_y(0) {}
    CGVector(float x, float y) : m_x(x), m_y(y) {}
    CGVector(const CGVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGVector &operator=(const CGVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    float m_x;
    float m_y;
};

CGVector operator*(const CGVector &vector, float factor);
CGVector operator+(const CGVector &a, const CGVector &b);

class CGImageSource {
public:
    virtual ~CGImageSource();
    virtual void data(int id, int width, int height, int type, unsigned char *&pixels, unsigned char *&alpha,
                      int &isOwned) = 0;
    virtual int type(int id) = 0;
};

class CGImage {
public:
    CGImage(int width, int height, CGImageSource *source, int id) __asm__("FUN_08d0f154");
    virtual ~CGImage();
    virtual int isLoaded() const = 0;
    virtual void load(CGAGLQnx *graphics, CGSurfaceQnx *surface) = 0;
    virtual void release() = 0;
    virtual void render(CGAGLQnx *graphics, CGSurfaceQnx *surface, const CScreenRect &area, const CScreenPoint &origin,
                        const CScreenPoint &centre, const CGSurfaceColor &color, int isBlended, float rotation) = 0;
    int width() const __asm__("FUN_08d0f238");
    int height() const __asm__("FUN_08d0f248");
    int id() const { return m_id; }
    CGImage *shadow() const __asm__("FUN_08d0f2ae");
    void setShadow(CGImage *shadow) __asm__("FUN_08d0f29e");
    void data(unsigned char *&pixels, unsigned char *&alpha, int type, int &isOwned) const;
    void rotate(const CScreenRect &area, const CScreenPoint &centre, CGVector *corners, float angle) const;

protected:
    int m_width;
    int m_height;
    CGImageSource *m_source;
    int m_id;
    int m_20;
    int m_24;
    CGImage *m_shadow;
};

class CGTexture;

class CGTextureRegion {
public:
    CGTextureRegion() __asm__("FUN_08d0b5ec");
    int isAllocated() const __asm__("FUN_08d0b458");
    CGTexture *texture() const __asm__("FUN_08d0b448");
    void set(CGTexture *texture, const CScreenRect &area) __asm__("FUN_08d0b608");
    const CScreenRect &area() const __asm__("FUN_08d0b436");
    const CScreenPoint &position() const __asm__("FUN_08d0b424");
    void coordinates(const CScreenPoint &origin, const CScreenSize &size, float *left, float *right, float *top,
                     float *bottom) const;

private:
    CGTexture *m_texture;
    CScreenPoint m_position;
    int m_12[2];
};

class CGGRImageOGL : public CGImage {
public:
    CGGRImageOGL(int width, int height, CGImageSource *source, int id) __asm__("FUN_08d0afb0");
    virtual ~CGGRImageOGL();
    virtual int isLoaded() const;
    virtual void load(CGAGLQnx *graphics, CGSurfaceQnx *surface);
    virtual void release();
    virtual void render(CGAGLQnx *graphics, CGSurfaceQnx *surface, const CScreenRect &area, const CScreenPoint &origin,
                        const CScreenPoint &centre, const CGSurfaceColor &color, int isBlended, float rotation);

private:
    CGTextureRegion m_region;
    int m_isMask;
};

class CGSharedSurface;

class CGSurfaceRegion {
public:
    CGSurfaceRegion() __asm__("FUN_08d113c8");
    void set(CGSharedSurface *surface, const CScreenRect &area) __asm__("FUN_08d113e4");
    const CScreenRect &area() const __asm__("FUN_08d112ce");
    int isAllocated() const __asm__("FUN_08d112f0");
    gf_surface_t surface() const __asm__("FUN_08d11318");
    const CScreenPoint &position() const __asm__("FUN_08d112bc");

private:
    int m_0[5];
};

class CGGRImageQnx : public CGImage {
public:
    CGGRImageQnx(int width, int height, CGImageSource *source, int id);
    virtual ~CGGRImageQnx();
    virtual int isLoaded() const;
    virtual void load(CGAGLQnx *graphics, CGSurfaceQnx *surface);
    virtual void release();
    virtual void render(CGAGLQnx *graphics, CGSurfaceQnx *surface, const CScreenRect &area, const CScreenPoint &origin,
                        const CScreenPoint &centre, const CGSurfaceColor &color, int isBlended, float rotation);
    void renderAlpha(const CScreenRect &area, const CScreenPoint &origin, CGAGLQnx *graphics,
                     CGSurfaceQnx *surface, int isCombined);

private:
    void setAlphaOrigin(const CScreenPoint &origin, const CScreenPoint &offset)
    {
        m_alpha.reserved0[0] = origin.x() + offset.x();
        m_alpha.reserved0[1] = origin.y() + offset.y();
    }

    CGSurfaceRegion m_region;
    CGSurfaceRegion m_alphaRegion;
    gf_alpha_t m_alpha;
    int m_hasRegion;
    int m_hasAlphaRegion;
    int m_116;
};

class CGGRImageList {
public:
    void release(CGImage *image);
    void load(CGImage *image, CGAGLQnx *graphics, CGSurfaceQnx *surface) __asm__("FUN_08d0ee48");
    void render(CGAGLQnx *graphics, CGSurfaceQnx *surface, CGImage *image, const CScreenRect &area,
                const CScreenPoint &origin, const CScreenPoint &centre, const CGSurfaceColor &color, int isBlended,
                float rotation);
};

extern CGGRImageList imageList __asm__("d_09d0cb28");
extern CHBMutex imageMutex __asm__("d_09d0cb44");

#endif
