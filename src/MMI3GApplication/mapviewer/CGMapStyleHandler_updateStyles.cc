/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: .rodata=0x099fb1b8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 memset=0x0804b7cc __fpscr_values=0x09a61230 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN14CGMapStylePath7setHashEij=0x08d1c288 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _ZN18SGModelStreamColorC1Ei=0x08cf939e _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZNK20CGMapStyleProperties10colorValueERK14CGMapStylePathP15CGMapStyleColor=0x08d1dbd0 _ZNK20CGMapStyleProperties5wordsERK14CGMapStylePathPPKj=0x08d1cb7e */
#define CHBSTRING_CAPACITY_CTOR
#include "CGMapStyleHandler.h"
#include "CGMapStylePriorityCollisionRule.h"
#include "CGMapStyleSky.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" int sprintf(char *text, const char *format, ...);
int hashName(const char *name, int length) __asm__("FUN_08d1dd98");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char s_099fb054[] __asm__("s_099fb054");
extern const char s_099fb0f4[] __asm__("s_099fb0f4");
extern const char s_099fb114[] __asm__("s_099fb114");
extern const char s_099fb12c[] __asm__("s_099fb12c");
extern const char s_099fb13c[] __asm__("s_099fb13c");
extern const char s_099fb148[] __asm__("s_099fb148");
extern const char s_099fb154[] __asm__("s_099fb154");
extern const char s_099fb15c[] __asm__("s_099fb15c");
extern const char s_099fb160[] __asm__("s_099fb160");
extern const char s_099fb16c[] __asm__("s_099fb16c");
extern const char s_099fb174[] __asm__("s_099fb174");
extern const char s_099fb180[] __asm__("s_099fb180");
extern const char s_099fb188[] __asm__("s_099fb188");
extern const char s_099fb198[] __asm__("s_099fb198");
extern const char s_099fb1a8[] __asm__("s_099fb1a8");
extern const char s_099fb1cc[] __asm__("s_099fb1cc");
extern const char s_099fb1d8[] __asm__("s_099fb1d8");
extern const char s_099fb1e4[] __asm__("s_099fb1e4");
extern const char s_099fb1f4[] __asm__("s_099fb1f4");
extern const char s_099fb1fc[] __asm__("s_099fb1fc");
extern const char s_099fb204[] __asm__("s_099fb204");
extern const char s_099fb218[] __asm__("s_099fb218");
extern const char s_099fb238[] __asm__("s_099fb238");
extern const char s_099fb244[] __asm__("s_099fb244");
extern const char s_099fb254[] __asm__("s_099fb254");
extern const char s_099fb25c[] __asm__("s_099fb25c");
extern const char s_099fb264[] __asm__("s_099fb264");
extern const char s_099fb274[] __asm__("s_099fb274");
extern const char s_099fb2bc[] __asm__("s_099fb2bc");
extern const char s_099fb2d4[] __asm__("s_099fb2d4");
extern const char s_099fb2dc[] __asm__("s_099fb2dc");
extern const char s_099fb2e0[] __asm__("s_099fb2e0");
extern const char s_099fb2f4[] __asm__("s_099fb2f4");
extern const char s_099fb304[] __asm__("s_099fb304");
extern const CHBTraceInfo traceUpdate __asm__("d_09d85554");

struct SGMapNamingOrder {
    int m_naming;
    int m_hash;
};

struct SGModelStreamColor {
    SGModelStreamColor(int value);

    unsigned m_value;
};

extern SGMapNamingOrder namingOrders[8] __asm__("d_09a5f184");
extern char areNamingOrdersReady __asm__("d_09d8559c");

static inline int isSet(int value)
{
    return value;
}

