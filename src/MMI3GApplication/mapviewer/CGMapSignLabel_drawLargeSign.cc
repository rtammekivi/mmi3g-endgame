/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e _ZN13CGNameOutlineC1Ev=0x08cfc1a0 __udivsi3_i4=0x0804a33c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

extern "C" void *memset(void *data, int value, unsigned size);

class CGMapFont {
public:
    unsigned short height() const { return m_height; }

private:
    int m_0[6];
    unsigned short m_height;
};

class CGNameOutline {
public:
    CGNameOutline();
    void setFont(const CGMapFont *font) __asm__("FUN_08cfb654");
    void measure(const CHBString &text, CScreenRect *area, int flags) __asm__("FUN_08cfc1ec");

private:
    int m_0[10];
};

class CGMapFonts {
public:
    int count() const { return m_count; }
    const CGMapFont *const &operator[](int index) const __asm__("FUN_08d045fc");

private:
    int m_count;
    int m_4[4];
};

struct CGHighwaySign {
    enum { KeepsWidth = 3, AtRoad = 2, AtText = 1 };

    unsigned alignment() const { return m_flags & 7; }

    int m_0[3];
    CScreenRect m_rect;
    unsigned m_font;
    int m_color;
    unsigned m_flags;
    int m_isColorSet;
    int m_fontSize;
};

class CGHighwaySignStyleDB {
public:
    const CGMapJVLabelStyle *exitSign(unsigned type, int side, const CGImage **image, void *context) const __asm__("FUN_08d0441c");
    const CGImage *dividerImage(void *context) const __asm__("FUN_08d044a8");
    const CGImage *arrowImage(int side, void *context) const __asm__("FUN_08d044cc");
    const CGHighwaySign *bigSign(unsigned type, const CGImage **image, void *context) const __asm__("FUN_08d04544");
    const CGMapJVLabelStyle *smallSign(int type, const CHBString &text, const CHBString &shortText, const CGImage **image,
                                       void *context, unsigned *options) const __asm__("FUN_08d04740");
    int iconWidth(void *context, const CGHighwaySign &sign, const CGImage *icon) const __asm__("FUN_08d51a50");
    const CGMapFont *font(unsigned char fontIndex) const
    {
        int index = fontIndex;
        if (index >= m_fonts.count())
            index = 0;
        return m_fonts[index];
    }
    int arrowColumnSpace() const { return m_arrowColumnSpace; }
    int spacedHeight(unsigned line, int height) const
    {
        return line ? m_lineSpace + height : height;
    }

    int m_0[14];
    CScreenRect m_signArea;
    int m_lineSpace;
    int m_arrowSpace;
    int m_highArrow;
    int m_arrowColumnSpace;
    int m_arrowSignSpace;
    int m_lineHeight;
    int m_exitSignBottom;
    int m_minimumWidth;
    int m_isDay;
    const int *m_ignoredTypes;
    CGMapFonts m_fonts;
};

void drawText(const CHBString &text, const CGMapJVOverlay *overlay, const CGMapFont *font, CGLContext &context,
              const CScreenSize &size, int alignment) __asm__("FUN_08cf982c");
void breakLines(const CGMapFont *font, const CHBString *texts, unsigned char textAmount, CHBString *lines,
                unsigned char &lineAmount, int width, int isHyphenated) __asm__("FUN_08d51b5c");

class CGMapSignLabel {
public:
    virtual ~CGMapSignLabel();
    virtual void drawLabel(const CScreenPoint &position, const CGImage *image, const CGMapJVLabelStyle &style,
                           const CHBString &text) const;
    void drawLargeSign(CGLContext &context, const CGHighwaySignStyleDB &styles, const CScreenSize &size,
                       const CScreenRect &viewport, const CGMapManeuverState &state, int isDrawn, int &width, int &height)
        __asm__("FUN_08d53a90");

private:
    enum { LINES = 3, SIGN_LINES = 5, TRACE_INFO = 8 };

