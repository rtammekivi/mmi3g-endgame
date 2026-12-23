#ifndef CGMAPSTYLEMANEUVER_H
#define CGMAPSTYLEMANEUVER_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleManeuverIcon {
    unsigned m_key;
};

class CGMapStyleManeuver : public CGMapStyle {
public:
    CGMapStyleManeuver(CGMapPointContext *context);
    virtual ~CGMapStyleManeuver();
    CGMapStyleTexture *acquireTexture(SGMapPointDrawing *drawing) __asm__("FUN_092737cc");
    void releaseTexture(SGMapPointDrawing *drawing) __asm__("FUN_09273900");

private:
    int m_12;
    int m_16;
    int m_20;
    int m_isIconShown;
    const SGMapStyleManeuverIcon *m_icon;
    CGMapStyleTexture m_texture;
    unsigned short m_textureUsers;
    int m_48;
};

#endif
