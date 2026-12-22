/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV21CNavRouteInfoFunction=0x0985d9f8 _ZN21CNavRouteInfoFunctionC1Ev=0x08e01770 _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 _ZTV23CNavRouteInfoExFunction=0x0985da70 _ZN23CNavRouteInfoExFunctionC1Ev=0x08e01bb8 _ZTV15CNavFunctiond67=0x0985dae8 _ZN15CNavFunctiond67C1Ev=0x08e02000 _ZTV27CNavDestinationInfoFunction=0x0985db60 _ZN27CNavDestinationInfoFunctionC1Ev=0x08e022a8 _ZTV24CNavWaypointInfoFunction=0x0985dbd8 _ZN24CNavWaypointInfoFunctionC1Ev=0x08e026f0 _ZN23CMostClassifiedPropertyC2Ev=0x08758df0 _ZTV25CNavRouteCriteriaFunction=0x0985e190 _ZN25CNavRouteCriteriaFunctionC1Ev=0x08e040ec _ZN11CHBParaBoolC1Ei=0x0809e614 _ZTV22CNavRouteCountFunction=0x0985e3d4 _ZN22CNavRouteCountFunctionC1Ev=0x08e04b3c _ZTV15CNavFunction27a=0x0985e5b4 _ZN15CNavFunction27aC1Ev=0x08e05270 _ZTV15CNavFunction47a=0x0985e62c _ZN15CNavFunction47aC1Ev=0x08e05620 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV20CNavLaneInfoFunction=0x0985e974 _ZN20CNavLaneInfoFunctionC1Ev=0x08e0627c _ZTV15CNavFunction47e=0x0985e9ec _ZN15CNavFunction47eC1Ev=0x08e064f0 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZTV15CNavFunctionf7f=0x0985ea64 _ZN15CNavFunctionf7fC1Ev=0x08e06758 _ZTV20CNavTurnListFunction=0x0985f394 _ZN20CNavTurnListFunctionC1Ev=0x08e0b00c _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZTV15CNavFunctionf8c=0x0985f40c _ZN15CNavFunctionf8cC1Ev=0x08e0b280 _ZTV15CNavFunctionfcf=0x0985f51c _ZN15CNavFunctionfcfC1Ev=0x08e0b748 _ZTV27CNavGuidanceVersionFunction=0x09861064 _ZN27CNavGuidanceVersionFunctionC1Ev=0x08e16ba0 _ZTV19CNavGpsInfoFunction=0x09860fec _ZN19CNavGpsInfoFunctionC1Ev=0x08e1663c _ZTV23CNavRouteStatusFunction=0x09860f74 _ZN23CNavRouteStatusFunctionC1Ev=0x08e15fe4 */
#include "CNavRouteInfoFunctions.h"

extern const CMostRange gpsInfoFixRange __asm__("d_09d10448");
extern const CMostRange gpsInfoVisibleRange __asm__("d_09d10438");
extern const CMostRange gpsInfoUsedRange __asm__("d_09d10428");
extern const CMostRange gpsInfoHdopRange __asm__("d_09d10418");
extern const CMostRange gpsInfoVdopRange __asm__("d_09d10408");
extern const CMostRange gpsInfoPdopRange __asm__("d_09d103f8");

CNavRouteInfoFunction::CNavRouteInfoFunction()
    : m_routeId(0, tagRange), m_distance(-32768, shortRange), m_deviation(-32768, shortRange),
      m_time(-32768, shortRange), m_isValid(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0x467;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(5);
    m_status.append(&m_routeId);
    m_status.append(&m_distance);
    m_status.append(&m_deviation);
    m_status.append(&m_time);
    m_status.append(&m_isValid);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_routeId);
    m_error.set(5, 0);
}

CNavRouteInfoExFunction::CNavRouteInfoExFunction()
    : m_routeId(0, tagRange), m_distance(0x80000000, longRange), m_deviation(0x80000000, longRange),
      m_time(0x80000000, longRange), m_isValid(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0xf67;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(5);
    m_status.append(&m_routeId);
    m_status.append(&m_distance);
    m_status.append(&m_deviation);
    m_status.append(&m_time);
    m_status.append(&m_isValid);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_routeId);
    m_error.set(5, 0);
}

CNavFunctiond67::CNavFunctiond67()
    : m_tag(0, tagRange), m_short0(-32768, shortRange), m_short1(-32768, shortRange), m_short2(-32768, shortRange),
      m_byte(0, byteRange), m_short3(-32768, shortRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd67;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(6);
    m_status.append(&m_tag);
    m_status.append(&m_short0);
    m_status.append(&m_short1);
    m_status.append(&m_short2);
    m_status.append(&m_byte);
    m_status.append(&m_short3);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag);
    m_error.set(6, 0);
}

CNavDestinationInfoFunction::CNavDestinationInfoFunction()
    : m_routeId(0, tagRange), m_distance(-32768, shortRange), m_deviation(-32768, shortRange),
      m_time(-32768, shortRange), m_isValid(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0x468;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(5);
    m_status.append(&m_routeId);
    m_status.append(&m_distance);
    m_status.append(&m_deviation);
    m_status.append(&m_time);
    m_status.append(&m_isValid);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_routeId);
    m_error.set(5, 0);
}

