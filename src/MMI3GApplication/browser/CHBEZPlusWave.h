#ifndef CHBEZPLUSWAVE_H
#define CHBEZPLUSWAVE_H

#pragma interface

#include "../lmgr/GLayermanagerClient.h"
#include "CBrowserGfErrors.h"
#include "CHBTrace.h"
#include "gf.h"

class CBrowserEventHandlers;
class CHBFontManager;

struct CBrowserRect {
    int x;
    int y;
    int width;
    int height;
};

struct CBrowserPoint {
    CBrowserPoint(int left, int top) : x(left), y(top) {}

    int x;
    int y;
};

struct CBrowserGraphicsCaps {
    int m_count;
    int m_width;
    int m_height;
    int m_12;
    int m_16;
    int m_20[2];
    int m_28;
    int m_32;
};

struct CBrowserFontRequest {
    int m_size;
    int m_4;
    char m_8;
    char m_italic;
    char m_10;
    unsigned char m_weight;
};

struct CBrowserFontInfo {
    int m_ascent;
    int m_descent;
    int m_height;
    int m_minimumWidth;
    int m_maximumWidth;
};

class CHBEZPlusWave {
public:
    CHBEZPlusWave(int *redraw, int width, int height, int ownsSurface, CBrowserEventHandlers &handlers);
    virtual int initialize() __asm__("FUN_083c157c");
    virtual void vf1();
    virtual void getCaps(int context, CBrowserGraphicsCaps *caps) __asm__("FUN_083c17e0");
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void fillRect(int context, const CBrowserRect *rect, int color) __asm__("FUN_083c32ac");
    virtual void copyArea(int context, const CBrowserRect *rect, int dx, int dy) __asm__("FUN_083c31b8");
    virtual void bitBlt(int context, int x, int y, void *image, int stride, int width, int height,
                        const CBrowserRect *target) __asm__("FUN_083c2f90");
    virtual void stretchBlt(int context, const CBrowserRect *source, void *image, int stride, int width, int height,
                            const CBrowserRect *target) __asm__("FUN_083c2cac");
    virtual int findFont(int context, const char *family, const CBrowserFontRequest *request)
        __asm__("FUN_083c18b4");
    virtual void vf13();
    virtual void getFontInfo(int context, int font, CBrowserFontInfo *info) __asm__("FUN_083c19dc");
    virtual int getTextWidth(int context, const char *text, int length, int font) __asm__("FUN_083c1ae8");
    virtual void drawText(int context, int x, int y, const char *text, int length, int color, int font,
                          const CBrowserRect *clip) __asm__("FUN_083c2a20");
    virtual void vf17();
    virtual void frameRect(int context, const CBrowserRect *rect, const CBrowserRect *clip, int color, int width)
        __asm__("FUN_083c27ec");
    virtual void drawLine(int context, int x1, int y1, int x2, int y2, const CBrowserRect *clip, int color)
        __asm__("FUN_083c25f0");
    virtual void framePolygon(int context, int count, const int *points, int width,
                              const CBrowserRect *clip, int color, int dx, int dy) __asm__("FUN_083c23b0");
    virtual void fillPolygon(int context, int count, const int *points, const CBrowserRect *clip, int color,
                             int dx, int dy) __asm__("FUN_083c2170");
    virtual void frameArc(int context, const CBrowserRect *rect, int start, int sweep, const CBrowserRect *clip,
                          int color) __asm__("FUN_083c3a5c");
    virtual void fillArc(int context, const CBrowserRect *rect, int start, int sweep, const CBrowserRect *clip,
                         int color) __asm__("FUN_083c3888");
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual ~CHBEZPlusWave();
    virtual void redraw() __asm__("FUN_083c1e18");
    virtual void vf36();
    virtual void setContext(int context);
    virtual void setFontManager(CHBFontManager *fonts);
    void setPreferredSize(int width, int height)
    {
        m_preferredWidth = width;
        m_preferredHeight = height;
    }
    void setHorizontalBar(int bar) __asm__("FUN_083c20d4");
    void setVerticalBar(int bar) __asm__("FUN_083c20e6");
    void shutdown() __asm__("FUN_083c1204");
    const char *formatName(int format) __asm__("FUN_083c13a0");
    void copy(gf_context_t context, const CBrowserRect *rect, int dx, int dy) __asm__("FUN_083c1f4c");
    void notifyDraw() __asm__("FUN_083c20f8");
    void calculateArc(const CBrowserRect *rect, int start, int sweep, gf_point_t **points, int *count)
        __asm__("FUN_083c3700");

    CHBFontManager *m_fontManager;
    int m_displayable;
    int m_width;
    int m_height;
    int m_ok;
    gf_dev_t m_device;
    gf_dev_info_t m_deviceInfo;
    gf_context_t m_context;
    gf_surface_t m_surface;
    int m_72;
    tLmgrSurfaceData m_vfb;
    int m_ownsSurface;
    int m_barWidth;
    int m_barHeight;
    int *m_redraw;
    int m_ready;
    int m_window;
    CBrowserEventHandlers *m_handlers;
    CBrowserGfErrors m_errors;
    int m_preferredWidth;
    int m_preferredHeight;
    CHBString m_message;
};

#endif
