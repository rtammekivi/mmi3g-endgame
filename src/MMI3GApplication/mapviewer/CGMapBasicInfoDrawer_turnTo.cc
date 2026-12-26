/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

struct CGMapTurnToItem {
    CGMapTurnToItem() : m_type(-1), m_line(0), m_flags(0), m_image(0), m_offset(0), m_style(0) {}

    int m_type;
    unsigned m_line;
    unsigned m_flags;
    const CGImage *m_image;
    CHBString m_text;
    int m_offset;
    const CGMapJVLabelStyle *m_style;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void addTurnToText(const CGMapStyleDB &styles, const CHBString &text, const CGMapTurnToSymbol &symbol, CGMapTurnToItem *items,
                   const CGMapJVOverlay *overlay, unsigned &line, unsigned &amount, int &offset) __asm__("FUN_08d52a30");
void drawText(const CHBString &text, const CGMapJVOverlay *overlay, const CGMapFont *font, CGLContext &context,
              const CScreenSize &size, CScreenRect *area, const CScreenRect *limit) __asm__("FUN_08cf9e5c");
void drawLabel(CGLContext &context, const CScreenSize &size, const CGMapStyleDB &styles, const CScreenPoint &position,
               const CGImage *image, const CGMapJVLabelStyle &style, const CHBString &text) __asm__("FUN_08d52784");
void drawTurntoInfo(const CGMapStyleDB &styles, CGLContext &context, const CScreenSize &size, CScreenRect *area, int nameAmount,
                    const CHBString *names, const CHBString &exitName, unsigned roadAmount, const unsigned short *roadKinds,
                    const CHBString *roads, const CHBString *symbolNames, const CHBString &title, const unsigned short &exitKind,
                    const CHBString *directions) __asm__("FUN_08d52c2c");

extern const CHBTraceInfo traceDrawTurntoInfo __asm__("d_09d0f2cc");
extern const char itemFormat[] __asm__("s_098394dc");
extern const char exitSymbolBitmap[] __asm__("s_09839504");
extern const char streetsign[] __asm__("s_09839518");
extern const char neededLinesFormat[] __asm__("s_09839524");
extern const char basicInfoDrawerFile[] __asm__("s_09839534");
extern const char drawnItemFormat[] __asm__("s_09839550");

enum TurnToSymbol {
    SymbolTitle = 3,
    SymbolExit = 4,
    SymbolName = 5,
    SymbolRoad1 = 13,
    SymbolRoad2 = 14,
    SymbolRoad3 = 15,
    SymbolText1 = 18,
    SymbolText2 = 19,
    SymbolText3 = 20
};

enum { ReplacesTitle = 0x10, HidesDirection = 0x800, MaximumLines = 3, MaximumItems = 9 };

static inline const CGImage *loadTurnToImage(const CGMapStyleDB &styles, CScreenPoint *position, CGLContext &context)
{
    const CGImage *image = 0;
    if (styles.m_turnToImage) {
        image = loadStyleImage(&styles.m_provider->m_images, styles.m_turnToImage->m_name, &context, &styles.m_provider->m_path);
        *position = styles.m_turnToImage->m_position;
    }
    return image;
}

static inline const CGMapTurnToSymbol *turnToSymbols(const CGMapStyleDB &styles, unsigned *amount)
{
    *amount = styles.m_maneuver.m_symbolAmount;
    return styles.m_maneuver.m_symbols;
}

static inline const CGMapJVOverlay *findOverlay(const CGMapStyleDB &styles, unsigned lines)
{
    const CGMapJVOverlay *overlay = 0;
    if (styles.m_overlays) {
        if (!styles.m_overlayOrder) {
            overlay = styles.m_overlays;
        } else {
            if (lines > styles.m_overlayAmount)
                lines = styles.m_overlayAmount;
            overlay = &styles.m_overlays[styles.m_overlayOrder[lines - 1]];
        }
    }
    return overlay;
}

void drawTurntoInfo(const CGMapStyleDB &styles, CGLContext &context, const CScreenSize &size, CScreenRect *area, int nameAmount,
                    const CHBString *names, const CHBString &exitName, unsigned roadAmount, const unsigned short *roadKinds,
                    const CHBString *roads, const CHBString *symbolNames, const CHBString &title, const unsigned short &exitKind,
                    const CHBString *directions)
{
    CHBTrace trace(&traceDrawTurntoInfo);
    const unsigned maximumLines = styles.m_overlayAmount;
    unsigned symbolAmount;
    const CGMapTurnToSymbol *symbols = turnToSymbols(styles, &symbolAmount);
    const CGMapJVOverlay *overlay = findOverlay(styles, 1);
    CScreenPoint origin(0, 0);
    const int isShown = maximumLines && overlay;
    if (isShown) {
        unsigned line = 0;
        unsigned char i = 0;
        CGMapTurnToItem items[MaximumItems];
        unsigned amount = 0;
        int showsTitle = 1;
        for (; i < symbolAmount; i++) {
            if (symbols[i].m_flags >> 4 & 1) {
                if (symbols[i].m_type == SymbolRoad1) {
                    const int hasRoads = roads && roadKinds;
                    if (hasRoads && roads[0].length()) {
                        const int hasKind = roadKinds[0] && roadAmount;
                        if (hasKind)
                            showsTitle = 0;
                    }
                } else if (symbols[i].m_type == SymbolName) {
                    for (int j = nameAmount - 1; j >= 0; j--) {
                        if (names && names[j].length()) {
                            showsTitle = 0;
                            break;
                        }
                    }
                }
            }
        }
        i = 0;
        int offset = 0;
        for (; i < symbolAmount; i++) {
            items[amount].m_line = line;
            trace.info(itemFormat, symbols[i].m_type, offset, amount);
            switch (symbols[i].m_type) {
            case SymbolExit:
                if (exitName.length() && amount < MaximumItems) {
                    items[amount].m_style = styles.getSign(exitName, &items[amount].m_image, exitKind, exitSymbolBitmap, &context,
                                                           items[amount].m_flags);
                    if (items[amount].m_style && items[amount].m_image) {
                        if (offset)
                            offset += symbols[i].m_spacing;
                        items[amount].m_offset = offset;
                        items[amount].m_type = SymbolExit;
                        items[amount].m_text = exitName;
                        offset += items[amount].m_image->width();
                        amount++;
                    }
                }
                break;
            case SymbolText1:
            case SymbolText2:
            case SymbolText3: {
                const int isPossible = symbolNames && amount < MaximumItems;
                if (isPossible) {
                    unsigned index = 0;
                    if (symbols[i].m_type == SymbolText2)
                        index = 1;
                    if (symbols[i].m_type == SymbolText3)
                        index = 2;
                    if (index < roadAmount && symbolNames[index].length())
                        addTurnToText(styles, symbolNames[index], symbols[i], items, overlay, line, amount, offset);
                }
                break;
            }
            case SymbolRoad1:
            case SymbolRoad2:
            case SymbolRoad3: {
                int index = 0;
                if (symbols[i].m_type == SymbolRoad2)
                    index = 1;
                if (symbols[i].m_type == SymbolRoad3)
                    index = 2;
                const int hasRoads = roads && roadKinds;
                if (hasRoads && roads[index].length()) {
                    const int hasKind = roadKinds[index] && roadAmount;
                    if (hasKind) {
                        if (offset)
                            offset += symbols[i].m_spacing;
                        items[amount].m_offset = offset;
                        items[amount].m_text = roads[index];
                        const int showsDirection = (symbols[i].m_flags >> 11 ^ 1) & 1 & (directions != 0);
                        if (showsDirection) {
                            CHBString &target = items[amount].m_text;
                            CHBString text(directions[index]);
                            text += target;
                            target = text;
                        }
                        const CGImage *image = 0;
                        const CGMapJVLabelStyle *style = styles.getSign(items[amount].m_text, &image, roadKinds[index], streetsign,
                                                                        &context, items[amount].m_flags);
                        if (style && image && amount < MaximumItems) {
                            items[amount].m_flags = 0;
                            items[amount].m_style = style;
                            items[amount].m_image = image;
                            items[amount].m_type = symbols[i].m_type;
                            offset += items[amount].m_image->width();
                            amount++;
                        }
                    }
                }
                break;
            }
            case SymbolTitle:
            case SymbolName:
                if (amount < MaximumItems) {
                    CHBString text;
                    const int isName = symbols[i].m_type == SymbolName && names;
                    if (isName && names[0].length() && nameAmount)
                        text = names[0];
                    if (symbols[i].m_type == SymbolTitle && title.length() && showsTitle)
                        text = title;
                    if (text.length())
                        addTurnToText(styles, text, symbols[i], items, overlay, line, amount, offset);
                }
                break;
            }
        }
        unsigned lines = line + 1;
        if (lines > maximumLines)
            lines = maximumLines;
        trace.info(neededLinesFormat, lines);
        const CGMapJVOverlay *overlays = 0;
        if (styles.m_overlays) {
            if (!styles.m_overlayOrder) {
                overlays = styles.m_overlays;
            } else {
                if (lines > styles.m_overlayAmount)
                    lines = styles.m_overlayAmount;
                overlays = &styles.m_overlays[styles.m_overlayOrder[lines - 1]];
            }
        }
        if (overlays) if (lines) {
            const CGImage *image = loadTurnToImage(styles, &origin, context);
            if (image) {
                const CScreenRect &rect = overlays->m_rect;
                const CScreenPoint position = CScreenPoint(rect.m_position.m_x,
                                                           (rect.m_position.m_y + rect.m_size.m_height + rect.m_position.m_y) / 2)
                    - origin;
                context.drawImage(size, image, CScreenRect(position, CScreenSize(image->width(), image->height())),
                                  CScreenPoint(0, 0), CGColor(0), 1);
            }
            CScreenRect areas[MaximumLines];
            if (lines > MaximumLines)
                hbAssertFailed(646, basicInfoDrawerFile);
            for (i = 0; i < lines; i++)
                areas[i] = overlays[i].m_rect;
            for (i = 0; i < amount; i++) {
                const CScreenRect &lineArea = areas[items[i].m_line];
                trace.info(drawnItemFormat, items[i].m_line, items[i].m_type, items[i].m_offset);
                switch (items[i].m_type) {
                case SymbolExit:
                case SymbolRoad1:
                case SymbolRoad2:
                case SymbolRoad3:
                    if (items[i].m_style && items[i].m_image) {
                        const CScreenPoint position(lineArea.m_position.m_x + items[i].m_offset,
                                                    (lineArea.m_position.m_y + lineArea.m_size.m_height + lineArea.m_position.m_y
                                                     - items[i].m_image->height()) >> 1);
                        drawLabel(context, size, styles, position, items[i].m_image, *items[i].m_style, items[i].m_text);
                    }
                    break;
                case SymbolTitle:
                case SymbolName:
                case SymbolText1:
                case SymbolText2:
                case SymbolText3: {
                    CScreenRect drawn;
                    CGMapJVOverlay text(overlays[items[i].m_line]);
                    const CGMapFont *font = styles.textFont(text.m_configuration);
                    if (font) {
                        text.m_rect = lineArea;
                        text.m_rect.setPosition(CScreenPoint(text.m_rect.m_position.m_x + items[i].m_offset, text.m_rect.m_position.m_y));
                        text.m_rect.setWidth(text.m_rect.m_size.m_width - items[i].m_offset);
                        drawText(items[i].m_text, &text, font, context, size, &drawn, &text.m_rect);
                    }
                    break;
                }
                }
            }
        }
    }
}
