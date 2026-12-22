/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLaneInfoC1Ev=0x085cc16c _ZN26CHmiTrailMemoryUtilizationC1Ev=0x085cc370 */
#include "CHBString.h"

struct CNavLaneInfo {
    CNavLaneInfo();
    CHBString toString() const __asm__("FUN_085cc1b4");

    unsigned char m_laneType;
    signed char m_direction1;
    int m_attribute1;
    signed char m_direction2;
    int m_attribute2;
    signed char m_direction3;
    int m_attribute3;
    signed char m_direction4;
    int m_attribute4;
    signed char m_direction5;
    int m_attribute5;
    signed char m_direction6;
    int m_attribute6;
    unsigned char m_restriction;
    unsigned char m_recommended;
};

class CNavTrailMemoryUtilization {
public:
    int freeTracePoints() const __asm__("FUN_085cccf0");
    int tracePointCount() const __asm__("FUN_085ccd00");
    unsigned char utilization() const __asm__("FUN_085ccd10");
    unsigned short recordedDistance() const __asm__("FUN_085ccd24");
    unsigned short remainingDistance() const __asm__("FUN_085ccd38");
    unsigned short remainingTime() const __asm__("FUN_085ccd4c");
};

struct CHmiTrailMemoryUtilization {
    CHmiTrailMemoryUtilization();
    CHBString toString() const __asm__("FUN_085cc398");

    int m_freeTracePoints;
    int m_tracePointCount;
    unsigned char m_utilization;
    unsigned short m_recordedDistance;
    unsigned short m_remainingDistance;
    unsigned short m_remainingTime;
};

struct CNavManeuverElement {
    CHBString toString() const __asm__("FUN_085ceb54");

    int m_element;
    unsigned char m_direction;
    unsigned char m_attribute;
};

void convertTrailMemoryUtilization(const CNavTrailMemoryUtilization &state, CHmiTrailMemoryUtilization &info) __asm__("FUN_085cceb4");
void appendQuotedName(void *writer, const CHBString &first, const CHBString &last, CHBString &line) __asm__("FUN_085cbc70");

extern const char sLane[] __asm__("s_0958ae90");
extern const char sTrace[] __asm__("s_0958af04");
extern const char sManeuverElement[] __asm__("s_0958b358");
extern const char sQuotedNames[] __asm__("s_0958ad28");
extern const char sQuotedName[] __asm__("s_0958ad30");

CNavLaneInfo::CNavLaneInfo()
    : m_laneType(0),
      m_direction1(-1), m_attribute1(0),
      m_direction2(-1), m_attribute2(0),
      m_direction3(-1), m_attribute3(0),
      m_direction4(-1), m_attribute4(0),
      m_direction5(-1), m_attribute5(0),
      m_direction6(-1), m_attribute6(0),
      m_restriction(2),
      m_recommended(0)
{
}

CHBString CNavLaneInfo::toString() const
{
    CHBString text;
    text.format(sLane, m_laneType, m_direction1, m_attribute1, m_direction2, m_attribute2, m_direction3, m_attribute3,
                m_direction4, m_attribute4, m_direction5, m_attribute5, m_direction6, m_attribute6, m_restriction, m_recommended);
    return text;
}

CHmiTrailMemoryUtilization::CHmiTrailMemoryUtilization()
    : m_freeTracePoints(0),
      m_tracePointCount(0),
      m_utilization(0),
      m_recordedDistance(0),
      m_remainingDistance(0xffff),
      m_remainingTime(0xffff)
{
}

CHBString CHmiTrailMemoryUtilization::toString() const
{
    CHBString text;
    text.format(sTrace, m_freeTracePoints, m_tracePointCount, m_utilization, m_recordedDistance, m_remainingDistance, m_remainingTime);
    return text;
}

CHBString CNavManeuverElement::toString() const
{
    CHBString text;
    text.format(sManeuverElement, m_element, m_direction, m_attribute);
    return text;
}

void convertTrailMemoryUtilization(const CNavTrailMemoryUtilization &state, CHmiTrailMemoryUtilization &info)
{
    info.m_freeTracePoints = state.freeTracePoints();
    info.m_tracePointCount = state.tracePointCount();
    info.m_utilization = state.utilization();
    info.m_recordedDistance = state.recordedDistance();
    info.m_remainingDistance = state.remainingDistance();
    info.m_remainingTime = state.remainingTime();
}

static inline int isEmpty(const CHBString &text)
{
    return text.length() == 0;
}

void appendQuotedName(void *, const CHBString &first, const CHBString &last, CHBString &line)
{
    CHBString text;
    if (!isEmpty(first) || !isEmpty(last)) {
        if (!isEmpty(first) && !isEmpty(last))
            text.format(sQuotedNames, first.c_str(), last.c_str());
        else if (!isEmpty(first))
            text.format(sQuotedName, first.c_str());
        else
            text.format(sQuotedName, last.c_str());
        line += text;
    }
}
