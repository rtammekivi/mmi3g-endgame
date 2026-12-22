/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 _ZTV21CNavZoomStartFunction=0x0985f064 _ZN21CNavZoomStartFunctionC1Ev=0x08e095a4 _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV15CNavFunctione21=0x0985f174 _ZN15CNavFunctione21C1Ev=0x08e09bd0 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV20CNavZoomStopFunction=0x0985f1ec _ZN20CNavZoomStopFunctionC1Ev=0x08e0a084 _ZTV21CNavZoomImageFunction=0x0985f284 _ZN21CNavZoomImageFunctionC1Ev=0x08e0a768 */
#include "CNavZoomFunctions.h"

CNavZoomStartFunction::CNavZoomStartFunction()
    : m_tag(0, tagRange), m_ulong(0, ulongRange), m_long0(0x80000000, longRange), m_long1(0x80000000, longRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xe13;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(4);
    m_status.append(&m_tag);
    m_status.append(&m_ulong);
    m_status.append(&m_long0);
    m_status.append(&m_long1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(4, 0);
}

CNavFunctione21::CNavFunctione21()
    : m_tag0(0, tagRange), m_ulong0(0, ulongRange), m_tag1(0, tagRange), m_ulong1(0, ulongRange),
      m_byte0(0, byteRange), m_byte1(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xe21;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(6);
    m_status.append(&m_tag0);
    m_status.append(&m_ulong0);
    m_status.append(&m_tag1);
    m_status.append(&m_ulong1);
    m_status.append(&m_byte0);
    m_status.append(&m_byte1);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(6, 0);
}

CNavZoomStopFunction::CNavZoomStopFunction()
    : m_tag(0, tagRange), m_byte0(0, byteRange), m_byte1(0, byteRange), m_ulong(0, ulongRange),
      m_long0(0x80000000, longRange), m_long1(0x80000000, longRange), m_long2(0x80000000, longRange),
      m_long3(0x80000000, longRange), m_long4(0x80000000, longRange), m_long5(0x80000000, longRange),
      m_long6(0x80000000, longRange), m_long7(0x80000000, longRange), m_data(32767)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xe24;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_tag);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(12);
    m_get.append(&m_tag);
    m_get.append(&m_byte0);
    m_get.append(&m_byte1);
    m_get.append(&m_ulong);
    m_get.append(&m_long0);
    m_get.append(&m_long1);
    m_get.append(&m_long2);
    m_get.append(&m_long3);
    m_get.append(&m_long4);
    m_get.append(&m_long5);
    m_get.append(&m_long6);
    m_get.append(&m_long7);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavZoomImageFunction::CNavZoomImageFunction()
    : m_session(0, tagRange), m_byte0(0, byteRange), m_byte1(0, byteRange), m_ulong(0, ulongRange),
      m_long0(0x80000000, longRange), m_long1(0x80000000, longRange), m_long2(0x80000000, longRange),
      m_long3(0x80000000, longRange), m_long4(0x80000000, longRange), m_long5(0x80000000, longRange),
      m_long6(0x80000000, longRange), m_long7(0x80000000, longRange), m_image(32767)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xe25;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_session);
    m_status.append(&m_image);
    m_set.setCount(0);
    m_get.setCount(12);
    m_get.append(&m_session);
    m_get.append(&m_byte0);
    m_get.append(&m_byte1);
    m_get.append(&m_ulong);
    m_get.append(&m_long0);
    m_get.append(&m_long1);
    m_get.append(&m_long2);
    m_get.append(&m_long3);
    m_get.append(&m_long4);
    m_get.append(&m_long5);
    m_get.append(&m_long6);
    m_get.append(&m_long7);
    m_result.setCount(0);
    m_error.set(2, 0);
}
