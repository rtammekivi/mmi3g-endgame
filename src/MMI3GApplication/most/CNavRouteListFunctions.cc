/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV25CNavRouteSectionsFunction=0x0985df48 _ZN25CNavRouteSectionsFunctionC1Ev=0x08e03800 _ZTV15CNavFunction471=0x0985dfe0 _ZN15CNavFunction471C1Ev=0x08e03b9c _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CNavFunction472=0x0985e078 _ZN15CNavFunction472C1Ev=0x08e03e10 _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZTV21CNavRouteListFunction=0x09860edc _ZN21CNavRouteListFunctionC1Ev=0x08e15a8c _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZTV25CNavRouteSegmentsFunction=0x098609e4 _ZN25CNavRouteSegmentsFunctionC1Ev=0x08e13624 _ZN18CMostValuePropertyC2Ev=0x08098884 _ZTV26CNavSegmentsCancelFunction=0x09860a7c _ZN26CNavSegmentsCancelFunctionC1Ev=0x08e13f58 _ZTV25CNavDeviationInfoFunction=0x09860af4 _ZN25CNavDeviationInfoFunctionC1Ev=0x08e14280 _ZTV15CNavFunctionf7a=0x09860dcc _ZN15CNavFunctionf7aC1Ev=0x08e150b8 */
#include "CNavRouteListFunctions.h"

extern const CMostRange function472Byte0Range __asm__("d_09d10588");
extern const CMostRange function472Byte1Range __asm__("d_09d10578");
extern const CMostRange routeListCriteriaRange __asm__("d_09d10478");
extern const CMostRange routeListDirectionRange __asm__("d_09d10468");
extern const CMostRange routeListModeRange __asm__("d_09d10458");

CNavRouteSectionsFunction::CNavRouteSectionsFunction()
    : m_routeHandle(0, tagRange), m_sections(64), m_data(4022)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x470;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_routeHandle);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_routeHandle);
    m_get.append(&m_sections);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunction471::CNavFunction471()
    : m_tag(0, tagRange), m_data(64)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x471;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_tag);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunction472::CNavFunction472()
    : m_byte0(0, function472Byte0Range), m_byte1(0, function472Byte1Range), m_text(CHBString(), 255, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x472;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(3);
    m_status.append(&m_byte0);
    m_status.append(&m_byte1);
    m_status.append(&m_text);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_byte0);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CNavRouteListFunction::CNavRouteListFunction()
    : m_position(0, tagRange), m_size(0x80000000, longRange), m_criteria(0, routeListCriteriaRange),
      m_direction(0, routeListDirectionRange), m_mode(0, routeListModeRange), m_filter(0, byteRange),
      m_count(0, ulongRange), m_routes(512)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd65;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_count);
    m_status.append(&m_routes);
    m_set.setCount(0);
    m_get.setCount(7);
    m_get.append(&m_position);
    m_get.append(&m_size);
    m_get.append(&m_criteria);
    m_get.append(&m_direction);
    m_get.append(&m_mode);
    m_get.append(&m_filter);
    m_get.append(&m_count);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavRouteSegmentsFunction::CNavRouteSegmentsFunction()
    : m_short(-32768, shortRange), m_tag0(0, tagRange), m_tag1(0, tagRange), m_byte0(0, byteRange), m_data0(128),
      m_byte1(0, byteRange), m_data1(4019)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf70;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xb704;
    m_status.setCount(3);
    m_status.append(&m_tag0);
    m_status.append(&m_byte1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_byte0);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CNavSegmentsCancelFunction::CNavSegmentsCancelFunction()
    : m_state(0, tagRange), m_length(0x80000000, longRange), m_time(0x80000000, longRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf71;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_state);
    m_status.append(&m_length);
    m_status.append(&m_time);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_state);
    m_error.set(3, 0);
}

CNavDeviationInfoFunction::CNavDeviationInfoFunction()
    : m_tag(0, tagRange), m_data(16), m_byte(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf72;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_tag);
    m_status.append(&m_data);
    m_status.append(&m_byte);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag);
    m_error.set(3, 0);
}

CNavFunctionf7a::CNavFunctionf7a()
    : m_short(-32768, shortRange), m_data0(16), m_long0(0x80000000, longRange), m_long1(0x80000000, longRange),
      m_byte0(0, byteRange), m_data1(128), m_byte1(0, byteRange), m_data2(4021)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf7a;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xb704;
    m_status.setCount(2);
    m_status.append(&m_byte1);
    m_status.append(&m_data2);
    m_set.setCount(0);
    m_get.setCount(5);
    m_get.append(&m_data0);
    m_get.append(&m_long0);
    m_get.append(&m_long1);
    m_get.append(&m_byte0);
    m_get.append(&m_data1);
    m_result.setCount(0);
    m_error.set(2, 0);
}
