/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserPictureC1ERK9CHBString=0x08f8d004 _ZN15CBrowserPictureD1Ev=0x08f8d2ec _ZN17CBrowserScrollbarC2Ev=0x08f8d490 _ZN17CBrowserScrollbarD2Ev=0x08f8d4a8 _ZN23CBrowserScrollbarConfigC1ERKS_=0x08f66b20 _ZN23CBrowserScrollbarConfigD1Ev=0x08f66b5c _ZN24CHBBrowserHScrollbarAudiC1EP13CHBEZPlusWaveiiRK23CBrowserScrollbarConfig=0x083c86a4 _ZN24CHBBrowserHScrollbarAudiD0Ev=0x083c8498 _ZN24CHBBrowserHScrollbarAudiD1Ev=0x083c83f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV24CHBBrowserHScrollbarAudi=0x094f53e8 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _Znaj=0x0807e760 */
#include "CHBBrowserHScrollbarAudi.h"

extern const char s_file[] __asm__("s_094f5450");
extern const char s_destroy[] __asm__("s_094f53fc");
extern const char s_yes[] __asm__("s_094f5420");
extern const char s_no[] __asm__("s_094f5424");
extern const char s_clear[] __asm__("s_094f5428");
extern const char s_clearNoWave[] __asm__("s_094f5470");
extern const char s_size[] __asm__("s_094f548c");
extern const char s_marker[] __asm__("s_094f54f0");
extern const char s_headError[] __asm__("s_094f5534");
extern const char s_bodyError[] __asm__("s_094f556c");
extern const char s_tailError[] __asm__("s_094f55a4");
extern const char s_drawHead[] __asm__("s_094f55dc");
extern const char s_drawTail[] __asm__("s_094f5604");
extern const char s_drawBody[] __asm__("s_094f562c");

extern const CHBTraceInfo traceBar __asm__("d_09cd9c94");
extern const CHBTraceInfo traceDraw __asm__("d_09cd9c88");

void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("FUN_08049910");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CHBBrowserHScrollbarAudi::~CHBBrowserHScrollbarAudi()
{
    CHBTrace trace(&traceBar);
    trace.info(s_destroy);
    if (m_bodyPixels) {
        delete[] m_bodyPixels;
        m_bodyPixels = 0;
    }
}

void CHBBrowserHScrollbarAudi::clear(int whole)
{
    CHBTrace trace(&traceBar);
    if (m_wave) {
        trace.info(s_clear, whole ? s_yes : s_no, m_x, m_y);
        CBrowserRect rect;
        if (whole) {
            int corner = m_config.m_vertical.m_thickness;
            int horizontalBar = m_wave->m_barWidth;
            int verticalBar = m_wave->m_barHeight;
            m_wave->setHorizontalBar(0);
            m_wave->setVerticalBar(0);
            clearMemory(&rect, 0, sizeof(rect));
            rect.y = m_y;
            rect.width = corner;
            rect.height = m_height;
            m_wave->fillRect(0, &rect, m_config.m_cornerColor);
            CBrowserRect barRect;
            clearMemory(&barRect, 0, sizeof(barRect));
            barRect.x = corner;
            barRect.y = m_y;
            barRect.width = m_screenWidth - corner;
            barRect.height = m_height;
            m_wave->fillRect(0, &barRect, m_config.m_horizontal.m_color);
            m_wave->setHorizontalBar(horizontalBar);
            m_wave->setVerticalBar(verticalBar);
        } else {
            clearMemory(&rect, 0, sizeof(rect));
            rect.x = m_x;
            rect.y = m_y;
            rect.width = m_width;
            rect.height = m_height;
            m_wave->fillRect(0, &rect, m_config.m_horizontal.m_color);
        }
    } else {
        hbAssertFailed(104, s_file);
        trace.warning(s_clearNoWave);
    }
}

CHBBrowserHScrollbarAudi::CHBBrowserHScrollbarAudi(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                                   const CBrowserScrollbarConfig &config)
    : m_wave(wave), m_screenWidth(screenWidth), m_screenHeight(screenHeight), m_config(config), m_x(config.m_vertical.m_thickness),
      m_y(screenHeight - config.m_horizontal.m_thickness), m_width(screenWidth - config.m_vertical.m_thickness),
      m_height(config.m_horizontal.m_thickness),
      m_top(config.m_horizontal.m_top), m_bottom(config.m_horizontal.m_bottom), m_left(config.m_horizontal.m_left), m_right(config.m_horizontal.m_right),
      m_headSize(config.m_horizontal.m_headSize), m_minimumBodySize(config.m_horizontal.m_minimumBodySize), m_tailSize(config.m_horizontal.m_tailSize),
      m_start(m_x), m_markerLength(m_width), m_head(config.m_horizontal.m_headPicture),
      m_body(config.m_horizontal.m_bodyPicture), m_tail(config.m_horizontal.m_tailPicture), m_bodyPixels(0), m_bodyLength(0)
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

void CHBBrowserHScrollbarAudi::drawHead(int x, int y, int width, int height)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_drawHead, x, y, width, height);
    if (!m_wave) {
        hbAssertFailed(234, s_file);
    } else {
        CBrowserRect rect;
        rect.x = x;
        rect.y = y;
        rect.width = width;
        rect.height = height;
        m_wave->bitBlt(1, 0, 0, m_head.pixels(), 0, m_head.width(), m_head.height(), &rect);
    }
}

void CHBBrowserHScrollbarAudi::drawTail(int x, int y, int width, int height)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_drawTail, x, y, width, height);
    if (!m_wave) {
        hbAssertFailed(324, s_file);
    } else {
        CBrowserRect rect;
        rect.x = x;
        rect.y = y;
        rect.width = width;
        rect.height = height;
        m_wave->bitBlt(1, 0, 0, m_tail.pixels(), 0, m_tail.width(), m_tail.height(), &rect);
    }
}

void CHBBrowserHScrollbarAudi::createBody(int length)
{
    if (m_bodyPixels) {
        delete[] m_bodyPixels;
        m_bodyPixels = 0;
    }
    char *pixels = m_body.pixels();
    m_bodyPixels = new char[m_body.width() * m_body.height() * length * 4];
    if (m_bodyPixels) {
        int offset = 0;
        for (int row = 0; row < m_body.height(); row++) {
            int step = row * 4;
            for (int i = 0; i < length; i++) {
                copyMemory(m_bodyPixels + offset, pixels + step, 4);
                offset += 4;
            }
        }
    }
}

void CHBBrowserHScrollbarAudi::drawBody(int x, int y, int length)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_drawBody, x, y, length);
    if (!m_wave) {
        hbAssertFailed(267, s_file);
    } else {
        if (!m_bodyPixels || m_bodyLength != length) {
            m_bodyLength = length;
            createBody(length);
        }
        CBrowserPicture &picture = m_body;
        CBrowserRect rect;
        rect.x = x;
        rect.y = y;
        rect.width = picture.m_width * length;
        rect.height = picture.m_height;
        m_wave->bitBlt(1, 0, 0, m_bodyPixels, 0, rect.width, rect.height, &rect);
    }
}
