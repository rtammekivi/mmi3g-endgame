#ifndef CGMAPNAMELANDMARKPOI_H
#define CGMAPNAMELANDMARKPOI_H

#pragma interface
#include "CGMapNameIcon.h"

class CGMapLandmarkImages {
public:
    virtual ~CGMapLandmarkImages();
};

class CGMapLandmarkSource {
public:
    virtual ~CGMapLandmarkSource();
};

class CGMapLandmarkStore : public CGMapLandmarkImages, public CGMapLandmarkSource {
public:
    int texture(unsigned id, CGMapNameDrawContext *context) __asm__("FUN_092a3a40");
};

class CGMapNameLandmarkPOI : public CGMapNameIcon {
public:
    virtual ~CGMapNameLandmarkPOI();
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_0929d420");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929d71c");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_0929d77c");
    virtual void set(CGMapNameContext *view, const SGMapNameSource &source) __asm__("FUN_0929d6a4");

private:
    unsigned m_landmark;
    CGMapLandmarkStore *m_store;
    CGMapStyleTexture m_texture;
};

#endif
