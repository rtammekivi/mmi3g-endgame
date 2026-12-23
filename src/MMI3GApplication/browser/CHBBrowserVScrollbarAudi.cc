/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserPictureC1ERK9CHBString=0x08f8d004 _ZN15CBrowserPictureD1Ev=0x08f8d2ec _ZN17CBrowserScrollbarC2Ev=0x08f8d490 _ZN17CBrowserScrollbarD2Ev=0x08f8d4a8 _ZN23CBrowserScrollbarConfigC1ERKS_=0x08f66b20 _ZN23CBrowserScrollbarConfigD1Ev=0x08f66b5c _ZN24CHBBrowserVScrollbarAudiC1EP13CHBEZPlusWaveiiRK23CBrowserScrollbarConfig=0x083c7d24 _ZN24CHBBrowserVScrollbarAudiD0Ev=0x083c7b24 _ZN24CHBBrowserVScrollbarAudiD1Ev=0x083c7a80 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV24CHBBrowserVScrollbarAudi=0x094f5088 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _Znaj=0x0807e760 _ZN24CHBBrowserVScrollbarAudi6updateEiiiii=0x083c8180 __sdivsi3_i4=0x08048e3c */
#include "CHBBrowserVScrollbarAudi.h"

extern const char s_file[] __asm__("s_094f50c0");
extern const char s_destroy[] __asm__("s_094f509c");
extern const char s_clearWhole[] __asm__("s_094f50e0");
extern const char s_clearBar[] __asm__("s_094f510c");
extern const char s_size[] __asm__("s_094f5138");
extern const char s_marker[] __asm__("s_094f5198");
extern const char s_headError[] __asm__("s_094f51d8");
extern const char s_bodyError[] __asm__("s_094f5210");
extern const char s_tailError[] __asm__("s_094f5248");
extern const char s_drawHead[] __asm__("s_094f5280");
extern const char s_drawTail[] __asm__("s_094f529c");
extern const char s_drawBody[] __asm__("s_094f52b8");

extern const char s_update[] __asm__("s_094f52dc");
extern const char s_noWave[] __asm__("s_094f5334");

extern const CHBTraceInfo traceBar __asm__("d_09cd9c7c");
extern const CHBTraceInfo traceDraw __asm__("d_09cd9c70");

void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("FUN_08049910");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CHBBrowserVScrollbarAudi::~CHBBrowserVScrollbarAudi()
{
    CHBTrace trace(&traceBar);
    trace.info(s_destroy);
    if (m_bodyPixels) {
        delete[] m_bodyPixels;
        m_bodyPixels = 0;
    }
}

void CHBBrowserVScrollbarAudi::clear(int whole)
{
    CHBTrace trace(&traceBar);
    if (!m_wave) {
        hbAssertFailed(104, s_file);
        return;
    }
    CBrowserRect rect;
    if (whole) {
        int corner = m_config.m_horizontal.m_thickness;
        int horizontalBar = m_wave->m_barWidth;
        int verticalBar = m_wave->m_barHeight;
        m_wave->setHorizontalBar(0);
        m_wave->setVerticalBar(0);
        clearMemory(&rect, 0, sizeof(rect));
        rect.width = m_width;
        rect.height = m_screenHeight - corner;
        trace.info(s_clearWhole, rect.x, rect.y, rect.width, rect.height);
        m_wave->fillRect(0, &rect, m_config.m_vertical.m_color);
        CBrowserRect cornerRect;
        clearMemory(&cornerRect, 0, sizeof(cornerRect));
        cornerRect.y = m_height - 1;
        cornerRect.width = m_width;
        cornerRect.height = corner;
        m_wave->fillRect(0, &cornerRect, m_config.m_cornerColor);
        m_wave->setHorizontalBar(horizontalBar);
        m_wave->setVerticalBar(verticalBar);
    } else {
        clearMemory(&rect, 0, sizeof(rect));
        rect.x = m_x;
        rect.y = m_y;
        rect.width = m_width;
        rect.height = m_height;
        trace.info(s_clearBar, rect.x, rect.y, rect.width, rect.height);
        m_wave->fillRect(0, &rect, m_config.m_vertical.m_color);
    }
}