    CHBString m_streetName;
    CHBString m_exitName;
    CHBString m_directions[LINES];
    unsigned m_directionAmount;
    CHBString m_1c;
    CHBString m_exitText;
    CHBString m_roads[LINES];
    CHBString m_shortRoads[LINES];
    CHBString m_3c[LINES];
    CHBString m_48[LINES];
    unsigned short m_roadKinds[LINES];
    unsigned m_roadAmount;
    unsigned short m_signType;
};

extern const CHBTraceInfo traceDrawLargeSign __asm__("d_09d0f2b4");
extern const char s_exitDirections[] __asm__("s_09839570");
extern const char s_inFirstIf[] __asm__("s_098395ac");
extern const char s_exitDirection[] __asm__("s_098395b8");
extern const char s_highwaySign[] __asm__("s_098395d0");
extern const char s_notEnoughRoom[] __asm__("s_098395f0");
extern const char s_widthForSmallSigns[] __asm__("s_0983964c");
extern const char s_heightForSigns[] __asm__("s_09839678");
extern const char s_heightLeft[] __asm__("s_098396a8");
extern const char s_font[] __asm__("s_098396e0");
extern const char s_lineHeight[] __asm__("s_098396e8");
extern const char s_availableHeight[] __asm__("s_098396f8");
extern const char s_neededWidth[] __asm__("s_0983970c");
extern const char s_dontResize[] __asm__("s_0983971c");
extern const char s_totalSignWidth[] __asm__("s_09839738");
extern const char s_drawableWidth[] __asm__("s_09839760");
extern const char s_totalSignHeight[] __asm__("s_09839774");
extern const char s_textHeight[] __asm__("s_09839788");

enum { SideLeft = 0, SideBoth = 1, SideRight = 2 };

static inline int hasMore(unsigned lane, unsigned lanes, unsigned road, unsigned roads)
{
    return lane < lanes || road < roads;
}

static inline int hasLabel(const CGImage *image, const CGMapJVLabelStyle *style)
{
    return image && style;
}

