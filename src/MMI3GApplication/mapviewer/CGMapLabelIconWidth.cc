/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
class CGMapImage {
public:
    static const CGMapImage *spacer() __asm__("FUN_08d044a8");
    int width() const __asm__("FUN_08d0f238");
};

struct CGMapLabelStyle {
    enum { IconLeft = 1 };

    unsigned alignment() const { return m_flags & 7; }

    int m_0[9];
    unsigned m_flags;
};

class CGMapLabelPainter {
public:
    int iconWidth(int configuration, const CGMapLabelStyle &style, const CGMapImage *icon) const __asm__("FUN_08d51a50");
};

enum { ICON_MARGIN = 5 };

static inline int hasIcon(const CGMapLabelStyle &style, const CGMapImage *icon)
{
    return style.alignment() == CGMapLabelStyle::IconLeft & (icon != 0);
}

int CGMapLabelPainter::iconWidth(int configuration, const CGMapLabelStyle &style, const CGMapImage *icon) const
{
    int width = 0;
    if (hasIcon(style, icon)) {
        const CGMapImage *spacer = CGMapImage::spacer();
        width = icon->width();
        if (!spacer)
            width += ICON_MARGIN;
        else
            width += spacer->width();
    }
    return width;
}