CNavWaypointInfoFunction::CNavWaypointInfoFunction()
    : m_routeId(0, tagRange), m_waypoint(0, byteRange), m_distance(-32768, shortRange),
      m_deviation(-32768, shortRange), m_time(-32768, shortRange), m_isValid(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0x469;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(6);
    m_status.append(&m_routeId);
    m_status.append(&m_waypoint);
    m_status.append(&m_distance);
    m_status.append(&m_deviation);
    m_status.append(&m_time);
    m_status.append(&m_isValid);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_routeId);
    m_get.append(&m_waypoint);
    m_error.set(6, 0);
}

CNavRouteCriteriaFunction::CNavRouteCriteriaFunction()
    : m_routeHandle(0, byteRange), m_criteria(0x80000000, longRange), m_dynamic(0, byteRange),
      m_options(0x80000000, longRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0xdf4;
    m_fieldCount = 4;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_routeHandle);
    m_status.append(&m_criteria);
    m_status.append(&m_dynamic);
    m_status.append(&m_options);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CNavRouteCountFunction::CNavRouteCountFunction()
    : m_progress(0)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x276;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_progress);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CNavFunction27a::CNavFunction27a()
    : m_short(-32768, shortRange), m_flag(0), m_byte(0, byteRange), m_long(0x80000000, longRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x27a;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_short);
    m_status.append(&m_flag);
    m_status.append(&m_byte);
    m_status.append(&m_long);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(4, 0);
}

CNavFunction47a::CNavFunction47a()
    : m_long(0x80000000, longRange), m_flag(0), m_byte(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x47a;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_long);
    m_status.append(&m_flag);
    m_status.append(&m_byte);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CNavLaneInfoFunction::CNavLaneInfoFunction()
    : m_state(0, byteRange), m_lanes(1024)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xe7e;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_state);
    m_status.append(&m_lanes);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavFunction47e::CNavFunction47e()
    : m_byte0(0, byteRange), m_byte1(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x47e;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_byte0);
    m_status.append(&m_byte1);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavFunctionf7f::CNavFunctionf7f()
    : m_long0(0x80000000, longRange), m_long1(0x80000000, longRange), m_long2(0x80000000, longRange),
      m_ulong(0, ulongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf7f;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_long0);
    m_status.append(&m_long1);
    m_status.append(&m_long2);
    m_status.append(&m_ulong);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(4, 0);
}

CNavTurnListFunction::CNavTurnListFunction()
    : m_routeId(0, tagRange), m_turns(4096)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf8b;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_routeId);
    m_status.append(&m_turns);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavFunctionf8c::CNavFunctionf8c()
    : m_tag0(0, tagRange), m_tag1(0, tagRange), m_tag2(0, tagRange), m_data(4096)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf8c;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_tag2);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunctionfcf::CNavFunctionfcf()
    : m_data(256)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfcf;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(1);
    m_set.append(&m_data);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CNavGuidanceVersionFunction::CNavGuidanceVersionFunction()
    : m_version(0, tagRange), m_supportedVersion(0, tagRange), m_data(8)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0xf64;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_version);
    m_status.append(&m_supportedVersion);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_version);
    m_error.set(3, 0);
}

CNavGpsInfoFunction::CNavGpsInfoFunction()
    : m_fix(0, gpsInfoFixRange), m_visible(0, gpsInfoVisibleRange), m_used(0, gpsInfoUsedRange),
      m_hdop(0, gpsInfoHdopRange), m_vdop(0, gpsInfoVdopRange), m_pdop(0, gpsInfoPdopRange), m_time(1024)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf43;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(7);
    m_status.append(&m_fix);
    m_status.append(&m_visible);
    m_status.append(&m_used);
    m_status.append(&m_hdop);
    m_status.append(&m_vdop);
    m_status.append(&m_pdop);
    m_status.append(&m_time);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(7, 0);
}

void CNavGpsInfoFunction::p2()
{
    p11();
    m_fix.reset();
    m_visible.reset();
    m_used.reset();
    m_hdop.reset();
    m_vdop.reset();
    m_pdop.reset();
    m_time.reset();
    m_c4 = 0;
}

CNavRouteStatusFunction::CNavRouteStatusFunction()
    : m_routeHandle(0, tagRange), m_state(0, byteRange), m_progress(0, tagRange), m_length(0x80000000, longRange),
      m_time(0x80000000, longRange), m_delay(0x80000000, longRange), m_criteria(0x80000000, longRange),
      m_avoided(0x80000000, longRange), m_options(0x80000000, longRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd64;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(9);
    m_status.append(&m_routeHandle);
    m_status.append(&m_state);
    m_status.append(&m_progress);
    m_status.append(&m_length);
    m_status.append(&m_time);
    m_status.append(&m_delay);
    m_status.append(&m_criteria);
    m_status.append(&m_avoided);
    m_status.append(&m_options);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(9, 0);
}
