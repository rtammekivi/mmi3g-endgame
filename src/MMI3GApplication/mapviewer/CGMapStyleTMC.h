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
    int m_32[6];
};

class CGMapStyleTMC : public CGMapStylePoint {
public:
    CGMapStyleTMC(CGMapPointContext *context, int id);
    virtual ~CGMapStyleTMC();
    int iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor, int isOnRoute) __asm__("FUN_09279d34");
    CGMapStyleTexture *acquireIcon(SGMapPointDrawing *drawing, int isOnRoute) __asm__("FUN_0927a11c");
    void releaseIcon(SGMapPointDrawing *drawing, int isOnRoute) __asm__("FUN_0927a0d0");

private:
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
    int m_68;
    int m_isAlwaysColored;
};

#endif
