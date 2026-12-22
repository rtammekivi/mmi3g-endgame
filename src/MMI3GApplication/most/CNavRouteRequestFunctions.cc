/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV23CNavRouteSwitchFunction=0x0985d550 _ZN23CNavRouteSwitchFunctionC1Ev=0x08e00384 _ZTV15CNavFunction462=0x0985d5e8 _ZN15CNavFunction462C1Ev=0x08e00668 _ZTV23CNavRouteDeleteFunction=0x0985d680 _ZN23CNavRouteDeleteFunctionC1Ev=0x08e008e0 _ZTV27CNavRouteActivationFunction=0x0985d798 _ZN27CNavRouteActivationFunctionC1Ev=0x08e00b74 _ZTV21CNavTripStoreFunction=0x0985d830 _ZN21CNavTripStoreFunctionC1Ev=0x08e00e08 _ZTV30CNavDeviationCalculateFunction=0x0985d8c8 _ZN30CNavDeviationCalculateFunctionC1Ev=0x08e01104 _ZTV15CNavFunctiond66=0x0985d960 _ZN15CNavFunctiond66C1Ev=0x08e0140c _ZTV15CNavFunction46a=0x0985dc50 _ZN15CNavFunction46aC1Ev=0x08e02be8 _ZTV15CNavFunction46b=0x0985dce8 _ZN15CNavFunction46bC1Ev=0x08e02dfc _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CNavFunction46c=0x0985dd80 _ZN15CNavFunction46cC1Ev=0x08e0305c _ZTV15CNavFunction46d=0x0985de18 _ZN15CNavFunction46dC1Ev=0x08e03330 _ZTV15CNavFunction46e=0x0985deb0 _ZN15CNavFunction46eC1Ev=0x08e03590 _ZTV21CNavRouteStopFunction=0x0985e20c _ZN21CNavRouteStopFunctionC1Ev=0x08e04484 _ZN18CMostTriggerMethodC2Ev=0x0923fc00 _ZTV23CNavRouteCancelFunction=0x0985e2a4 _ZN23CNavRouteCancelFunctionC1Ev=0x08e04878 _ZTV15CNavFunction475=0x0985e33c _ZN15CNavFunction475C1Ev=0x08e04988 */
#include "CNavRouteRequestFunctions.h"

extern const CMostRange function46cByte0Range __asm__("d_09d105b8");
extern const CMostRange function46cByte1Range __asm__("d_09d105a8");
extern const CMostRange function46eByteRange __asm__("d_09d10598");

CNavRouteSwitchFunction::CNavRouteSwitchFunction()
    : m_tag(0, tagRange), m_data(1024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x461;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction462::CNavFunction462()
    : m_tag(0, tagRange), m_data(1024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x462;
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

CNavRouteDeleteFunction::CNavRouteDeleteFunction()
    : m_routeHandle(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x263;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_routeHandle);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_routeHandle);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavRouteActivationFunction::CNavRouteActivationFunction()
    : m_routeHandle(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x465;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_routeHandle);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_routeHandle);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavTripStoreFunction::CNavTripStoreFunction()
    : m_routeHandle(0, tagRange), m_tag(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf65;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_routeHandle);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_routeHandle);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavDeviationCalculateFunction::CNavDeviationCalculateFunction()
    : m_routeHandle(0, tagRange), m_data(1024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x466;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_routeHandle);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_routeHandle);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunctiond66::CNavFunctiond66()
    : m_tag(0, tagRange), m_data(1024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd66;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_tag);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_tag);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunction46a::CNavFunction46a()
    : m_data(132)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x46a;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction46b::CNavFunction46b()
    : m_data0(1024), m_data1(1023)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x46b;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction46c::CNavFunction46c()
    : m_byte0(0, function46cByte0Range), m_byte1(0, function46cByte1Range), m_text(CHBString(), 255, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x46c;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_byte1);
    m_status.append(&m_text);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_byte0);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunction46d::CNavFunction46d()
    : m_data0(1023), m_data1(1023)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x46d;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction46e::CNavFunction46e()
    : m_byte(0, function46eByteRange), m_data(1024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x46e;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_byte);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavRouteStopFunction::CNavRouteStopFunction()
    : m_tag(0, tagRange), m_routeHandle(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x274;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xbd04;
    m_status.setCount(1);
    m_status.append(&m_routeHandle);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_routeHandle);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavRouteCancelFunction::CNavRouteCancelFunction()
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x275;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
}

CNavFunction475::CNavFunction475()
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x475;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_result.setCount(0);
    m_error.set(1, 0);
}