void CGMapStyleHandler::update(int isStyleChanged, int isScaleChanged, int isForced, int isMonochromeChanged)
{
    CHBTrace trace(&traceUpdate);
    trace.info(s_099fb114, isStyleChanged, isScaleChanged);
    selectPath();
    m_zOrders[NamingTmcOnRoute] = 10;
    m_zOrders[NamingTmc] = 10;
    m_zOrders[NamingCity] = 8;
    m_zOrders[NamingArea] = 10;
    m_zOrders[NamingLine] = 12;
    m_zOrders[NamingPOI] = -1;
    m_zOrders[NamingStreetSign] = 8;
    m_zOrders[NamingWaterLine] = 3;
    m_zOrders[NamingTunnel] = -1;
    m_zOrders[NamingMotorwayAccess] = -1;
    if (isStyleChanged) {
        if (!areNamingOrdersReady) {
            namingOrders[0].m_hash = hashName(s_099fb12c, -1);
            namingOrders[1].m_hash = hashName(s_099fb13c, -1);
            namingOrders[2].m_hash = hashName(s_099fb148, -1);
            namingOrders[3].m_hash = hashName(s_099fb154, -1);
            namingOrders[4].m_hash = hashName(s_099fb15c, -1);
            namingOrders[5].m_hash = hashName(s_099fb160, -1);
            namingOrders[6].m_hash = hashName(s_099fb16c, -1);
            namingOrders[7].m_hash = hashName(s_099fb174, -1);
            areNamingOrdersReady = 1;
        }
        m_path.set(s_099fb180, 3);
        memset(m_zOrderRanges, 0, sizeof(m_zOrderRanges));
        memset(m_zOrderRangeCounts, 0, sizeof(m_zOrderRangeCounts));
        for (unsigned i = 0; i < 8; i++) {
            m_path.setHash(namingOrders[i].m_hash, 6);
            m_zOrderRangeCounts[namingOrders[i].m_naming] = m_properties.scaleRanges(m_path, &m_zOrderRanges[namingOrders[i].m_naming]);
        }
    }
    if (isScaleChanged || isSet(isStyleChanged)) {
        for (unsigned i = 0; i < NamingCount; i++) {
            if (m_zOrderRanges[i]) {
                for (unsigned j = 0; j < m_zOrderRangeCounts[i]; j++) {
                    if (m_scale >= m_zOrderRanges[i][j].m_from && m_scale <= m_zOrderRanges[i][j].m_to) {
                        m_zOrders[i] = m_zOrderRanges[i][j].m_value;
                        break;
                    }
                }
            }
        }
    }
    m_carsorScales = 0;
    m_carsorScaleCount = 0;
    m_path.set(s_099fb188, 6);
    m_properties.data(m_path, &m_carsorScales, &m_carsorScaleCount);
    m_namingDistanceCount = 0;
    m_namingDistances = 0;
    m_path.set(s_099fb198, 6);
    m_namingDistanceCount = m_properties.namingDistances(m_path, &m_namingDistances);
    m_path.set(s_099fb1a8, 6);
    unsigned minimumScale = 0;
    m_properties.number(m_path, (int *)&minimumScale);
    m_minimumNamingScale = minimumScale * 0.01f;
    if (m_carsorScales && m_carsorScaleCount) {
        unsigned i = 0;
        while (m_mapScale > m_carsorScales[i] * 100 && i < m_carsorScaleCount)
            i++;
        char name[20] = "";
        sprintf(name, s_099fb1cc, i);
        m_path.set(name, 6);
    } else {
        m_path.set(s_099fb1f4, 6);
    }
    m_carsorCount = m_properties.animation(m_path, (const SGMapStyleAnimationFrame **)&m_carsors);
    CGMapStyleColor color(0, 255);
    m_path.set(s_099fb1fc, 6);
    if (m_properties.colorValue(m_path, &color))
        m_984 = SGModelStreamColor(color.rgb()).m_value;
    if (m_1532)
        static_cast<CGMapStyleSky *>(m_1532)->update(isStyleChanged, isScaleChanged);
    unsigned value;
    m_path.set(s_099fb204, 6);
    if (m_properties.number(m_path, (int *)&value))
        m_brightness = value / 65536.0f;
    m_path.set(s_099fb218, 6);
    if (m_properties.number(m_path, (int *)&value))
        m_allKinds = value;
    m_path.set(s_099fb238, 6);
    short angle;
    if (m_properties.angle(m_path, &angle))
        m_lightAngle = angle;
    const unsigned *parameters = 0;
    unsigned count = 0;
    m_path.set(s_099fb244, 6);
    if (m_properties.data(m_path, &parameters, &count) && count == 2) {
        m_heightParameters[0] = parameters[0] / 65536.0f;
        m_heightParameters[1] = parameters[1] / 65536.0f;
    }
    m_path.set(s_099fb254, 6);
    m_scaleCount = 0;
    m_scales = 0;
    if (!m_properties.data(m_path, &m_scales, &m_scaleCount)) {
        m_scaleCount = 0;
        m_scales = 0;
    }
    if (isStyleChanged) {
        m_path.set(s_099fb25c, 6);
        m_orderRanges = 0;
        m_orderRangeCount = m_properties.scaleRanges(m_path, &m_orderRanges);
    }
    if (isScaleChanged || isSet(isStyleChanged)) {
        const unsigned *order = 0;
        count = 0;
        if (m_orderRanges) {
            for (unsigned i = 0; i < m_orderRangeCount; i++) {
                if (m_scale >= m_orderRanges[i].m_from && m_scale <= m_orderRanges[i].m_to) {
                    char name[20];
                    sprintf(name, s_099fb1d8, m_orderRanges[i].m_value);
                    m_path.set(name, 6);
                    m_properties.data(m_path, &order, &count);
                    break;
                }
            }
        }
        if (m_order != order) {
            m_order = order;
            collisionRule().setPriorities(order, count, 0, 1);
        }
        if (isStyleChanged) {
            m_path.set(s_099fb264, 6);
            m_overlapRanges = 0;
            m_overlapRangeCount = m_properties.scaleRanges(m_path, &m_overlapRanges);
        }
    }
    m_path.set(s_099fb0f4, 6);
    m_perspectives = 0;
    m_perspectiveCount = m_properties.perspectives(m_path, &m_perspectives);
    if (isScaleChanged || isSet(isStyleChanged)) {
        const SGMapStyleOverlapRule *rules = 0;
        count = 0;
        if (m_overlapRanges) {
            for (unsigned i = 0; i < m_overlapRangeCount; i++) {
                if (m_scale >= m_overlapRanges[i].m_from && m_scale <= m_overlapRanges[i].m_to) {
                    char name[20];
                    sprintf(name, s_099fb1e4, m_overlapRanges[i].m_value);
                    m_path.set(name, 6);
                    count = m_properties.overlapRules(m_path, &rules);
                    break;
                }
            }
        }
        if (m_overlapRules != rules) {
            m_overlapRules = rules;
            collisionRule().clearOverlaps();
            if (m_overlapRules) {
                unsigned i = 0;
                while (i < count) {
                    if (m_overlapRules[i].m_first < NamingCount && m_overlapRules[i].m_second < NamingCount) {
                        collisionRule().setOverlap(m_overlapRules[i].m_first, m_overlapRules[i].m_second, m_overlapRules[i].m_mayOverlap);
                        i++;
                    } else {
                        CHBString text(100);
                        text.format(s_099fb274, m_overlapRules[i].m_first, m_overlapRules[i].m_second, i, m_overlapRules);
                        hbCheckFailed(1555, s_099fb2bc, text.c_str());
                        trace.error(text.c_str());
                    }
                }
            }
        }
        if (isStyleChanged) {
            m_path.set(s_099fb2d4, 5);
            for (int i = MarkerCount - 1; i >= 0; i--) {
                char name[12];
                sprintf(name, s_099fb2dc, i);
                m_path.set(name, 6);
                m_markers[i] = 0;
                m_markerCounts[i] = m_properties.markers(m_path, &m_markers[i]);
            }
        }
    }
    m_path.set(s_099fb2e0, 6);
    m_properties.routeScroller(m_path, &m_2340);
    if (m_routeTraces) {
        for (unsigned i = 0; i < m_routeTracesCount; i++)
            m_routeTraces[i].update(isStyleChanged, isScaleChanged, false);
    }
    if (m_ruleTraces) {
        for (unsigned i = 0; i < m_ruleTracesCount; i++)
            m_ruleTraces[i].update(isStyleChanged, isScaleChanged, false);
    }
    if (m_variant != 2)
        updateCities(isStyleChanged, isScaleChanged);
    m_areas.update(isStyleChanged, isScaleChanged, 0, isForced);
    m_streets.update(isStyleChanged, isScaleChanged, false, isForced);
    if (m_eventLines) {
        for (unsigned i = 0; i < m_eventLineCount; i++)
            m_eventLines[i].update(isStyleChanged, isScaleChanged);
    }
    if (m_routeEventLines) {
        for (unsigned i = 0; i < m_routeEventLineCount; i++)
            m_routeEventLines[i].update(isStyleChanged, isScaleChanged);
    }
    if (m_bothSidesEventLines) {
        for (unsigned i = 0; i < m_bothSidesEventLineCount; i++)
            m_bothSidesEventLines[i].update(isStyleChanged, isScaleChanged);
    }
    if (m_bothSidesRouteEventLines) {
        for (unsigned i = 0; i < m_bothSidesRouteEventLineCount; i++)
            m_bothSidesRouteEventLines[i].update(isStyleChanged, isScaleChanged);
    }
    if (m_events) {
        for (unsigned i = 0; i < m_eventCount; i++)
            m_events[i].update(isStyleChanged, isScaleChanged, 0);
    }
    if (m_routeEvents) {
        for (unsigned i = 0; i < m_routeEventCount; i++)
            m_routeEvents[i].update(isStyleChanged, isScaleChanged, 0);
    }
    if (m_bothSidesEvents) {
        for (unsigned i = 0; i < m_bothSidesEventCount; i++)
            m_bothSidesEvents[i].update(isStyleChanged, isScaleChanged, 0);
    }
    if (m_bothSidesRouteEvents) {
        for (unsigned i = 0; i < m_bothSidesRouteEventCount; i++)
            m_bothSidesRouteEvents[i].update(isStyleChanged, isScaleChanged, 0);
    }
    int i = 0;
    if (isStyleChanged == 1) {
        m_path.set(s_099fb054, 3);
        m_path.set(s_099fb2f4, 6);
        m_shadowRangeCount = shadowRanges(&m_shadowRanges);
    }
    if (m_shadowScale != m_scale && m_shadowRanges) {
        for (; i < m_shadowRangeCount; i++) {
            if (m_scale >= m_shadowRanges[i].m_from && m_scale <= m_shadowRanges[i].m_to) {
                m_shadow = &m_shadowRanges[i].m_shadow;
                break;
            }
        }
        m_shadowScale = m_scale;
    }
    m_maneuver.update(isStyleChanged, isScaleChanged);
    m_crosshair.update(isStyleChanged, isScaleChanged);
    m_carsor.update(1, isScaleChanged);
    m_defaultScales.update(isStyleChanged, isScaleChanged);
    m_points.updateShadow(isStyleChanged);
    m_signs.updateShadow(isStyleChanged);
    m_scrolling.update(isStyleChanged);
    m_path.set(s_099fb304, 6);
    const unsigned *fadeOut = 0;
    if (m_properties.words(m_path, &fadeOut) == 4) {
        m_faceFadeOut[0] = (int)fadeOut[0] / 65536.0f;
        m_faceFadeOut[1] = (int)fadeOut[1] / 65536.0f;
        m_faceFadeOut[2] = (int)fadeOut[2] / 65536.0f;
        m_faceFadeOut[3] = (int)fadeOut[3] / 65536.0f;
    }
}
