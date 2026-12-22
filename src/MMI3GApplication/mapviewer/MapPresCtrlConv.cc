/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CPPosInfoC1Ev=0x0855e2a0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10CSegmentIdC2Ev=0x0855e086 _ZN11CNavSegmentC1Ev=0x0855e086 _ZN10CSegmentIdC1Ev=0x0855e086 _ZN15CNavSegmentListC1Ev=0x0855e124 _ZN20CDestinationFlagListC1Ev=0x08110bf0 _ZN20CDestinationFlagListD1Ev=0x08111c58 _ZN16CDestinationFlagC1Ev=0x08d66ca8 _ZN12CGeoPositionC1ERKiS1_=0x080c0750 _ZN12CGeoPositionD1Ev=0x0834043a _ZN13CMapRectangleC1Ev=0x0855e078 _ZN17CMapRectangleListC1Ev=0x0855e094 */
#include "MapPresCtrlConv.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceConv __asm__("d_09ce0348");

extern const char s_zoomEngineFailed[] __asm__("s_0955d248");
extern const char s_add[] __asm__("s_0955d27c");
extern const char s_clear[] __asm__("s_0955d280");
extern const char s_remove[] __asm__("s_0955d288");
extern const char s_replace[] __asm__("s_0955d290");
extern const char s_unknown[] __asm__("s_0955d298");
extern const char s_gotPOI[] __asm__("s_0955d2b8");
extern const char s_gotInvalid[] __asm__("s_0955d2f0");
extern const char s_gotLocation[] __asm__("s_0955d330");
extern const char s_gotPersonalDest[] __asm__("s_0955d368");
extern const char s_gotNamedPOI[] __asm__("s_0955d3a8");
extern const char s_gotPOIContainer[] __asm__("s_0955d3dc");
extern const char s_gotTmcMessage[] __asm__("s_0955d420");
extern const char s_gotArea[] __asm__("s_0955d458");
extern const char s_unknownType[] __asm__("s_0955d490");
extern const char s_positionInfo[] __asm__("s_0955d4d0");
extern const char s_detail[] __asm__("s_0955d510");
extern const char s_guidable[] __asm__("s_0955d530");
extern const char s_location[] __asm__("s_0955d550");
extern const char s_flag[] __asm__("s_0955d570");
extern const char s_value[] __asm__("s_0955d59c");
extern const char s_viewSetId[] __asm__("s_0955d5a4");
extern const char s_intersectionView[] __asm__("s_0955d5b0");
extern const char s_junctionView[] __asm__("s_0955d5c8");
extern const char s_invalidView[] __asm__("s_0955d5dc");
extern const char s_mapView[] __asm__("s_0955d5f0");
extern const char s_rgsView[] __asm__("s_0955d600");
extern const char s_segment[] __asm__("s_0955d610");

int convertZoomEngineState(const int &state)
{
    CHBTrace trace(&traceConv);
    int result;
    switch (state) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        result = 4;
        trace.warning(s_zoomEngineFailed);
        break;
    }
    return result;
}

CHBString destinationCommandToString(const int &command)
{
    switch (command) {
    case 0:
        return s_add;
    case 1:
        return s_clear;
    case 2:
        return s_remove;
    case 3:
        return s_replace;
    default:
        return s_unknown;
    }
}

