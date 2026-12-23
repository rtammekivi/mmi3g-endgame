#ifndef CGMAPSTYLEEVENTLINE_H
#define CGMAPSTYLEEVENTLINE_H

#pragma interface
#include "CGMapStylePoint.h"

struct CGMapVector;
struct CScreenPoint;
struct CScreenSize;
class CGMapImageDevice;
template <class T> struct CHBList;

struct SGMapStyleEventMarker {
    int m_type;
    int m_images;
};

struct SGMapStyleEventEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleEventMarker m_marker;
};

class CGMapStyleEventLine : public CGMapStyle {
public:
    CGMapStyleEventLine(CGMapPointContext *context, int name);
    void update(int isStyleChanged) __asm__("FUN_09276040");
    void draw(CGMapImageDevice *device, const CScreenSize &screen, const CHBList<CScreenPoint> &points, signed char side) __asm__("FUN_09277468");

private:
    void subdivide(const CHBList<CGMapVector> &points, CHBList<CGMapVector> &result, float distance) __asm__("FUN_09276710");
    void shift(int side, const CHBList<CGMapVector> &points, float distance, CHBList<CGMapVector> &result) __asm__("FUN_092768cc");
    void drawImages(CGMapImageDevice *device, const CScreenSize &screen, const CHBList<CScreenPoint> &points, signed char side) __asm__("FUN_09276cec");
    void drawAnimated(CGMapImageDevice *device, const CScreenSize &screen, const CHBList<CScreenPoint> &points, signed char side) __asm__("FUN_092771f4");

    unsigned m_entryCount;
    const SGMapStyleEventEntry *m_entries;
    const SGMapStyleEventMarker *m_marker;
    const SGMapStyleAnimationFrame *m_frames;
    unsigned m_frameCount;
    int m_name;
};

#endif
