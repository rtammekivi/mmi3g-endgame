/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV24CNavWaypointListFunction=0x0985f594 _ZN24CNavWaypointListFunctionC1Ev=0x08e0b8bc _ZTV25CNavWaypointCountFunction=0x0985f62c _ZN25CNavWaypointCountFunctionC1Ev=0x08e0bd44 _ZTV26CNavWaypointSearchFunction=0x0985f6c4 _ZN26CNavWaypointSearchFunctionC1Ev=0x08e0bfb0 _ZTV32CNavWaypointImportCancelFunction=0x0985f75c _ZN32CNavWaypointImportCancelFunctionC1Ev=0x08e0c39c _ZTV26CNavWaypointExportFunction=0x0985f7f4 _ZN26CNavWaypointExportFunctionC1Ev=0x08e0c72c _ZTV32CNavWaypointExportCancelFunction=0x0985f88c _ZN32CNavWaypointExportCancelFunctionC1Ev=0x08e0ccd8 _ZTV25CNavWaypointStoreFunction=0x0985f924 _ZN25CNavWaypointStoreFunctionC1Ev=0x08e0cfd0 _ZTV15CNavFunctionfa6=0x0985f9bc _ZN15CNavFunctionfa6C1Ev=0x08e0d4b0 _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZTV28CNavWaypointGuidanceFunction=0x0985fff4 _ZN28CNavWaypointGuidanceFunctionC1Ev=0x08e0fd10 _ZTV26CNavWaypointImportFunction=0x0986008c _ZN26CNavWaypointImportFunctionC1Ev=0x08e10300 _ZTV15CNavFunctionfa1=0x09860124 _ZN15CNavFunctionfa1C1Ev=0x08e1078c _ZTV29CNavDestinationExportFunction=0x098601bc _ZN29CNavDestinationExportFunctionC1Ev=0x08e10ac8 _ZTV26CNavWaypointRenameFunction=0x09860254 _ZN26CNavWaypointRenameFunctionC1Ev=0x08e10e08 */
#include "CNavWaypointRequestFunctions.h"

extern const CMostRange waypointListByteRange __asm__("d_09d10528");
extern const CMostRange waypointImportCancelByte0Range __asm__("d_09d10518");
extern const CMostRange waypointImportCancelByte1Range __asm__("d_09d10508");
extern const CMostRange waypointStoreByte0Range __asm__("d_09d104f8");
extern const CMostRange waypointStoreByte1Range __asm__("d_09d104e8");
extern const CMostRange functionfa6ByteRange __asm__("d_09d104d8");

CNavWaypointListFunction::CNavWaypointListFunction()
    : m_position(0, ulongRange), m_count(0, ulongRange), m_fields(0, tagRange), m_filter(134),
      m_byte(0, waypointListByteRange), m_data(2048)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf90;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_byte);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_position);
    m_get.append(&m_count);
    m_get.append(&m_fields);
    m_get.append(&m_filter);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavWaypointCountFunction::CNavWaypointCountFunction()
    : m_data(512)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf91;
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

CNavWaypointSearchFunction::CNavWaypointSearchFunction()
    : m_position(0, ulongRange), m_count(0, ulongRange), m_fields(0, tagRange), m_filter(134),
      m_resultValue(0, ulongRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf92;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_resultValue);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_position);
    m_get.append(&m_count);
    m_get.append(&m_fields);
    m_get.append(&m_filter);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavWaypointImportCancelFunction::CNavWaypointImportCancelFunction()
    : m_byte0(0, waypointImportCancelByte0Range), m_ulong0(0, ulongRange), m_ulong1(0, ulongRange),
      m_byte1(0, waypointImportCancelByte1Range)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa4;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_byte1);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_byte0);
    m_get.append(&m_ulong0);
    m_get.append(&m_ulong1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavWaypointExportFunction::CNavWaypointExportFunction()
    : m_ulong(0, ulongRange), m_index(0, ulongRange), m_id(0, ulongRange), m_type(0, byteRange),
      m_distance(0, tagRange), m_direction(0, tagRange), m_time(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa5;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(6);
    m_status.append(&m_index);
    m_status.append(&m_id);
    m_status.append(&m_type);
    m_status.append(&m_distance);
    m_status.append(&m_direction);
    m_status.append(&m_time);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_ulong);
    m_result.setCount(0);
    m_error.set(6, 0);
}

CNavWaypointExportCancelFunction::CNavWaypointExportCancelFunction()
    : m_ulong0(0, ulongRange), m_ulong1(0, ulongRange), m_tag(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa8;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_ulong0);
    m_get.append(&m_ulong1);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavWaypointStoreFunction::CNavWaypointStoreFunction()
    : m_ulong0(0, ulongRange), m_ulong1(0, ulongRange), m_tag(0, tagRange), m_byte0(0, waypointStoreByte0Range),
      m_data0(134), m_byte1(0, waypointStoreByte1Range), m_data1(2048)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf93;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_byte1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(5);
    m_get.append(&m_ulong0);
    m_get.append(&m_ulong1);
    m_get.append(&m_tag);
    m_get.append(&m_byte0);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunctionfa6::CNavFunctionfa6()
    : m_ulong0(0, ulongRange), m_ulong1(0, ulongRange), m_tag(0, tagRange), m_byte(0, functionfa6ByteRange),
      m_data(2048)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa6;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_byte);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_ulong0);
    m_get.append(&m_ulong1);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavWaypointGuidanceFunction::CNavWaypointGuidanceFunction()
    : m_session(0, tagRange), m_ulong(0, ulongRange), m_imported(-32768, shortRange), m_rejected(-32768, shortRange),
      m_total(-32768, shortRange), m_state(0, byteRange), m_text(512)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf9e;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(6);
    m_status.append(&m_session);
    m_status.append(&m_imported);
    m_status.append(&m_rejected);
    m_status.append(&m_total);
    m_status.append(&m_state);
    m_status.append(&m_text);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_session);
    m_get.append(&m_ulong);
    m_result.setCount(0);
    m_error.set(6, 0);
}

CNavWaypointImportFunction::CNavWaypointImportFunction()
    : m_tag(0, tagRange), m_short0(-32768, shortRange), m_short1(-32768, shortRange), m_short2(-32768, shortRange),
      m_short3(-32768, shortRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa0;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(4);
    m_status.append(&m_short0);
    m_status.append(&m_short1);
    m_status.append(&m_short2);
    m_status.append(&m_short3);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag);
    m_result.setCount(0);
    m_error.set(4, 0);
}

CNavFunctionfa1::CNavFunctionfa1()
    : m_tag0(0, tagRange), m_tag1(0, tagRange), m_data(2048), m_tag2(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa1;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_tag2);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavDestinationExportFunction::CNavDestinationExportFunction()
    : m_tag(0, tagRange), m_data(512), m_session(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa2;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_session);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_tag);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavWaypointRenameFunction::CNavWaypointRenameFunction()
    : m_tag0(0, tagRange), m_tag1(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfa3;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_result.setCount(0);
    m_error.set(1, 0);
}
