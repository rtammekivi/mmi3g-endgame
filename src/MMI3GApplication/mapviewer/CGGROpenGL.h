#ifndef CGGROPENGL_H
#define CGGROPENGL_H

#pragma interface

#include "CGGRTile.h"
#include "CGMapLineStyles.h"
#include "CHBSortedList.h"
#include "CHBTrace.h"

int pthread_mutex_lock(int *mutex);
int pthread_mutex_unlock(int *mutex);

class CGGRLock {
public:
    CGGRLock(int *mutex) : m_mutex(mutex) { pthread_mutex_lock(m_mutex); }
    ~CGGRLock() { pthread_mutex_unlock(m_mutex); }

private:
    int *m_mutex;
};

class CGGRImage;
class CGGRPixelBuffer;

struct SGGRFillStyle {
    SGGRFillStyle();

    int m_0;
    CGGRImage *m_image;
    int m_8[11];
};

class CGGRFillStyle {
public:
    CGGRFillStyle(const SGGRFillStyle &fill);
    const SGGRFillStyle &fill() const __asm__("FUN_09320fac");

private:
    int m_0[15];
};

class CGGRRenderer {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void drawImage(int, int, int, int image);
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual int finish();
    virtual void unused30();
    virtual void unused31();
    virtual void drawText(int, int, int, int, int, int, int, int, int, int);
    virtual void drawIcon(int, int, int, int, int);
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual int scale() const;
    virtual void unused41();
    virtual void unused42();
    virtual CGGRTileContext *view() const;
    virtual void start();
    virtual void stop();
    virtual void unused46();
    virtual void unused47();
    virtual void setLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles);
    virtual void removeLineStyle(CGGRLineStyle *style);
    virtual void setAreaStyle(CGGRFillStyle *style, const SGGRFillStyle *fill);
    virtual void removeAreaStyle(CGGRFillStyle *style);
    virtual void add(CGGRTile *tile);
    virtual void unused53();
    virtual void removeImage(CGGRImage *image);
    virtual void unused55();
    virtual void unused56();
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void drawShape(int, int, int, int, int, int, int, int, int);
    virtual void unused61();
    virtual void unused62();
    virtual void unused63();
    virtual void setHighlighted(int isHighlighted);
    virtual void unused65();
    virtual void unused66();
    virtual int isVisible(int level, int tile) const;
    virtual void invalidate();
    virtual void touch(int tile, int index, const SGGRPosition &position, int mode);
};

class CGGRTileCache {
public:
    void release() __asm__("FUN_0931dea0");

private:
    int m_0[24];
};

class SGGRRect {
public:
    SGGRRect(const SGGRPosition &position, const SGGRPosition &size);

private:
    int m_0[4];
};

class CGGRSurface {
public:
    void drawImage(const SGGRPosition &size, const CGGRImage *image, const SGGRRect &target, const SGGRPosition &origin, const SGGRColor &color, int isBlended) __asm__("FUN_08d09450");
    void setSize(const SGGRPosition &size) __asm__("FUN_08d07f44");
    int draw(int, int, int, int) __asm__("FUN_08d07f90");
    void finish() __asm__("FUN_08d09418");

private:
    int m_0[28];
};

class CGGRSemaphore {
public:
    int signal() __asm__("FUN_08080678");

private:
    int m_0[8];
};

class CGGRReleasedTile {
public:
    void release() __asm__("FUN_092cf360");
};

class CGGRRendererList {
public:
    int count() const { return m_count; }
    CGGRRenderer *&operator[](int index) __asm__("FUN_092d53dc");

private:
    int m_count;
    int m_4[3];
};

