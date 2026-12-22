/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZTV34CNavWaypointGuidanceStatusFunction=0x0985fa54 _ZN34CNavWaypointGuidanceStatusFunctionC1Ev=0x08e0d890 _ZTV26CNavWaypointStatusFunction=0x0985facc _ZN26CNavWaypointStatusFunctionC1Ev=0x08e0db84 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV24CNavNextWaypointFunction=0x0985fbbc _ZN24CNavNextWaypointFunctionC1Ev=0x08e0dfac _ZTV27CNavWaypointCompassFunction=0x0985fc34 _ZN27CNavWaypointCompassFunctionC1Ev=0x08e0e338 _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZTV27CNavWaypointArrivalFunction=0x0985fcac _ZN27CNavWaypointArrivalFunctionC1Ev=0x08e0e6c8 _ZTV25CNavWaypointSpeedFunction=0x0985fd24 _ZN25CNavWaypointSpeedFunctionC1Ev=0x08e0e9dc _ZTV28CNavWaypointAltitudeFunction=0x0985fd9c _ZN28CNavWaypointAltitudeFunctionC1Ev=0x08e0ecf0 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZTV28CNavWaypointPositionFunction=0x0985ff04 _ZN28CNavWaypointPositionFunctionC1Ev=0x08e0f480 _ZTV25CNavWaypointTrackFunction=0x0985ff7c _ZN25CNavWaypointTrackFunctionC1Ev=0x08e0f8c8 */
#include "CNavWaypointStatusFunctions.h"

extern const CMostRange waypointCompassHeadingRange __asm__("d_09d104c8");

CNavWaypointGuidanceStatusFunction::CNavWaypointGuidanceStatusFunction()
    : m_active(0, ulongRange), m_mode(0, ulongRange), m_routeId(0, ulongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfa7;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_active);
    m_status.append(&m_mode);
    m_status.append(&m_routeId);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CNavWaypointStatusFunction::CNavWaypointStatusFunction()
    : m_state(0, ulongRange), m_count(0, ulongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf94;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_state);
    m_status.append(&m_count);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavNextWaypointFunction::CNavNextWaypointFunction()
    : m_index(0, byteRange), m_distance(0, ulongRange), m_direction(0, ulongRange), m_time(0, ulongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf96;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_index);
    m_status.append(&m_distance);
    m_status.append(&m_direction);
    m_status.append(&m_time);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(4, 0);
}

CNavWaypointCompassFunction::CNavWaypointCompassFunction()
    : m_heading(0, waypointCompassHeadingRange), m_bearing(0, ulongRange), m_distance(0, ulongRange),
      m_state(0, ulongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf9f;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_heading);
    m_status.append(&m_bearing);
    m_status.append(&m_distance);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(4, 0);
}

CNavWaypointArrivalFunction::CNavWaypointArrivalFunction()
    : m_distance(0x80000000, longRange), m_time(0), m_state(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf97;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_distance);
    m_status.append(&m_time);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CNavWaypointSpeedFunction::CNavWaypointSpeedFunction()
    : m_speed(0x80000000, longRange), m_average(0), m_state(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf98;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_speed);
    m_status.append(&m_average);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CNavWaypointAltitudeFunction::CNavWaypointAltitudeFunction()
    : m_altitude(0, byteRange), m_state(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf99;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_altitude);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavWaypointPositionFunction::CNavWaypointPositionFunction()
    : m_longitude(0, tagRange), m_latitude(-32768, shortRange), m_altitude(-32768, shortRange),
      m_heading(-32768, shortRange), m_state(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf9c;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(5);
    m_status.append(&m_longitude);
    m_status.append(&m_latitude);
    m_status.append(&m_altitude);
    m_status.append(&m_heading);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_longitude);
    m_error.set(5, 0);
}

CNavWaypointTrackFunction::CNavWaypointTrackFunction()
    : m_index(0, tagRange), m_count(-32768, shortRange), m_length(-32768, shortRange), m_time(-32768, shortRange),
      m_state(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf9d;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(5);
    m_status.append(&m_index);
    m_status.append(&m_count);
    m_status.append(&m_length);
    m_status.append(&m_time);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_index);
    m_error.set(5, 0);
}
