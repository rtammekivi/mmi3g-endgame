/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CGColorC1Ei=0x08cf939e */
#include "CGMapJVRenderer.h"

const CGImage *loadStyleImage(CGMapStyleImages *const *images, unsigned image, void *context,
                              const CGMapStylePath *path) __asm__("FUN_08d2012c");
CScreenRect &unite(CScreenRect &rect, const CScreenRect &other) __asm__("FUN_08cf9dd0");

class CGMapRGSStyleDB {
public:
    enum Bargraph { BarStacked = 1, BarSteps = 2, BarStackedInverted = 3 };

    const CGImage *barImage(unsigned index, CGLContext &context) const
    {
        const CGImage *image = 0;
        if (m_barImages && index < m_barImageAmount)
            image = loadStyleImage(&m_provider->m_images, m_barImages[index], &context, &m_provider->m_path);
        return image;
    }

    void *m_vtable;
    CGMapStyleProvider *m_provider;
    int m_8[21];
    unsigned char m_bargraph;
    CScreenRect m_signArea;
    CScreenPoint m_barPosition;
    CScreenPoint m_barOffset;
    unsigned short m_barBackground;
    CScreenPoint m_barBackgroundPosition;
    const int *m_barImages;
    unsigned m_barImageAmount;
};

class CGMapBargraphDrawer {
public:
    void draw(const CGMapRGSStyleDB &style, CGLContext &context, const CScreenSize &size, int value,
              const CScreenPoint &position, CScreenRect &area) __asm__("FUN_08d521c4");
};

inline void drawBlended(CGLContext &context, const CScreenSize &size, const CGImage *image, const CScreenRect &rect,
                        const CScreenPoint &origin)
{
    context.drawImage(size, image, rect, origin, CGColor(0), 1);
}

void CGMapBargraphDrawer::draw(const CGMapRGSStyleDB &style, CGLContext &context, const CScreenSize &size, int value,
                               const CScreenPoint &position, CScreenRect &area)
{
    enum { FullValue = 255 };

    const CGImage *background = 0;
    CScreenPoint target(0, 0);
    if (style.m_bargraph == CGMapRGSStyleDB::BarSteps) {
        target = style.m_barBackgroundPosition;
        background = loadStyleImage(&style.m_provider->m_images, style.m_barBackground, &context,
                                    &style.m_provider->m_path);
        if (background) {
            target = position + target;
            drawBlended(context, size, background,
                        CScreenRect(target, CScreenSize(background->width(), background->height())), CScreenPoint(0, 0));
            area = CScreenRect(target, CScreenSize(background->width(), background->height()));
        }
        if (style.m_barImageAmount) {
            const unsigned index = value * (int)style.m_barImageAmount / FullValue;
            const CGImage *bar = style.barImage(index, context);
            const CScreenPoint *offset = &style.m_barPosition;
            const int isComplete = bar && offset;
            if (isComplete) {
                target = position + *offset;
                drawBlended(context, size, bar,
                            CScreenRect(target, CScreenSize(bar->width(), bar->height())), CScreenPoint(0, 0));
                unite(area, CScreenRect(target, CScreenSize(bar->width(), bar->height())));
            }
        }
    }
    switch (style.m_bargraph) {
    case CGMapRGSStyleDB::BarStacked:
    case CGMapRGSStyleDB::BarStackedInverted: {
        const CGImage *frame = style.barImage(0, context);
        const CGImage *bar = style.barImage(1, context);
        const CGImage *top = style.barImage(2, context);
        const CScreenPoint *offset = &style.m_barPosition;
        const int hasBar = frame && bar;
        if (!hasBar)
            return;
        const int hasTop = top && offset;
        if (hasTop) {
            area = CScreenRect(position + *offset, CScreenSize(frame->width(), frame->height()));
            if (style.m_bargraph == CGMapRGSStyleDB::BarStackedInverted)
                value = FullValue - value;
            target = position + *offset;
            drawBlended(context, size, frame,
                        CScreenRect(target, CScreenSize(frame->width(), frame->height())), CScreenPoint(0, 0));

            const int height = bar->height() + top->height();
            int length = height * (FullValue - value) / FullValue;
            if (length <= 0)
                return;
            const CScreenPoint *barOffset = &style.m_barOffset;
            int y = position.m_y + barOffset->m_y + height - length;
            target = CScreenPoint(position.m_x + barOffset->m_x, y);
            drawBlended(context, size, top,
                        CScreenRect(target, CScreenSize(top->width(), top->height())), CScreenPoint(0, 0));
            y += top->height();
            length -= top->height();
            if (length > 0) {
                target = CScreenPoint(position.m_x + barOffset->m_x, y);
                drawBlended(context, size, bar, CScreenRect(target, CScreenSize(bar->width(), length)),
                            CScreenPoint(0, bar->height() - length));
            }
        }
        break;
    }
    }
}
