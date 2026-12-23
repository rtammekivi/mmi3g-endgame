#ifndef CGMAPSTYLETRAIL_H
#define CGMAPSTYLETRAIL_H

#pragma interface
#include "CGMapLineStyles.h"
#include "CGMapStylePoint.h"

struct TGeometryPoint {
    TGeometryPoint() : m_x(0), m_y(0) {}
    TGeometryPoint(int x, int y) : m_x(x), m_y(y) {}
    ~TGeometryPoint() {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct SGMapTrailPoint {
    const int &x() const { return m_x; }
    const int &y() const { return m_y; }

    int m_x;
    int m_y;
    int m_z;
    unsigned short m_12;
    unsigned short m_14;
};

struct SGMapTrailOrigin {
    int m_x;
    int m_y;
    int m_8[2];
    int m_shift;
};

struct SGMapTrailView;
struct SGMapTrailTilePtr;

class CGMapStyleTrail : public CGMapStyle {
public:
    CGMapStyleTrail(CGMapPointContext *context, int id);
    virtual ~CGMapStyleTrail();
    void update(int isStyleChanged, int scale, int isForced, int isEnabledChanged) __asm__("FUN_0927131c");
    int enableLine(int isEnabled) __asm__("FUN_092716cc");
    void drawTemp(unsigned short shape, const SGMapTrailPoint &end, SGMapTrailView *view, const SGMapTrailTilePtr &tile,
                  const SGMapTrailOrigin &origin) __asm__("FUN_09271780");

private:
    CGMapLineDevice *lineDevice() { return (CGMapLineDevice *)m_context->m_device; }
    TGeometryPoint toRelative(const SGMapTrailPoint &point, const SGMapTrailOrigin &origin) __asm__("FUN_09271708");

    int m_id;
    char m_name[10];
    int m_lineStyle;
    unsigned m_entryCount;
    const SGMapStyleTracesEntry *m_entries;
    const SGMapStyleTraces *m_traces;
};

#endif
