/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV22CNavActiveTripFunction=0x0986166c _ZN22CNavActiveTripFunctionC1Ev=0x08e18864 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV22CNavTripImportFunction=0x0986188c _ZN22CNavTripImportFunctionC1Ev=0x08e1963c _ZN15CMostStringItemC1Ev=0x0809b87c _ZTV22CNavTripExportFunction=0x09861924 _ZN22CNavTripExportFunctionC1Ev=0x08e19984 _ZTV20CNavTripListFunction=0x098619bc _ZN20CNavTripListFunctionC1Ev=0x08e19c50 _ZTV15CNavFunctionfb1=0x09861a54 _ZN15CNavFunctionfb1C1Ev=0x08e19f54 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZTV15CNavFunctionfb0=0x09861acc _ZN15CNavFunctionfb0C1Ev=0x08e1a0b8 _ZTV15CNavFunctionfb2=0x098610dc _ZN15CNavFunctionfb2C1Ev=0x08e16ee4 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZTV15CNavFunctionfb3=0x09861b64 _ZN15CNavFunctionfb3C1Ev=0x08e1a39c _ZTV15CNavFunctionfb4=0x09861bdc _ZN15CNavFunctionfb4C1Ev=0x08e1a5a4 _ZTV15CNavFunctionfb5=0x09861c74 _ZN15CNavFunctionfb5C1Ev=0x08e1a888 _ZTV15CNavFunctionfb6=0x09861cec _ZN15CNavFunctionfb6C1Ev=0x08e1a9ec _ZTV15CNavFunctionfb7=0x09861d84 _ZN15CNavFunctionfb7C1Ev=0x08e1ad10 _ZTV15CNavFunctionf7e=0x09861e1c _ZN15CNavFunctionf7eC1Ev=0x08e1af68 */
#include "CNavTripFunctions.h"

extern const CMostRange activeTripTripIdRange __asm__("d_09d103a8");
extern const CMostRange tripListByteRange __asm__("d_09d10398");

CNavActiveTripFunction::CNavActiveTripFunction()
    : m_tripId(0, activeTripTripIdRange), m_trip(4024)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfca;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(2);
    m_status.append(&m_tripId);
    m_status.append(&m_trip);
    m_set.setCount(2);
    m_set.append(&m_tripId);
    m_set.append(&m_trip);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavTripImportFunction::CNavTripImportFunction()
    : m_tripId(0, ulongRange), m_trip(CHBString(), 255, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfb8;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_tripId);
    m_status.append(&m_trip);
    m_set.setCount(0);
    m_get.setCount(1);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavTripExportFunction::CNavTripExportFunction()
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfb9;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_trips);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavTripListFunction::CNavTripListFunction()
    : m_data(16), m_byte(0, tripListByteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfba;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_data);
    m_get.append(&m_byte);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunctionfb1::CNavFunctionfb1()
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfb1;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CNavFunctionfb0::CNavFunctionfb0()
    : m_tag0(0, tagRange), m_tag1(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfb0;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(3);
    m_status.append(&m_tag0);
    m_status.append(&m_tag1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CNavFunctionfb2::CNavFunctionfb2()
    : m_byte0(0, byteRange), m_byte1(0, byteRange), m_data(2048)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfb2;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_byte0);
    m_status.append(&m_byte1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CNavFunctionfb3::CNavFunctionfb3()
    : m_tag(0, tagRange), m_flag(0)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfb3;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(2);
    m_set.append(&m_tag);
    m_set.append(&m_flag);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CNavFunctionfb4::CNavFunctionfb4()
    : m_tag0(0, tagRange), m_tag1(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfb4;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(3);
    m_status.append(&m_tag0);
    m_status.append(&m_tag1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CNavFunctionfb5::CNavFunctionfb5()
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfb5;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}

CNavFunctionfb6::CNavFunctionfb6()
    : m_tag0(0, tagRange), m_tag1(0, tagRange), m_tag2(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfb6;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(4);
    m_status.append(&m_tag0);
    m_status.append(&m_tag1);
    m_status.append(&m_tag2);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_tag2);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(4, 0);
}

CNavFunctionfb7::CNavFunctionfb7()
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfb7;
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

CNavFunctionf7e::CNavFunctionf7e()
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf7e;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(1, 0);
}
