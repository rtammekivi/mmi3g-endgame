#ifndef CHBBROWSERHSCROLLBARAUDI_H
#define CHBBROWSERHSCROLLBARAUDI_H

#pragma interface

#include "CBrowserScrollbar.h"
#include "CBrowserScrollbarConfig.h"
#include "CHBEZPlusWave.h"

class CHBBrowserHScrollbarAudi : public CBrowserScrollbar {
public:
    CHBBrowserHScrollbarAudi(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                             const CBrowserScrollbarConfig &config);
    virtual ~CHBBrowserHScrollbarAudi();
    virtual void update(int position, int size, int range, int highlight, int hidden);

private:
    void clear(int whole) __asm__("FUN_083c8544");
    void drawHead(int x, int y, int width, int height) __asm__("FUN_083c884c");
    void drawTail(int x, int y, int width, int height) __asm__("FUN_083c8908");
    void createBody(int length) __asm__("FUN_083c89c4");
    void drawBody(int x, int y, int length) __asm__("FUN_083c8a7c");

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
