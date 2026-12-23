#ifndef CGMAPSTYLESTREETSIGNHANDLER_H
#define CGMAPSTYLESTREETSIGNHANDLER_H

#pragma interface
#include "CGMapStyleContext.h"

class CGMapStyleStreetSign {
public:
    CGMapStyleStreetSign(CGMapStyleContext *context, unsigned short type, const SGMapStyleShadow **shadow);
    virtual ~CGMapStyleStreetSign();

private:
    int m_reserved[10];
};

class CGMapStyleStreetSignHandler {
public:
    CGMapStyleStreetSignHandler(CGMapStyleContext *context);
    ~CGMapStyleStreetSignHandler();
    void loadSigns() __asm__("FUN_09271c78");
    CGMapStyleStreetSign &sign(unsigned type) __asm__("FUN_09271dbc");
    void updateShadow(int isStyleChanged) __asm__("FUN_09271e38");

private:
    unsigned usableType(unsigned type) const
    {
        unsigned usable = type;
        if (type > m_lastType || type < m_firstType)
            usable = m_firstType == 0 ? 0 : (unsigned)-1;
        return usable;
    }

    CGMapStyleContext *m_context;
    CGMapStyleStreetSign *m_signs;
    unsigned m_count;
    unsigned *m_indexOfType;
    unsigned m_firstType;
    unsigned m_lastType;
    unsigned m_scale;
    const SGMapStyleShadowRange *m_shadowRanges;
    int m_shadowRangeCount;
    const SGMapStyleShadow *m_shadow;
    CGMapStyleStreetSign m_defaultSign;
};

#endif
