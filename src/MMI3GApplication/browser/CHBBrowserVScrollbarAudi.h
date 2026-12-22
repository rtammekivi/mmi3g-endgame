#ifndef CHBBROWSERVSCROLLBARAUDI_H
#define CHBBROWSERVSCROLLBARAUDI_H

#pragma interface

#include "CBrowserScrollbar.h"
#include "CBrowserScrollbarConfig.h"
#include "CHBEZPlusWave.h"

class CHBBrowserVScrollbarAudi : public CBrowserScrollbar {
public:
    CHBBrowserVScrollbarAudi(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                             const CBrowserScrollbarConfig &config);
    virtual ~CHBBrowserVScrollbarAudi();
    virtual void update(int position, int size, int range, int highlight, int hidden);

private:
    void clear(int whole) __asm__("FUN_083c7bd0");
    void drawHead(int x, int y) __asm__("FUN_083c7ebc");
    void drawTail(int x, int y) __asm__("FUN_083c7f64");
    void createBody(int length) __asm__("FUN_083c800c");
    void drawBody(int x, int y, int length) __asm__("FUN_083c80a0");

    CHBEZPlusWave *m_wave;
    int m_screenWidth;
    int m_screenHeight;
    CBrowserScrollbarConfig m_config;
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_top;
    int m_bottom;
    int m_left;
    int m_right;
    int m_headSize;
    int m_minimumBodySize;
    int m_tailSize;
    int m_start;
    int m_markerLength;
    CBrowserPicture m_head;
    CBrowserPicture m_body;
    CBrowserPicture m_tail;
    char *m_bodyPixels;
    int m_bodyLength;
};

#endif