CPPosInfo convertToCPPosInfo(const CPositionInfo &position)
{
    CHBTrace trace(&traceConv);
    CPPosInfo result;
    switch (position.m_type) {
    case 3:
        trace.info(s_gotPOI);
        result.m_type = 1;
        break;
    case 11:
        trace.info(s_gotInvalid);
        result.m_type = 6;
        break;
    case 0:
        trace.info(s_gotLocation);
        result.m_type = 0;
        break;
    case 5:
        trace.info(s_gotPersonalDest, position.m_id);
        result.m_type = 5;
        break;
    case 1:
        trace.info(s_gotNamedPOI, position.m_location.poiName().c_str());
        result.m_type = 1;
        break;
    case 6:
        trace.info(s_gotPOIContainer, position.m_id);
        result.m_type = 3;
        break;
    case 4:
        trace.info(s_gotTmcMessage);
        result.m_type = 4;
        break;
    case 7:
        trace.info(s_gotArea, position.m_name.c_str());
        result.m_type = 7;
        break;
    default:
        result.m_type = 6;
        trace.warning(s_unknownType);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(s_positionInfo, position.m_location.name().c_str(), position.m_id, position.m_flagType, position.m_poiIndex);
    if (trace.isEnabled(64))
        trace.debug(s_detail, position.m_location.detail().toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_guidable, position.m_location.guidable().toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_location, position.m_location.location().toString().c_str());
    result.m_id = position.m_id;
    const CMapRectangle &area = position.m_area;
    result.m_area.m_right = area.m_right;
    result.m_area.m_bottom = area.m_bottom;
    result.m_area.m_left = area.m_left;
    result.m_area.m_top = area.m_top;
    result.m_location.set(position.m_location);
    result.m_name = position.m_name;
    return result;
}

CHBString toString(const CDestinationFlagList &flags)
{
    CHBString text;
    CHBString result;
    for (int i = 0; i < flags.count(); i++) {
        const CDestinationFlag &typeFlag = flags.at(i);
        const CDestinationFlag &handleFlag = flags.at(i);
        const CDestinationFlag &indexFlag = flags.at(i);
        text.format(s_flag, typeFlag.m_type, handleFlag.m_handle, indexFlag.m_index, flags.at(i).m_position.toString().c_str());
        result.append(text);
    }
    return result;
}

CHBString toString(const CIntList &values)
{
    CHBString text;
    CHBString result;
    for (int i = 0; i < values.count(); i++) {
        text.format(s_value, values.at(i));
        result.append(text);
    }
    return result;
}

CHBString toString(const CMapViewSet &views)
{
    CHBString result;
    CHBString text;
    result.format(s_viewSetId, views.m_id);
    for (int i = 0; i < views.m_views.count(); i++) {
        switch (views.m_views.at(i).m_type) {
        case 2:
            text.format(s_intersectionView, views.m_views.at(i).m_view);
            break;
        case 3:
            text.format(s_junctionView, views.m_views.at(i).m_view);
            break;
        case 4:
            text.format(s_invalidView, views.m_views.at(i).m_view);
            break;
        case 0:
            text.format(s_mapView, views.m_views.at(i).m_view);
            break;
        case 1:
            text.format(s_rgsView, views.m_views.at(i).m_view);
            break;
        }
        result.append(text);
    }
    return result;
}

CNavSegmentList convertToCPNavSegmentIDList(const CRouteSegmentList &segments)
{
    CHBTrace trace(&traceConv);
    CNavSegmentList result;
    CNavSegment segment;
    for (int i = 0; i < segments.count(); i++) {
        segment.m_changeIndicator = segments.at(i).m_changeIndicator;
        segment.m_isComplete = segments.at(i).m_isComplete;
        const CSegmentReference &reference = segments.at(i).m_reference;
        reference.get(segment.m_segment.m_id[0], segment.m_segment.m_id[1], segment.m_segment.m_id[2], segment.m_segment.m_id[3]);
        if (trace.isEnabled(64))
            trace.debug(s_segment, segment.m_changeIndicator, segment.m_isComplete, segment.m_segment.toString().c_str());
        result.append(segment);
    }
    return result;
}

CDestinationFlagList convertTopDestinations(const CTopDestinationList &destinations)
{
    CHBTrace trace(&traceConv);
    CDestinationFlagList result;
    CDestinationFlag flag;
    for (int i = 0; i < destinations.count(); i++) {
        flag.m_index = destinations.at(i).m_index;
        flag.m_position = CGeoPosition(destinations.at(i).m_longitude, destinations.at(i).m_latitude);
        flag.m_type = 2;
        if (destinations.at(i).m_handle)
            flag.m_handle = destinations.at(i).m_handle;
        result.append(flag);
    }
    return result;
}

CMapRectangleList convertRectangles(CMapRectangleList &rectangles)
{
    CHBTrace trace(&traceConv);
    CMapRectangleList result;
    CMapRectangle rectangle;
    for (int i = 0; i < rectangles.count(); i++) {
        rectangle.m_right = rectangles.at(i).m_right;
        rectangle.m_bottom = rectangles.at(i).m_bottom;
        rectangle.m_left = rectangles.at(i).m_left;
        rectangle.m_top = rectangles.at(i).m_top;
        result.append(rectangle);
    }
    return result;
}
