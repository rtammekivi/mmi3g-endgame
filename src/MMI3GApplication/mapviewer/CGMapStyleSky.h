#ifndef CGMAPSTYLESKY_H
#define CGMAPSTYLESKY_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleSky {
    unsigned m_from;
    unsigned m_to;
    int m_8;
    unsigned m_icon;
    int m_16[10];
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
