/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 memset=0x0804b7cc _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZNK20CGMapStyleProperties4flagERK14CGMapStylePathPi=0x08d1db64 _ZN19CGMapStyleTopTargetC1EP17CGMapPointContextit=0x09275624 _ZN14CGMapStyleCityC1EP17CGMapPointContextti=0x092774a4 _ZN19CGMapStyleEventLineC1EP17CGMapPointContexti=0x09275d48 _ZN15CGMapStyleEventC1EP17CGMapPointContexti=0x09278ff8 _ZN21CGMapStyleRouteTracesC1EP17CGMapPointContextit=0x0927b980 _ZN13CGMapStyleSkyC1EP17CGMapPointContext=0x09273430 _ZN13CGMapStylePOIC1EP17CGMapPointContextiPPK16SGMapStyleShadow=0x09279b5c */
#define CHBSTRING_CAPACITY_CTOR
#include "CGMapStyleHandler.h"
#include "CGMapStyleSky.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int sprintf(char *text, const char *format, ...);
int hashName(const char *name, int length) __asm__("FUN_08d1dd98");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char textVersion[] __asm__("s_099fb8d4");
extern const char textVersionError[] __asm__("s_099fb8e4");
extern const char textFile[] __asm__("s_099fb2bc");
extern const char textTarget[] __asm__("s_099fb91c");
extern const char textIntermediate[] __asm__("s_099fb924");
extern const char textTop[] __asm__("s_099fb92c");
extern const char textPreselect[] __asm__("s_099fb930");
extern const char textNumber[] __asm__("s_099fb2dc");
extern const char textFlags[] __asm__("s_099fb93c");
extern const char textVcard[] __asm__("s_099fb944");
extern const char textVcardTypes[] __asm__("s_099fb94c");
extern const char textAlertPoint[] __asm__("s_099fb958");
extern const char textAlertPointTypes[] __asm__("s_099fb964");
extern const char textTmc[] __asm__("s_099fb054");
extern const char textExtractSigns[] __asm__("s_099fb974");
extern const char textColoredSigns[] __asm__("s_099fb984");
extern const char textEventMap[] __asm__("s_099fb9a8");
extern const char textEventLine[] __asm__("s_099fb9b8");
extern const char textRouteEventLine[] __asm__("s_099fb9c8");
extern const char textBothSidesEventLine[] __asm__("s_099fb9dc");
extern const char textBothSidesRouteEventLine[] __asm__("s_099fb9f0");
extern const char textAttribute[] __asm__("s_099fba08");
extern const char textEvent[] __asm__("s_099fba10");
extern const char textFirstEvent[] __asm__("s_099fba1c");
extern const char textEventNumber[] __asm__("s_099fba28");
extern const char textRouteEvent[] __asm__("s_099fba34");
extern const char textFirstRouteEvent[] __asm__("s_099fba44");
extern const char textRouteEventNumber[] __asm__("s_099fba54");
extern const char textBothSidesEvent[] __asm__("s_099fba68");
extern const char textFirstBothSidesEvent[] __asm__("s_099fba78");
extern const char textBothSidesEventNumber[] __asm__("s_099fba88");
extern const char textBothSidesRouteEvent[] __asm__("s_099fba98");
extern const char textFirstBothSidesRouteEvent[] __asm__("s_099fbaac");
extern const char textBothSidesRouteEventNumber[] __asm__("s_099fbac0");
extern const char textEventStyles[] __asm__("s_099fbad8");
extern const char textRoute[] __asm__("s_099fbae4");
extern const char textRules[] __asm__("s_099fbaec");
extern const char textRuledRoute[] __asm__("s_099fbaf4");
extern const char textSky[] __asm__("s_099fbb00");
extern const char textBird[] __asm__("s_099fb0cc");
extern const char text3D[] __asm__("s_099fb0d4");
extern const char text2D[] __asm__("s_099fb0c8");
extern const char textGlobe[] __asm__("s_099fbb0c");
extern const char textHeightScale[] __asm__("s_099fbb1c");
extern const char textNormalScale[] __asm__("s_099fbb30");
extern const char textAccuracy[] __asm__("s_099fbb3c");
extern const char textTerrainScale[] __asm__("s_099fbb54");
extern const char textTmcStyleSet[] __asm__("s_099fbb68");
extern const char textLoadScale[] __asm__("s_099fb104");
extern const char textBrunnelScale[] __asm__("s_099fbb78");
extern const char textBrunnelClass[] __asm__("s_099fbb8c");
extern const char textFogAngle[] __asm__("s_099fbba0");
extern const char textNaming[] __asm__("s_099fb180");
extern const char textNamingDepthTest[] __asm__("s_099fbbac");
extern const char textCityModelDepthTest[] __asm__("s_099fbbc0");
extern const CHBTraceInfo traceLoadStyles __asm__("d_09d85584");

