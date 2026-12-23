#ifndef CGMAPSTYLEROUTETRACES_H
#define CGMAPSTYLEROUTETRACES_H

#pragma interface
#include "CGMapLineStyles.h"
#include "CGMapStylePoint.h"

class CGMapStyleRouteTraces : public CGMapStyle {
public:
    CGMapStyleRouteTraces(CGMapPointContext *context, int name, unsigned short type);
    virtual ~CGMapStyleRouteTraces();
    void update(int isStyleChanged, int scale, bool isForced) __asm__("FUN_0927ba58");
    int enable(int isEnabled) __asm__("FUN_0927bd60");

private:
    CGMapLineDevice *lineDevice() { return (CGMapLineDevice *)m_context->m_device; }

    int m_lineStyle;
    unsigned short m_type;
    unsigned m_entryCount;
    const SGMapStyleTracesEntry *m_entries;
    const SGMapStyleTraces *m_traces;
    int m_name;
};

#endif