class CGGROpenGL {
public:
    int isVisible(int level, int tile) __asm__("FUN_092d3880");
    void beginTile(CGGRTile *tile) __asm__("FUN_092d38e8");
    void addArea(const CHBList<TGeometryPoint> &points, const CGGRAreaStyle *style, unsigned priority) __asm__("FUN_092d39a8");
    void addPolyline(const CHBList<TGeometryPoint> &points, const CGGRLineStyle *style) __asm__("FUN_092d32bc");
    void addPrimitive(int type, const CGGRPolygon &polygon, unsigned color) __asm__("FUN_092d338c");
    void endTile() __asm__("FUN_092d3a50");
    void endNewTile() __asm__("FUN_092d3458");
    void switchRenderer() __asm__("FUN_092d3590");
    void unhighlight(CGGRTile *tile, int index, int color) __asm__("FUN_092d3b44");
    void highlight(CGGRTile *tile, int index, int color) __asm__("FUN_092d3c10");
    void touch(int tile, int index, const SGGRPosition &position, int mode) __asm__("FUN_092d3cdc");
    void setData(const CGGRTileData &data, SGGRMapStyles *styles) __asm__("FUN_092d3e18");
    int draw(int, int, int, int) __asm__("FUN_092d3f88");
    void drawText(int, int, int, int, int, int, int, int, int, int) __asm__("FUN_092d405c");
    void drawIcon(int, int, int, int, int) __asm__("FUN_092d409e");
    void drawImage(int, int, int, int image) __asm__("FUN_092d41a8");
    int readPixels(int width, int height, int format, void *pixels) __asm__("FUN_092d3e90");
    void start() __asm__("FUN_092d41d4");
    void drawBitmap(const CGGRImage *image, const SGGRPosition &position, int x, int y, int width, int height) __asm__("FUN_092d47ec");
    void setTransform(int, const SGGRPosition &center, const SGGRLimits &limits, float angle, float scale, const SGGRPosition &size) __asm__("FUN_092d4ae4");
    void setTransform(CGGRTransform &transform, const SGGRPosition &center, float angle, float scale, const SGGRPosition &size) __asm__("FUN_092d3038");
    void setHighlighted(int isHighlighted) __asm__("FUN_092d5410");
    void drawShape(int, int, int, int, int, int, int, int, int) __asm__("FUN_092d460a");
    CGGRRenderer *renderer(int type) const __asm__("FUN_092d4300");
    void finishSurfaces() __asm__("FUN_092d4598");
    void ignore(int, const SGGRPosition &position, int value) __asm__("FUN_092d4730");
    const SGMapLineStyles &lineStyle(CGGRLineStyle *style) __asm__("FUN_092d551c");
    void setLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles) __asm__("FUN_092d5610");
    const SGGRFillStyle &areaStyle(CGGRFillStyle *style) __asm__("FUN_092d580c");
    void setAreaStyle(CGGRFillStyle *style, const SGGRFillStyle *fill) __asm__("FUN_092d58f0");
    void removeAreaStyle(CGGRFillStyle *style) __asm__("FUN_092d60e8");
    void removeLineStyle(CGGRLineStyle *style) __asm__("FUN_092d622c");
    void removeImage(CGGRImage *image) __asm__("FUN_092d72fc");
    CGGRLineStyle *createLineStyle(const SGMapLineStyles *styles) __asm__("FUN_092d8240");
    CGGRFillStyle *createAreaStyle(const SGGRFillStyle &fill) __asm__("FUN_092d8494");
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void loadLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles);
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void beginTransform();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual int readPixels(int width, int height, int offset, CGGRPixelBuffer *pixels);

private:
    typedef CHBSortedList<CGGRLineStyle *, CHBCompareKeys<CGGRLineStyle *> > CLineStyles;
    typedef CHBSortedList<CGGRFillStyle *, CHBCompareKeys<CGGRFillStyle *> > CAreaStyles;
    typedef CHBSortedList<CGGRImage *, CHBCompareKeys<CGGRImage *> > CImages;

    int m_4[7];
    CGGRPainter m_painter;
    int m_33[38];
    CLineStyles m_lineStyles;
    CAreaStyles m_areaStyles;
    CGGRTile *m_tile;
    int m_240[5];
    int m_isDrawing;
    CGGRReleasedTile *m_releasedTiles;
    CGGRTileCache m_tileCache;
    CImages m_images;
    int m_388[2];
    CGGRSurface m_surface;
    CGGRRendererList m_renderers;
    CGGRRenderer *m_flatRenderer;
    CGGRRenderer *m_perspectiveRenderer;
    CGGRRenderer *m_detailRenderer;
    CGGRRenderer *m_globeRenderer;
    CGGRRenderer *m_renderer;
    CGGRRenderer *m_lastRenderer;
    SGGRPosition m_size;
    int m_556[103];
    CGGRSemaphore m_semaphore;
    int m_surfaceCount;
    int m_1004;
    int m_mutex[28];
    int m_isStarted;
    int m_1124[12];
    int m_hasBounds;
};

#endif
