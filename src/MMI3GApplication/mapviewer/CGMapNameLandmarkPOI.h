#ifndef CGMAPNAMELANDMARKPOI_H
#define CGMAPNAMELANDMARKPOI_H

#pragma interface
#include "CGMapNameIcon.h"

class CGMapNameLandmarkPOI : public CGMapNameIcon {
public:
    virtual ~CGMapNameLandmarkPOI();
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929d71c");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_0929d77c");
    virtual void set(CGMapNameContext *view, const SGMapNameSource &source) __asm__("FUN_0929d6a4");

private:
    int m_image;
    void *m_landmark;
    CGMapStyleTexture m_texture;
};

#endif
