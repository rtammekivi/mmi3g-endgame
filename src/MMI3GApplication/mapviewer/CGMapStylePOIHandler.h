#ifndef CGMAPSTYLEPOIHANDLER_H
#define CGMAPSTYLEPOIHANDLER_H

#pragma interface
#include "CGMapStylePOI.h"

struct SGMapStylePOIType {
    unsigned m_type;
    unsigned m_subType;
};

class CGMapStylePOIHandler {
public:
    CGMapStylePOIHandler(CGMapPointContext *context);
    virtual ~CGMapStylePOIHandler();
    void loadStyles() __asm__("FUN_09272bc4");
    void updateShadow(int isStyleChanged) __asm__("FUN_092729d4");
    CGMapStylePOI *find(int id, unsigned subId) __asm__("FUN_09273004");
    CGMapStylePOI *findGdbStyle(int type) __asm__("FUN_092732d8");
    int count() const { return m_count; }
    void dumpTypes() __asm__("FUN_092730f4");

private:
    enum { ModeTypes = 0, ModeSubTypes = 1, ModeNone = 3 };

    void addTypes(const SGMapStylePOIType *types, int count) __asm__("FUN_09272a80");
    void addTypeRange(const unsigned *types, int count, unsigned *minimum, unsigned *maximum) __asm__("FUN_09272b1c");

    CGMapPointContext *m_context;
    CGMapStylePOI ***m_stylesOfSubType;
    CGMapStylePOI **m_stylesOfType;
    CGMapStylePOI *m_defaultStyle;
    CGMapStylePOI m_tunnelStyle;
    CGMapStylePOI *m_styles;
    CGMapStylePOI **m_stylesOfGdbType;
    CGMapStylePOI *m_gdbStyles;
    int m_count;
    int m_gdbCount;
    unsigned m_maxType;
    unsigned m_minType;
    unsigned m_minGdbType;
    unsigned m_maxSubType;
    unsigned m_scale;
    const SGMapStyleShadowRange *m_shadowRanges;
    int m_shadowRangeCount;
    const SGMapStyleShadow *m_shadow;
    int m_mode;
    int m_hoppingSpeed;
    int m_order;
};

#endif
