/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e _ZN7CGColorC1Effff=0x08cf9324 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

void drawText(const CHBString &text, const CGMapJVOverlay *overlay, const CGMapFont *font, CGLContext &context,
              const CScreenSize &size, int alignment) __asm__("FUN_08cf982c");
void drawText(const CHBString &text, const CGMapJVOverlay *overlay, const CGMapStyleDB &styles, CGLContext &context,
              const CScreenSize &size, int alignment) __asm__("FUN_08cf9a44");

extern const CHBTraceInfo traceDrawOverlapPlusRest __asm__("d_09a6c51c");

inline void CGMapJVRenderer::drawLabelText(const CScreenPoint &position, const CGMapJVLabelStyle &style,
                                           const CHBString &text)
{
    CGMapJVOverlay overlay;
    overlay.m_rect = CScreenRect(style.m_offset + position, style.m_size);
    overlay.m_configuration = style.m_configuration;
    overlay.m_color = style.m_color;
    overlay.m_isColorSet = 1;
    overlay.m_fontSize = 16;
    drawText(text, &overlay, m_styles.font(overlay.m_configuration), m_context, m_size, 0);
}

void CGMapJVRenderer::drawLabel(const CScreenPoint &position, const CGImage *image, const CGMapJVLabelStyle &style,
                                const CHBString &text)
{
    drawImageAt(image, position);
    drawLabelText(position, style, text);
}

void CGMapJVRenderer::drawDistance()
{
    if ((m_hasDistance && m_distance >= 0) || (m_isTextSet && !m_text.isEmpty())) {
        const CGMapJVOverlay *overlay = m_styles.distanceOverlay();
        CHBString text(m_text);
        if (!m_isTextSet)
            m_client->formatDistance(m_distance, m_metricSystem, text);
        if (overlay && text.length()) {
            if (overlay->m_image) {
                const CGImage *image = m_styles.loadNamedImage(overlay->m_image, &m_context);
                if (image) {
                    m_context.drawImage(m_size, image, CScreenRect(overlay->m_imagePosition, CScreenSize(image->width(), image->height())),
                                        CScreenPoint(0, 0), CGColor(0), 1);
                }
            }
            drawText(text, overlay, m_styles, m_context, m_size, 3);
        }
    }
}

void CGMapJVRenderer::drawImage(const CGImage *image, int x, int y)
{
    CScreenRect bounds;
    m_images.getBounds(&bounds);
    drawImageAt(image, bounds.m_position.m_x + x, bounds.m_position.m_y + y);
}

void CGMapJVRenderer::drawOverlapPlusRest()
{
    CHBTrace trace(&traceDrawOverlapPlusRest);
    CScreenPoint position(0, 0);
    const CGImage *image = m_styles.loadImage(&position, &m_context);
    if (image) {
        m_context.drawImage(m_size, image, CScreenRect(position, CScreenSize(image->width(), image->height())),
                            CScreenPoint(0, 0), CGColor(0), 1);
    }
    const CGMapJVOverlay *title = m_styles.titleOverlay();
    if (title && m_styleName.length())
        drawText(m_styleName, title, m_styles.font(title->m_configuration), m_context, m_size, 3);
    drawDistance();
    if (m_isManeuverValid)
        drawManeuver(m_styles, m_context, m_size, m_maneuver, CScreenPoint(0, 0),
                     CScreenRect(CScreenPoint(0, 0), CScreenSize(0, 0)));
    if (m_images.hasImages())
        m_images.draw(this);
    if (m_styles.overlay())
        drawOverlay(m_styles, m_context, m_size, 0);
}
