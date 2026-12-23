#ifndef CGMAPSTYLETMC_H
#define CGMAPSTYLETMC_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleTmcEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStylePosition m_anchor;
    unsigned m_icon;
    SGMapStylePosition m_grayAnchor;
    unsigned m_grayIcon;
    SGMapStylePosition m_selectedAnchor;
    unsigned m_selectedIcon;
    int m_animation;
    unsigned m_flags;
    int m_52;
};

class CGMapStyleTMC : public CGMapStylePoint {
public:
    CGMapStyleTMC(CGMapPointContext *context, int id);
    virtual ~CGMapStyleTMC();
    int iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor, int isOnRoute) __asm__("FUN_09279d34");
    CGMapStyleTexture *acquireIcon(SGMapPointDrawing *drawing, int isOnRoute) __asm__("FUN_0927a11c");
    void releaseIcon(SGMapPointDrawing *drawing, int isOnRoute) __asm__("FUN_0927a0d0");

    void draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position, int isOnRoute,
              int isSelected) __asm__("FUN_09279dcc");

private:
    int drawSelected(CGMapDrawContext *context, const CGNamePoint &position, const CGNamePoint &offset,
                     const CGNameColor &color);
    void selectEntry() __asm__("FUN_09279c2c");

    unsigned m_entryCount;
    const SGMapStyleTmcEntry *m_entries;
    const SGMapStyleTmcEntry *m_entry;
    int m_id;
    unsigned m_scale;
    int m_colorScheme;
    int m_variant;
    CGMapStyleTexture m_texture;
    CGMapStyleTexture m_grayTexture;
    unsigned short m_textureUsers;
    unsigned short m_grayTextureUsers;
    const SGMapStyleShadow **m_shadow;
    int m_isAlwaysColored;
};

#endif
