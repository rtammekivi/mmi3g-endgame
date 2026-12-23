/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGNameColorC1Ej=0x08cf939e _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CGMapStyleOutline.h"
#include "CGMapStylePoint.h"

extern const char mapStyleTmcStreetFile[] __asm__("s_099fcad4");

#pragma interface
class CGMapPathBrush {
public:
    virtual ~CGMapPathBrush();
    virtual void draw(const CScreenPoint &position, int index);
};

class CGMapImageDevice {
public:
    void drawImage(const CScreenSize &screen, CGMapNameIcon *image, const CScreenRect &target, const CScreenPoint &source, const CGNameColor &color,
                   int isBlended) __asm__("FUN_08d09450");
};

class CGMapMarkerBrush : public CGMapPathBrush {
public:
    virtual void draw(const CScreenPoint &position, int index) __asm__("FUN_0927642c");

private:
    CGMapImageDevice *m_device;
    const CScreenSize *m_screen;
    SGMapNameImages *m_images;
    CGMapDrawContext *m_context;
    const SGMapStyleAnimationFrame *m_frames;
    int m_frameCount;
};

void CGMapMarkerBrush::draw(const CScreenPoint &position, int index)
{
    int frame = m_frameCount - index - 1;
    if (!m_frames) {
        hbAssertFailed(45, mapStyleTmcStreetFile);
        return;
    }
    if (frame < 0) {
        hbAssertFailed(46, mapStyleTmcStreetFile);
        return;
    }
    if (frame >= m_frameCount) {
        hbAssertFailed(47, mapStyleTmcStreetFile);
        return;
    }
    CGMapNameIcon *icon = m_images->icon(m_frames[frame].m_icon, m_context);
    if (icon) {
        CScreenPoint offset(-(icon->width() / 2), -(icon->height() / 2));
        m_device->drawImage(*m_screen, icon, CScreenRect(CScreenPoint(position.m_x + offset.m_x, position.m_y + offset.m_y), CScreenSize(0, 0)),
                            CScreenPoint(0, 0), CGNameColor(0), 1);
    }
}
