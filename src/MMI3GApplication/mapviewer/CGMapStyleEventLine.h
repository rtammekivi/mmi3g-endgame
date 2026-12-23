#ifndef CGMAPSTYLEEVENTLINE_H
#define CGMAPSTYLEEVENTLINE_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleEventMarker {
    int m_0;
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

private:
    unsigned m_entryCount;
    const SGMapStyleEventEntry *m_entries;
    const SGMapStyleEventMarker *m_marker;
    const SGMapStyleAnimationFrame *m_frames;
    unsigned m_frameCount;
    int m_name;
};

#endif
