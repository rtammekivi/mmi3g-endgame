#ifndef CGMAPSTYLESKY_H
#define CGMAPSTYLESKY_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleSkyColor {
    unsigned red() const { return m_color >> 16 & 0xff; }
    unsigned green() const { return m_color >> 8 & 0xff; }
    unsigned blue() const { return m_color & 0xff; }

    unsigned m_color;
    int m_depth;
};

struct SGMapStyleSky {
    unsigned m_from;
    unsigned m_to;
    int m_colorCount;
    unsigned m_icon;
    SGMapStyleSkyColor m_colors[5];
};

struct SGMapStyleSkyGlow {
    int m_count;
    float m_scale;
};

struct SGMapStyleSkyLayer {
    unsigned m_from;
    unsigned m_to;
    int m_kind;
    unsigned m_height;
};

class CGMapStyleSky : public CGMapStyle {
public:
    CGMapStyleSky(CGMapPointContext *context);
    virtual ~CGMapStyleSky();
    virtual const SGMapStyleSkyGlow *glow();
    const SGMapStyleSky *sky() const __asm__("FUN_09273658");
    CGMapNameIcon *icon() const { return m_icon; }
    void update(int isStyleChanged, bool isForced) __asm__("FUN_092734dc");
    void update(int isStyleChanged, int isForced) __asm__("FUN_092734dc");

private:
    int m_kind;
    float m_height;
    int m_skyCount;
    const SGMapStyleSky *m_skies;
    const SGMapStyleSky *m_sky;
    unsigned m_scale;
    CGMapNameIcon *m_icon;
    int m_40;
    const SGMapStyleSkyLayer *m_layers;
    unsigned m_layerCount;
    int m_isChanged;
};

#endif
