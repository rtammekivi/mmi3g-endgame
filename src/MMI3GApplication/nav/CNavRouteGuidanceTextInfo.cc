/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextD1Ev=0x081b086c _ZN20SSignpostDescriptionC1Ev=0x081cfe28 _ZN20SSignpostDescriptionD1Ev=0x081cfe44 _ZN16SLaneDescriptionC1Ev=0x081cfcbc _ZN16SLaneDescriptionD1Ev=0x081cfcdc _ZN10CLaneEntryC1Ev=0x08e3c57c _ZN10CLaneEntryD1Ev=0x08e3c5b8 */
#include "CSNCNavRouteGuidanceImpl.h"

extern const CHBTraceInfo traceNextPositionInfo __asm__("d_09a768b4");
extern const CHBTraceInfo traceNextTurnToInfo __asm__("d_09a768c0");
extern const CHBTraceInfo traceTurnToInfo __asm__("d_09a768cc");
extern const CHBTraceInfo traceCurrentPositionInfo __asm__("d_09a768d8");
extern const char textNextPositionInfo[] __asm__("s_09414970");
extern const char textNextTurnToInfo[] __asm__("s_09414998");
extern const char textTurnToInfo[] __asm__("s_094149bc");
extern const char textCurrentPositionInfo[] __asm__("s_094149dc");

enum {
    MAX_SIGNPOST_ENTRIES = 32,
    MAX_LANES = 33,
    LANE_DIRECTIONS = 8
};

void CNavRouteGuidanceTextInfo::readRG_NextPositionInfo(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceNextPositionInfo);
    const SGuidanceTextResult *result = (const SGuidanceTextResult *)message;
    CNavText text(RG_StrToMOST(result->m_count, result->m_text));
    trace.info(textNextPositionInfo, text.c_str());
    m_impl->setNextPositionInfo(text);
}

void CNavRouteGuidanceTextInfo::readRG_NextTurnToInfo(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceNextTurnToInfo);
    const SGuidanceTextResult *result = (const SGuidanceTextResult *)message;
    CNavText text(RG_StrToMOST(result->m_count, result->m_text));
    trace.info(textNextTurnToInfo, text.c_str());
    m_impl->setNextTurnToInfo(text);
}

void CNavRouteGuidanceTextInfo::readRG_TurnToInfo(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceTurnToInfo);
    const SGuidanceTextResult *result = (const SGuidanceTextResult *)message;
    CNavText text(RG_StrToMOST(result->m_count, result->m_text));
    trace.info(textTurnToInfo, text.c_str());
    m_impl->setTurnToInfo(text);
}

void CNavRouteGuidanceTextInfo::readRG_CurrentPositionInfo(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceCurrentPositionInfo);
    const SGuidanceTextResult *result = (const SGuidanceTextResult *)message;
    CNavText text(RG_StrToMOST(result->m_count, result->m_text));
    trace.info(textCurrentPositionInfo, text.c_str());
    m_impl->setCurrentPositionInfo(text);
}

void CNavRouteGuidanceTextInfo::readRG_Signpost(const SNavCoreMessage *message)
{
    const SSignpostResult *result = (const SSignpostResult *)message;
    int remaining = result->m_remaining;
    if (remaining >= 0) {
        if (m_signpost.count() < MAX_SIGNPOST_ENTRIES) {
            {
                CNavText text(result->m_text);
                m_signpost.append(result->m_type, result->m_icon, result->m_color, text);
            }
            if (remaining)
                return;
        }
        m_impl->setSignpost(m_signpost);
        m_signpost.clear();
    } else {
        m_signpost.clear();
        m_impl->setSignpost(m_signpost);
    }
}

void CNavRouteGuidanceTextInfo::readRG_SignpostDescription(const SNavCoreMessage *message)
{
    const SSignpostDescriptionResult *result = (const SSignpostDescriptionResult *)message;
    const void *data = result->m_data;
    int size = (unsigned short)result->m_size;
    SSignpostDescription description;
    description.m_id = result->m_id;
    description.m_data.reserve(size);
    if (description.m_data.append(data, size) == size)
        m_impl->setSignpostDescription(description);
}

void CNavRouteGuidanceTextInfo::readLR_LaneDescription(const SNavCoreMessage *message)
{
    const SLaneResult &result = ((const SLaneDescriptionResult *)message)->m_result;
    unsigned char type = result.m_type;
    unsigned char position = result.m_position;
    SLaneDescription lanes;
    lanes.m_type = type;
    lanes.m_position = position;
    int count = result.m_count;
    if (count < 0)
        count = 0;
    if (count > MAX_LANES)
        count = MAX_LANES;
    CLaneEntry entry;
    CLaneList &list = lanes.m_lanes;
    for (int i = 0; i < count; ++i) {
        entry.m_directions.resize(0, 0);
        entry.m_type = result.m_lanes[i].m_type;
        entry.m_marking = result.m_lanes[i].m_marking;
        for (int j = 2; j < LANE_DIRECTIONS; ++j) {
            unsigned char direction = ((const unsigned char *)&result.m_lanes[i])[j];
            entry.m_directions.append(direction);
        }
        list.append(entry);
    }
    m_impl->setLaneDescription(lanes);
}