void CGMapSignLabel::drawLargeSign(CGLContext &context, const CGHighwaySignStyleDB &styles, const CScreenSize &size,
                                   const CScreenRect &viewport, const CGMapManeuverState &state, int isDrawn, int &width,
                                   int &height)
{
    CHBTrace trace(&traceDrawLargeSign);
    trace.info(s_exitDirections, m_directionAmount, m_directions[0].isEmpty());
    if (m_directionAmount && m_directions[0].length()) {
        trace.info(s_inFirstIf);
        if (trace.isEnabled(TRACE_INFO)) {
            for (unsigned i = 0; i < m_directionAmount; i++)
                trace.info(s_exitDirection, i, m_directions[i].c_str());
        }
        const int signSpace = styles.m_arrowSignSpace;
        const CGImage *image = 0;
        const CGHighwaySign *sign = styles.bigSign(m_signType, &image, &context);
        trace.info(s_highwaySign, sign, m_signType);
        if (sign && image) {
            const CScreenRect &area = styles.m_signArea;
            CScreenPoint position(area.position().x(), area.position().y());
            CScreenPoint exitPosition(position);
            const CGImage *exitImage = 0;
            const CGMapJVLabelStyle *exitSign = 0;
            if (m_exitText.length())
                exitSign = styles.exitSign(m_signType, state.m_kind, &exitImage, &context);
            if (sign->alignment() == 0 && exitImage)
                position.m_y = exitPosition.y() + exitImage->height();
            const CGImage *arrow = styles.arrowImage(state.m_kind, &context);
            const CGMapJVLabelStyle *signs[LINES];
            const CGImage *images[LINES];
            unsigned options[LINES];
            memset(signs, 0, sizeof(signs));
            memset(images, 0, sizeof(images));
            memset(options, 0, sizeof(options));
            unsigned i = 0;
            int availableHeight = sign->m_rect.size().m_height;
            const CScreenSize &textSize = sign->m_rect.size();
            int arrowHeight = 0;
            if (arrow)
                arrowHeight = arrow->height();
            const CGImage *divider = 0;
            if (sign->alignment() == CGHighwaySign::AtText)
                divider = styles.dividerImage(&context);
            unsigned signAmount = m_roadAmount;
            if (signAmount < state.m_laneAmount - 1U)
                signAmount = state.m_laneAmount - 1;
            if (signAmount > (unsigned)state.m_laneAmount)
                signAmount = state.m_laneAmount;
            int drawableWidth = sign->m_rect.size().width();
            int smallWidth = 0;
            unsigned lanes = state.m_laneAmount;
            const int availableWidth = drawableWidth - styles.iconWidth(&context, *sign, exitImage);
            if (arrow) {
                int amount = state.m_laneAmount;
                do {
                    smallWidth = arrow->width() * amount + signSpace * (amount - 1);
                    if (smallWidth <= availableWidth)
                        break;
                    amount--;
                } while (amount > 0);
                lanes = amount;
            }
            int widthLeft = availableWidth - smallWidth;
            if (!m_roadAmount) {
                smallWidth += styles.arrowColumnSpace() * (state.m_laneAmount - 1);
            } else {
                for (; i < signAmount && m_roadAmount; i++) {
                    signs[i % m_roadAmount] = styles.smallSign(m_roadKinds[i % m_roadAmount], m_roads[i % m_roadAmount],
                                                               m_shortRoads[i % m_roadAmount], &images[i % m_roadAmount],
                                                               &context, &options[i % m_roadAmount]);
                    const int isMissing = !signs[i % m_roadAmount] && i;
                    if (isMissing) {
                        const int isPossible = lanes > 2 && lanes > i;
                        if (isPossible) {
                            signs[i % m_roadAmount] = signs[(i - 1) % m_roadAmount];
                            images[i % m_roadAmount] = images[(i - 1) % m_roadAmount];
                            m_roads[i % m_roadAmount] = m_roads[(i - 1) % m_roadAmount];
                            m_shortRoads[i % m_roadAmount] = m_shortRoads[(i - 1) % m_roadAmount];
                            options[i % m_roadAmount] = options[(i - 1) % m_roadAmount];
                        }
                    }
                    if (signs[i % m_roadAmount] && images[i % m_roadAmount]) {
                        const int signWidth = images[i % m_roadAmount]->width() + signSpace;
                        if (signWidth > widthLeft) {
                            trace.info(s_notEnoughRoom, state.m_laneAmount, signAmount, lanes, i);
                            signAmount = i;
                            break;
                        }
                        if (images[i % m_roadAmount]->height() > (unsigned short)arrowHeight)
                            arrowHeight = images[i % m_roadAmount]->height();
                        smallWidth += signWidth;
                        widthLeft -= signWidth;
                    } else {
                        signAmount--;
                        if (state.m_laneAmount - 1U > signAmount)
                            smallWidth += styles.m_arrowColumnSpace;
                    }
                }
            }
            trace.info(s_widthForSmallSigns, smallWidth, widthLeft);
            if (styles.m_highArrow)
                arrowHeight = styles.m_highArrow;
            availableHeight -= arrowHeight;
            trace.info(s_heightForSigns, arrowHeight, availableHeight);
            availableHeight -= styles.m_arrowSpace;
            trace.info(s_heightLeft, availableHeight);
            const CGMapFont *font = styles.font(sign->m_font);
            trace.info(s_font, sign->m_font, font);
            int neededWidth = smallWidth;
            CGNameOutline outline;
            outline.setFont(font);
            CHBString lines[SIGN_LINES];
            unsigned char lineAmount = SIGN_LINES;
            if (font)
                breakLines(font, m_directions, m_directionAmount, lines, lineAmount, availableWidth, 1);
            int iconWidth;
            int drawnLines = 0;
            CScreenRect lineAreas[SIGN_LINES];
            if (font) {
                for (i = 0; i < lineAmount; i++) {
                    outline.measure(lines[i], &lineAreas[i], 0);
                    const int textHeight = lineAreas[i].size().height();
                    int lineHeight = i ? styles.m_lineSpace + textHeight : textHeight;
                    if (styles.m_lineHeight) {
                        lineHeight = styles.spacedHeight(i, styles.m_lineHeight);
                        lineAreas[i].setHeight(lineHeight);
                    }
                    trace.info(s_lineHeight, lineHeight);
                    if (availableHeight < lineHeight)
                        break;
                    drawnLines++;
                    if (lineAreas[i].size().width() > neededWidth)
                        neededWidth = lineAreas[i].size().width();
                    availableHeight -= lineHeight;
                    trace.info(s_availableHeight, availableHeight);
                }
            }
            iconWidth = styles.iconWidth(&context, *sign, exitImage);
            neededWidth += iconWidth;
            trace.info(s_neededWidth, neededWidth);
            if (sign->m_flags >> CGHighwaySign::KeepsWidth & 1) {
                trace.info(s_dontResize);
                neededWidth = sign->m_rect.size().width();
            }
            int minimumWidth = styles.m_minimumWidth;
            if (minimumWidth > neededWidth) {
                if (minimumWidth > sign->m_rect.size().width())
                    minimumWidth = sign->m_rect.size().width();
                neededWidth = minimumWidth;
            }
            const int pixelsToRemove = sign->m_rect.size().width() - neededWidth;
            width = image->width();
            trace.info(s_totalSignWidth, width, pixelsToRemove);
            if (pixelsToRemove > 0) {
                width = image->width() - pixelsToRemove;
                drawableWidth -= pixelsToRemove;
            }
            trace.info(s_drawableWidth, drawableWidth);
            if (state.m_kind == SideRight)
                position.m_x = area.position().x() + area.size().width() - width;
            else if (state.m_kind == SideLeft)
                position.m_x = area.position().x() + (area.size().width() - width) / 2;
            height = image->height() - availableHeight;
            trace.info(s_totalSignHeight, height);
            const int top = height / 2;
            const int bottom = height - top;
            const int left = width / 2;
            const int right = width - left;
            if (isDrawn) {
                if (sign->alignment() == 0 && hasLabel(exitImage, exitSign)) {
                    exitPosition.m_x = position.x() + (width - exitImage->width()) / 2;
                    drawLabel(exitPosition, exitImage, *exitSign, m_exitText);
                } else if ((sign->alignment() >> 2 & 1 || sign->alignment() >> 1 & 1) && hasLabel(exitImage, exitSign)) {
                    if (state.m_kind == SideBoth && sign->alignment() >> 2 & 1)
                        exitPosition.m_x = area.position().x();
                    else
                        exitPosition.m_x = area.position().x() + area.size().width() - exitImage->width();
                    exitPosition.m_y = viewport.size().height()
                        - (area.position().y() + exitImage->height() + styles.m_exitSignBottom);
                    drawLabel(exitPosition, exitImage, *exitSign, m_exitText);
                }
                context.drawImage(size, image, CScreenRect(position, CScreenSize(left, top)), CScreenPoint(0, 0), CGColor(0), 1);
                context.drawImage(size, image, CScreenRect(position + CScreenPoint(0, top), CScreenSize(left, bottom)),
                                  CScreenPoint(0, image->height() - bottom), CGColor(0), 1);
                context.drawImage(size, image, CScreenRect(position + CScreenPoint(left, 0), CScreenSize(right, top)),
                                  CScreenPoint(image->width() - right, 0), CGColor(0), 1);
                context.drawImage(size, image, CScreenRect(position + CScreenPoint(left, top), CScreenSize(right, bottom)),
                                  CScreenPoint(image->width() - right, image->height() - bottom), CGColor(0), 1);
                CGMapJVOverlay text;
                text.m_rect = sign->m_rect;
                text.m_rect.setPosition(position + sign->m_rect.position());
                const CGMapFont *textFont = styles.font(sign->m_font);
                if (textFont) {
                    text.m_rect.setHeight(textFont->height());
                    trace.info(s_textHeight, textFont->height());
                }
                for (unsigned char line = 0; line < drawnLines; line++) {
                    text.m_rect.setWidth(drawableWidth - iconWidth);
                    if (styles.m_lineHeight) {
                        CScreenSize &lineSize = lineAreas[line].m_size;
                        if (lineSize.m_height != styles.m_lineHeight) {
                            lineSize.m_height = styles.m_lineHeight;
                            lineAreas[line].normalize();
                        }
                    }
                    text.m_rect.setPosition(text.m_rect.position() + CScreenPoint(iconWidth, 0));
                    text.m_configuration = sign->m_font;
                    text.m_color = sign->m_color;
                    text.m_isColorSet = sign->m_isColorSet;
                    text.m_fontSize = sign->m_fontSize;
                    drawText(lines[line], &text, styles.font(sign->m_font), context, size, 0);
                    text.m_rect.setPosition(text.m_rect.position()
                                            + CScreenPoint(-iconWidth, lineAreas[line].size().height()
                                                               + (line < drawnLines - 1 ? styles.m_lineSpace
                                                                                        : styles.m_arrowSpace)));
                }
                if (sign->alignment() == CGHighwaySign::AtText && hasLabel(exitImage, exitSign)) {
                    if (divider) {
                        context.drawImage(size, divider,
                                          CScreenRect(position + CScreenPoint(sign->m_rect.position().x() + iconWidth - divider->width(), 0),
                                                      CScreenSize(divider->width(), top)),
                                          CScreenPoint(0, 0), CGColor(sign->m_color), 1);
                        context.drawImage(size, divider,
                                          CScreenRect(position + CScreenPoint(sign->m_rect.position().x() + iconWidth - divider->width(), top),
                                                      CScreenSize(divider->width(), bottom)),
                                          CScreenPoint(0, divider->height() - bottom), CGColor(sign->m_color), 1);
                    }
                    exitPosition = position + CScreenPoint(0, -(exitImage->height() / 2))
                        + CScreenPoint(sign->m_rect.position().x(),
                                       sign->m_rect.position().y()
                                           + (textSize.height() - (image->height() - height)) / 2);
                    drawLabel(exitPosition, exitImage, *exitSign, m_exitText);
                }
                drawableWidth -= iconWidth;
                const CScreenRect signRect(CScreenPoint(position.x() + sign->m_rect.position().x() + iconWidth,
                                                        text.m_rect.position().y()),
                                           CScreenSize(drawableWidth, arrowHeight));
                int isArrow = 0;
                if (state.m_kind == SideBoth || (unsigned)state.m_laneAmount > signAmount)
                    isArrow = 1;
                int x = position.x() + sign->m_rect.position().x() + iconWidth + (drawableWidth - smallWidth) / 2;
                unsigned lane = 0;
                unsigned road = 0;
                while (hasMore(lane, state.m_laneAmount, road, signAmount)) {
                    if (isArrow) {
                        const int hasArrow = arrow && lane < lanes;
                        if (hasArrow) {
                            const CScreenPoint target(x, signRect.position().y()
                                                             + (signRect.size().height() - arrow->height()) / 2);
                            context.drawImage(size, arrow, CScreenRect(target, CScreenSize(arrow->width(), arrow->height())),
                                              CScreenPoint(0, 0), CGColor(sign->m_color), 1);
                            x += arrow->width() + signSpace;
                        }
                        lane++;
                    } else {
                        if (road < signAmount && m_roadAmount && signs[road % m_roadAmount] && images[road % m_roadAmount]) {
                            const int y = signRect.position().y()
                                + (signRect.size().height() - images[road % m_roadAmount]->height()) / 2;
                            const CScreenPoint target(x, y);
                            drawLabel(target, images[road % m_roadAmount], *signs[road % m_roadAmount],
                                      options[i % m_roadAmount] & 1 ? m_shortRoads[road % m_roadAmount]
                                                                    : m_roads[road % m_roadAmount]);
                            x += images[road % m_roadAmount]->width() + signSpace;
                        } else {
                            x += styles.m_arrowColumnSpace;
                        }
                        road++;
                    }
                    isArrow ^= 1;
                }
            }
        }
    }
}
