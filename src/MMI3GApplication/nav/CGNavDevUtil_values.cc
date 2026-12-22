/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGManeuverStepC1Ev=0x0833f99c _ZN14CGManeuverStepD1Ev=0x0833fa22 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavSectionInfo.h"

extern const char s_parseStringForWgs84String[] __asm__("s_09845d98");
extern const char s_format[] __asm__("s_09845db8");
extern const char s_longiLati[] __asm__("s_09845dbc");
extern const CHBTraceInfo traceBaseCGNavDevUtilParseStringForWgs84 __asm__("d_09d0f77c");

int hbStringToInt(const char *text, char **end, int base) __asm__("FUN_0804a400");

static inline int isBefore(const CHBStringIterator &position, const CHBStringIterator &end)
{
    return (position == end) ^ 1;
}

int navParseGeoPos(const CHBString &text, CNavGeoPos &position)
{
    CHBTrace trace(&traceBaseCGNavDevUtilParseStringForWgs84);
    if (trace.isEnabled(64))
        trace.debug(s_parseStringForWgs84String, text.c_str());
    int isParsed = 0;
    CHBStringIterator separator;
    CHBString longitude;
    CHBString latitude;
    separator = text.find(CHBString(s_format));
    if (isBefore(separator, text.end())) {
        longitude = text.left(separator);
        ++separator;
        latitude = text.mid(separator);
        if (trace.isEnabled(64))
            trace.debug(s_longiLati, longitude.c_str(), latitude.c_str());
        position.setLatitude(hbStringToInt(latitude.c_str(), 0, 10));
        position.setLongitude(hbStringToInt(longitude.c_str(), 0, 10));
        isParsed = 1;
    }
    return isParsed;
}

const CGSegmentId &navSegmentId(CGSegmentId &segmentId, const CGNavDevSegmentId &source)
{
    int offset;
    int tile;
    int segment;
    int level;
    source.get(tile, segment, level, offset);
    segmentId.set(tile, segment, level, offset);
    return segmentId;
}

CGNavDevDetailInfo &CGNavDevDetailInfo::operator=(const CGNavDevDetailInfo &other)
{
    m_criterion = other.m_criterion;
    m_isPoi = other.m_isPoi;
    m_data = other.m_data;
    m_hasNumber = other.m_hasNumber;
    m_number = other.m_number;
    return *this;
}

void navManeuver(const CNavManeuverElements &elements, CGManeuverDescriptor &maneuver)
{
    CGManeuverStep element;
    for (int i = 0; i < elements.count(); i++) {
        element.m_angle = elements.at(i).m_angle;
        element.m_direction = elements.at(i).m_direction;
        element.m_type = elements.at(i).m_type;
        maneuver.append(element);
    }
}