void CGMapStyleHandler::loadStyles()
{
    CHBTrace trace(&traceLoadStyles);
    char name[32];
    const unsigned *data = 0;
    unsigned size = 0;
    unsigned i;
    loadFonts();
    m_path.set(textVersion, 6);
    if (m_properties.data(m_path, &data, &size) == 1 && size == 2) {
        m_majorVersion = data[0];
        m_minorVersion = data[1];
        bool isUnknown = m_majorVersion != 0 && m_majorVersion != 4;
        if (isUnknown) {
            trace.error(textVersionError);
            CHBString message(100);
            message.format(textVersionError);
            hbCheckFailed(349, textFile, message.c_str());
        }
    }
    m_signs.loadSigns();
    char number[20];
    m_intermediateTargetCount = 0;
    m_path.set(textTarget, 3);
    m_path.set(textIntermediate, 5);
    while (1) {
        sprintf(number, textNumber, m_intermediateTargetCount);
        m_path.set(number, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_intermediateTargetCount++;
    }
    m_topTargetCount = 0;
    m_path.set(textTarget, 3);
    m_path.set(textTop, 5);
    while (1) {
        sprintf(number, textNumber, m_topTargetCount);
        m_path.set(number, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_topTargetCount++;
    }
    m_preselectTargetCount = 0;
    m_path.set(textTarget, 3);
    m_path.set(textPreselect, 5);
    while (1) {
        sprintf(number, textNumber, m_preselectTargetCount);
        m_path.set(number, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_preselectTargetCount++;
    }
    m_finalTarget = new CGMapStyleTopTarget(this, CGMapStyleTopTarget::KindFinal, 0);
    m_intermediateTargets = (CGMapStyleTopTarget *)operator new(m_intermediateTargetCount * sizeof(CGMapStyleTopTarget));
    if (m_intermediateTargets) {
        for (i = 0; i < m_intermediateTargetCount; i++)
            new (&m_intermediateTargets[i]) CGMapStyleTopTarget(this, CGMapStyleTopTarget::KindIntermediate, i);
    }
    m_topTargets = (CGMapStyleTopTarget *)operator new(m_topTargetCount * sizeof(CGMapStyleTopTarget));
    if (m_topTargets) {
        for (i = 0; i < m_topTargetCount; i++)
            new (&m_topTargets[i]) CGMapStyleTopTarget(this, CGMapStyleTopTarget::KindTop, i);
    }
    m_preselectTargets = (CGMapStyleTopTarget *)operator new(m_preselectTargetCount * sizeof(CGMapStyleTopTarget));
    if (m_preselectTargets) {
        for (i = 0; i < m_preselectTargetCount; i++)
            new (&m_preselectTargets[i]) CGMapStyleTopTarget(this, CGMapStyleTopTarget::KindPreselect, i);
    }
    m_path.set(textFlags, 6);
    unsigned flags = 0;
    if (m_properties.number(m_path, (int *)&flags)) {
        switch (flags) {
        case 1:
            m_targetMode = TargetsIntermediate;
            break;
        case 2:
            m_targetMode = TargetsByType;
            break;
        case 3:
            m_targetMode = TargetsByNumber;
            break;
        case 4:
            m_targetMode = TargetsFinalOnly;
            break;
        case 5:
            m_targetMode = TargetsFinal;
            break;
        case 6:
            m_targetMode = TargetsFixed;
            break;
        default:
            m_targetMode = TargetsAll;
            break;
        }
    }
    m_points.loadStyles();
    m_path.set(textVcard, 3);
    m_path.set(textVcardTypes, 6);
    m_vcardTargetCount = 0;
    const unsigned *vcardTypes = 0;
    if (m_properties.data(m_path, &vcardTypes, &m_vcardTargetCount) && m_vcardTargetCount && vcardTypes) {
        if (vcardTypes[0])
            hbAssertFailed(484, textFile);
        m_firstVcardTarget = 0xffffffff;
        m_lastVcardTarget = 0;
        for (i = 0; i < m_vcardTargetCount; i++) {
            if (vcardTypes[i] > m_lastVcardTarget)
                m_lastVcardTarget = vcardTypes[i];
            if (vcardTypes[i] < m_firstVcardTarget)
                m_firstVcardTarget = vcardTypes[i];
        }
        m_vcardTargetOfType = new unsigned[m_lastVcardTarget - m_firstVcardTarget + 1];
        m_vcardTargets = (CGMapStyleTopTarget *)operator new(m_vcardTargetCount * sizeof(CGMapStyleTopTarget));
        if (m_vcardTargetOfType && m_vcardTargets) {
            memset(m_vcardTargetOfType, 0, (m_lastVcardTarget - m_firstVcardTarget + 1) * sizeof(unsigned));
            for (i = 0; i < m_vcardTargetCount; i++) {
                m_vcardTargetOfType[vcardTypes[i]] = i;
                new (&m_vcardTargets[i]) CGMapStyleTopTarget(this, CGMapStyleTopTarget::KindVcard, vcardTypes[i]);
            }
        }
    }
    m_path.set(textAlertPoint, 3);
    m_path.set(textAlertPointTypes, 6);
    m_alertPointCount = 0;
    const unsigned *alertPointTypes = 0;
    if (m_properties.data(m_path, &alertPointTypes, &m_alertPointCount) && m_alertPointCount && alertPointTypes) {
        if (alertPointTypes[0])
            hbAssertFailed(527, textFile);
        m_firstAlertPoint = 0xffffffff;
        m_lastAlertPoint = 0;
        for (i = 0; i < m_alertPointCount; i++) {
            if (alertPointTypes[i] > m_lastAlertPoint)
                m_lastAlertPoint = alertPointTypes[i];
            if (alertPointTypes[i] < m_firstAlertPoint)
                m_firstAlertPoint = alertPointTypes[i];
        }
        m_alertPointOfType = new unsigned[m_lastAlertPoint - m_firstAlertPoint + 1];
        m_alertPoints = (CGMapStyleTopTarget *)operator new(m_alertPointCount * sizeof(CGMapStyleTopTarget));
        if (m_alertPointOfType && m_alertPoints) {
            memset(m_alertPointOfType, 0, (m_lastAlertPoint - m_firstAlertPoint + 1) * sizeof(unsigned));
            for (i = 0; i < m_alertPointCount; i++) {
                m_alertPointOfType[alertPointTypes[i]] = i;
                new (&m_alertPoints[i]) CGMapStyleTopTarget(this, CGMapStyleTopTarget::KindAlertPoint, alertPointTypes[i]);
            }
        }
    }
    m_cities = (CGMapStyleCity *)operator new(2 * CityCount * sizeof(CGMapStyleCity));
    if (m_cities) {
        m_cityCount = 2 * CityCount;
        for (i = 0; i < CityCount; i++) {
            new (&m_cities[i]) CGMapStyleCity(this, i + FirstCityType, 0);
            new (&m_cities[i + CityCount]) CGMapStyleCity(this, i + FirstCityType, 1);
        }
    }
    m_areas.loadAreas();
    m_path.set(textTmc, 3);
    m_path.set(textExtractSigns, 6);
    m_properties.flag(m_path, &m_1536);
    m_path.set(textTmc, 3);
    m_path.set(textColoredSigns, 6);
    int isColored = 0;
    if (m_properties.number(m_path, &isColored) == 1)
        m_isRouteStyleForced = isColored != 0;
    m_path.set(textEventMap, 6);
    if (m_properties.data(m_path, &m_eventMap, &m_eventMapCount) && m_eventMap) {
        m_eventOrder = *m_eventMap++;
        m_eventMapCount--;
    }
    m_eventLineCount = 0;
    while (1) {
        sprintf(name, textEventLine, m_eventLineCount);
        m_path.set(name, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_eventLineCount++;
    }
    if (m_eventLineCount) {
        m_eventLines = (CGMapStyleEventLine *)operator new(m_eventLineCount * sizeof(CGMapStyleEventLine));
        if (m_eventLines) {
            for (i = 0; i < (unsigned)m_eventLineCount; i++) {
                sprintf(name, textEventLine, i);
                int hash = hashName(name, -1);
                new (&m_eventLines[i]) CGMapStyleEventLine(this, hash);
            }
        } else
            m_eventLineCount = 0;
    }
    m_routeEventLineCount = 0;
    while (1) {
        sprintf(name, textRouteEventLine, m_routeEventLineCount);
        m_path.set(name, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_routeEventLineCount++;
    }
    if (m_routeEventLineCount) {
        m_routeEventLines = (CGMapStyleEventLine *)operator new(m_routeEventLineCount * sizeof(CGMapStyleEventLine));
        if (m_routeEventLines) {
            for (i = 0; i < (unsigned)m_routeEventLineCount; i++) {
                sprintf(name, textRouteEventLine, i);
                int hash = hashName(name, -1);
                new (&m_routeEventLines[i]) CGMapStyleEventLine(this, hash);
            }
        } else
            m_routeEventLineCount = 0;
    }
    m_bothSidesEventLineCount = 0;
    while (1) {
        sprintf(name, textBothSidesEventLine, m_bothSidesEventLineCount);
        m_path.set(name, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_bothSidesEventLineCount++;
    }
    if (m_bothSidesEventLineCount) {
        m_bothSidesEventLines = (CGMapStyleEventLine *)operator new(m_bothSidesEventLineCount * sizeof(CGMapStyleEventLine));
        if (m_bothSidesEventLines) {
            for (i = 0; i < (unsigned)m_bothSidesEventLineCount; i++) {
                sprintf(name, textBothSidesEventLine, i);
                int hash = hashName(name, -1);
                new (&m_bothSidesEventLines[i]) CGMapStyleEventLine(this, hash);
            }
        } else
            m_bothSidesEventLineCount = 0;
    }
    m_bothSidesRouteEventLineCount = 0;
    while (1) {
        sprintf(name, textBothSidesRouteEventLine, m_bothSidesRouteEventLineCount);
        m_path.set(name, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_bothSidesRouteEventLineCount++;
    }
    if (m_bothSidesRouteEventLineCount) {
        m_bothSidesRouteEventLines = (CGMapStyleEventLine *)operator new(m_bothSidesRouteEventLineCount * sizeof(CGMapStyleEventLine));
        if (m_bothSidesRouteEventLines) {
            for (i = 0; i < (unsigned)m_bothSidesRouteEventLineCount; i++) {
                sprintf(name, textBothSidesRouteEventLine, i);
                int hash = hashName(name, -1);
                new (&m_bothSidesRouteEventLines[i]) CGMapStyleEventLine(this, hash);
            }
        } else
            m_bothSidesRouteEventLineCount = 0;
    }
    m_path.set(textAttribute, 6);
    const SGMapStyleTmcMarkerEntry *entries = 0;
    m_path.set(textEvent, 5);
    if (m_properties.tmcMarkers(m_path, &entries)) {
        int hash = hashName(textEvent, -1);
        m_events = new CGMapStyleEvent(this, hash);
        if (m_events)
            m_eventCount = 1;
    } else {
        i = 0;
        sprintf(name, textFirstEvent);
        m_path.set(name, 5);
        while (m_properties.tmcMarkers(m_path, &entries)) {
            i++;
            sprintf(name, textEventNumber, i);
            m_path.set(name, 5);
        }
        if (i) {
            m_events = (CGMapStyleEvent *)operator new(i * sizeof(CGMapStyleEvent));
            if (m_events) {
                m_eventCount = i;
                for (i = 0; i < (unsigned)m_eventCount; i++) {
                    sprintf(name, textEventNumber, i);
                    int hash = hashName(name, -1);
                    new (&m_events[i]) CGMapStyleEvent(this, hash);
                }
            }
        }
    }
    m_path.set(textRouteEvent, 5);
    if (m_properties.tmcMarkers(m_path, &entries)) {
        int hash = hashName(textRouteEvent, -1);
        m_routeEvents = new CGMapStyleEvent(this, hash);
        if (m_routeEvents)
            m_routeEventCount = 1;
    } else {
        i = 0;
        sprintf(name, textFirstRouteEvent);
        m_path.set(name, 5);
        while (m_properties.tmcMarkers(m_path, &entries)) {
            i++;
            sprintf(name, textRouteEventNumber, i);
            m_path.set(name, 5);
        }
        if (i) {
            m_routeEvents = (CGMapStyleEvent *)operator new(i * sizeof(CGMapStyleEvent));
            if (m_routeEvents) {
                m_routeEventCount = i;
                for (i = 0; i < (unsigned)m_routeEventCount; i++) {
                    sprintf(name, textRouteEventNumber, i);
                    int hash = hashName(name, -1);
                    new (&m_routeEvents[i]) CGMapStyleEvent(this, hash);
                }
            }
        }
    }
    m_path.set(textBothSidesEvent, 5);
    if (m_properties.tmcMarkers(m_path, &entries)) {
        int hash = hashName(textBothSidesEvent, -1);
        m_bothSidesEvents = new CGMapStyleEvent(this, hash);
        if (m_bothSidesEvents)
            m_bothSidesEventCount = 1;
    } else {
        i = 0;
        sprintf(name, textFirstBothSidesEvent);
        m_path.set(name, 5);
        while (m_properties.tmcMarkers(m_path, &entries)) {
            i++;
            sprintf(name, textBothSidesEventNumber, i);
            m_path.set(name, 5);
        }
        if (i) {
            m_bothSidesEvents = (CGMapStyleEvent *)operator new(i * sizeof(CGMapStyleEvent));
            if (m_bothSidesEvents) {
                m_bothSidesEventCount = i;
                for (i = 0; i < (unsigned)m_bothSidesEventCount; i++) {
                    sprintf(name, textBothSidesEventNumber, i);
                    int hash = hashName(name, -1);
                    new (&m_bothSidesEvents[i]) CGMapStyleEvent(this, hash);
                }
            }
        }
    }
    m_path.set(textBothSidesRouteEvent, 5);
    if (m_properties.tmcMarkers(m_path, &entries)) {
        int hash = hashName(textBothSidesRouteEvent, -1);
        m_bothSidesRouteEvents = new CGMapStyleEvent(this, hash);
        if (m_bothSidesRouteEvents)
            m_bothSidesRouteEventCount = 1;
    } else {
        i = 0;
        sprintf(name, textFirstBothSidesRouteEvent);
        m_path.set(name, 5);
        while (m_properties.tmcMarkers(m_path, &entries)) {
            i++;
            sprintf(name, textBothSidesRouteEventNumber, i);
            m_path.set(name, 5);
        }
        if (i) {
            m_bothSidesRouteEvents = (CGMapStyleEvent *)operator new(i * sizeof(CGMapStyleEvent));
            if (m_bothSidesRouteEvents) {
                m_bothSidesRouteEventCount = i;
                for (i = 0; i < (unsigned)m_bothSidesRouteEventCount; i++) {
                    sprintf(name, textBothSidesRouteEventNumber, i);
                    int hash = hashName(name, -1);
                    new (&m_bothSidesRouteEvents[i]) CGMapStyleEvent(this, hash);
                }
            }
        }
    }
    m_path.set(textEventStyles, 6);
    m_eventStyleCount = m_properties.eventStyles(m_path, &m_eventStyles);
    if (!m_eventStyleCount || !m_eventStyles)
        m_eventPointCount = 1;
    else {
        int last;
        for (i = 0, last = 0; i < m_eventStyleCount; i++) {
            if (m_eventStyles[i].m_style > last)
                last = m_eventStyles[i].m_style;
        }
        m_eventPointCount = last + 1;
    }
    m_eventPoints = (CGMapStylePOI *)operator new(m_eventPointCount * sizeof(CGMapStylePOI));
    if (m_eventPoints) {
        for (i = 0; i < m_eventPointCount; i++)
            ::new (&m_eventPoints[i]) CGMapStylePOI(this, i, &m_shadow);
    }
    m_streets.load();
    m_path.set(textRoute, 3);
    m_path.set(textRoute, 5);
    m_routeTracesCount = 0;
    while (1) {
        sprintf(name, textNumber, m_routeTracesCount);
        m_path.set(name, 6);
        if (!m_properties.data(m_path, &data, &size))
            break;
        m_routeTracesCount++;
    }
    if (m_routeTracesCount) {
        m_routeTraces = (CGMapStyleRouteTraces *)operator new(m_routeTracesCount * sizeof(CGMapStyleRouteTraces));
        if (m_routeTraces) {
            for (i = 0; i < m_routeTracesCount; i++) {
                int hash = hashName(textRoute, -1);
                new (&m_routeTraces[i]) CGMapStyleRouteTraces(this, hash, i);
            }
        } else
            m_routeTracesCount = 0;
    }
    const SGMapStreetRule *rules = 0;
    m_path.set(textRules, 6);
    unsigned ruleCount = m_properties.streetRules(m_path, &rules);
    if (rules) {
        unsigned last;
        for (i = 0, last = 0; i < ruleCount; i++) {
            if (rules[i].m_style > last)
                last = rules[i].m_style;
        }
        m_ruleTraces = (CGMapStyleRouteTraces *)operator new((last + 1) * sizeof(CGMapStyleRouteTraces));
        m_tracesOfRule = new CGMapStyle *[last + 1];
        if (m_ruleTraces) {
            m_ruleTracesCount = last + 1;
            for (i = 0; i < m_ruleTracesCount; i++) {
                int hash = hashName(textRuledRoute, -1);
                new (&m_ruleTraces[i]) CGMapStyleRouteTraces(this, hash, i);
                m_tracesOfRule[i] = &m_ruleTraces[i];
            }
        }
    }
    if (rules && m_ruleTracesCount && m_ruleTraces) {
        m_rules.setClassCount(m_routeTracesCount);
        m_rules.add(rules, ruleCount, (CGMapStyleStreet **)m_tracesOfRule);
    }
    loadNamingAttributes();
    m_path.set(textSky, 6);
    m_path.set(textBird, 2);
    if (m_properties.data(m_path, &data, &size) == 1)
        m_1532 = new CGMapStyleSky(this);
    else {
        m_path.set(text3D, 2);
        if (m_properties.data(m_path, &data, &size) == 1)
            m_1532 = new CGMapStyleSky(this);
    }
    m_path.set(text2D, 2);
    m_path.set(textGlobe, 6);
    const unsigned *globe = 0;
    unsigned globeCount = 0;
    if (m_properties.data(m_path, &globe, &globeCount) == 1 && globeCount == 2 && globe) {
        m_maximumScale = globe[0];
        m_2336 = globe[1];
    }
    m_path.set(textHeightScale, 6);
    unsigned heightScale = 0;
    if (m_properties.number(m_path, (int *)&heightScale))
        m_heightScale = heightScale / 65536.0f;
    m_path.set(textNormalScale, 6);
    unsigned normalScale = 0;
    if (m_properties.number(m_path, (int *)&normalScale))
        m_normalScale = normalScale / 65536.0f;
    m_path.set(textAccuracy, 6);
    data = 0;
    unsigned accuracyCount = 0;
    if (m_properties.data(m_path, &data, &accuracyCount) == 1) {
        m_accuracies = data;
        m_accuracyCount = accuracyCount / 2;
    }
    m_path.set(textTerrainScale, 6);
    int value = 0;
    if (m_properties.number(m_path, (int *)&value) == 1)
        m_terrainScale = value;
    m_path.set(textTmcStyleSet, 6);
    value = 0;
    if (m_properties.number(m_path, (int *)&value) == 1)
        m_hasTmcStyles = value != 0;
    m_path.set(textLoadScale, 6);
    size = 0;
    if (m_properties.number(m_path, (int *)&size))
        m_density = size / 65536.0f;
    m_path.set(textBrunnelScale, 6);
    size = 0;
    if (m_properties.number(m_path, (int *)&size))
        m_2396[0] = size;
    m_path.set(textBrunnelClass, 6);
    size = 0;
    if (m_properties.number(m_path, (int *)&size))
        m_2396[1] = size;
    m_path.set(textFogAngle, 6);
    size = 0;
    if (m_properties.number(m_path, (int *)&size))
        m_2396[2] = size;
    m_path.set(textNaming, 3);
    m_path.set(textNamingDepthTest, 6);
    data = 0;
    size = 0;
    if (m_properties.data(m_path, &data, &size) == 1 && size == 2) {
        m_namingDepthScale = data[1] / 65536.0f;
        m_isNamingDepthTested = data[0] != 0;
    }
    m_path.set(textCityModelDepthTest, 6);
    value = 0;
    if (m_properties.number(m_path, (int *)&value) == 1)
        m_isCityModelDepthTestDisabled = value != 0;
    update(1, 0, 0, 0);
}