CHBBrowserVScrollbarAudi::CHBBrowserVScrollbarAudi(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                                   const CBrowserScrollbarConfig &config)
    : m_wave(wave), m_screenWidth(screenWidth), m_screenHeight(screenHeight), m_config(config), m_x(0), m_y(0),
      m_width(config.m_vertical.m_thickness), m_height(screenHeight - config.m_horizontal.m_thickness),
      m_top(config.m_vertical.m_top), m_bottom(config.m_vertical.m_bottom), m_left(config.m_vertical.m_left), m_right(config.m_vertical.m_right),
      m_headSize(config.m_vertical.m_headSize), m_minimumBodySize(config.m_vertical.m_minimumBodySize), m_tailSize(config.m_vertical.m_tailSize),
      m_start(m_y), m_markerLength(m_height), m_head(config.m_vertical.m_headPicture),
      m_body(config.m_vertical.m_bodyPicture), m_tail(config.m_vertical.m_tailPicture), m_bodyPixels(0), m_bodyLength(0)
{
    CHBTrace trace(&traceBar);
    trace.info(s_size, m_screenWidth, m_screenHeight, m_x, m_y, m_width, m_height, m_top, m_bottom, m_left, m_right);
    trace.info(s_marker, m_headSize, m_minimumBodySize, m_tailSize, m_start, m_markerLength);
    if (!m_head.read())
        trace.error(s_headError);
    if (!m_body.read())
        trace.error(s_bodyError);
    if (!m_tail.read())
        trace.error(s_tailError);
    clear(1);
}

void CHBBrowserVScrollbarAudi::drawHead(int x, int y)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_drawHead, x, y);
    if (!m_wave) {
        hbAssertFailed(235, s_file);
    } else {
        CBrowserRect rect;
        rect.x = x;
        rect.y = y;
        rect.width = m_head.width();
        rect.height = m_head.height();
        m_wave->bitBlt(1, 0, 0, m_head.pixels(), 0, m_head.width(), m_head.height(), &rect);
    }
}

void CHBBrowserVScrollbarAudi::drawTail(int x, int y)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_drawTail, x, y);
    if (!m_wave) {
        hbAssertFailed(312, s_file);
    } else {
        CBrowserRect rect;
        rect.x = x;
        rect.y = y;
        rect.width = m_tail.width();
        rect.height = m_tail.height();
        m_wave->bitBlt(1, 0, 0, m_tail.pixels(), 0, m_tail.width(), m_tail.height(), &rect);
    }
}

void CHBBrowserVScrollbarAudi::createBody(int length)
{
    if (m_bodyPixels) {
        delete[] m_bodyPixels;
        m_bodyPixels = 0;
    }
    int offset = 0;
    int size = m_body.width() * m_body.height() * 4;
    char *pixels = m_body.pixels();
    m_bodyPixels = new char[size * length];
    if (m_bodyPixels) {
        for (int i = 0; i < length; i++) {
            copyMemory(m_bodyPixels + offset, pixels, size);
            offset += size;
        }
    }
}

void CHBBrowserVScrollbarAudi::drawBody(int x, int y, int length)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_drawBody, x, y, length);
    if (!m_wave) {
        hbAssertFailed(266, s_file);
    } else {
        if (!m_bodyPixels || m_bodyLength != length) {
            m_bodyLength = length;
            createBody(length);
        }
        if (m_bodyPixels) {
            CBrowserPicture &picture = m_body;
            CBrowserRect rect;
            rect.x = x;
            rect.y = y;
            rect.width = picture.m_width;
            rect.height = picture.m_height * length;
            m_wave->bitBlt(1, 0, 0, m_bodyPixels, 0, rect.width, rect.height, &rect);
        }
    }
}

void CHBBrowserVScrollbarAudi::update(int position, int size, int range, int highlight, int hidden)
{
    CHBTrace trace(&traceBar);
    if (m_wave) {
        if (__builtin_expect(m_head.data() && m_body.data() && m_tail.data(), 0)) {
            int horizontalBar = m_wave->m_barWidth;
            int verticalBar = m_wave->m_barHeight;
            m_wave->setHorizontalBar(0);
            m_wave->setVerticalBar(0);
            clear(1);
            if (size > 0) {
                int ends = m_headSize + m_tailSize;
                int minimum = m_minimumBodySize + ends;
                int length = m_height - m_top - m_bottom;
                m_markerLength = m_screenHeight * length / size;
                m_start = length * position / size;
                trace.info(s_update, position, size, m_markerLength, minimum, length, m_start);
                if (m_markerLength < minimum)
                    m_markerLength = minimum;
                if (m_markerLength > length)
                    m_markerLength = length;
                if (m_markerLength < length) {
                    int x = m_x + m_left;
                    ends = m_markerLength - ends;
                    int y = m_y + m_top + m_start;
                    int rest = m_height - y - m_bottom - m_markerLength;
                    if (rest < 0)
                        y += rest;
                    drawHead(x, y);
                    y += m_headSize;
                    drawBody(x, y, ends);
                    drawTail(x, y + ends);
                }
            }
            m_wave->setHorizontalBar(horizontalBar);
            m_wave->setVerticalBar(verticalBar);
        }
    } else {
        hbAssertFailed(165, s_file);
        trace.warning(s_noWave);
    }
}
