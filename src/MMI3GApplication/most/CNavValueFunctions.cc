/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV15CNavFunctiondf2=0x0985ef34 _ZN15CNavFunctiondf2C1Ev=0x08e07f30 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZTV15CNavFunctiondf3=0x0985efcc _ZN15CNavFunctiondf3C1Ev=0x08e08608 */
#include "CNavValueFunctions.h"

extern const CMostRange functiondf2Byte1Range __asm__("d_09d10548");
extern const CMostRange functiondf3Byte1Range __asm__("d_09d10538");

CNavFunctiondf2::CNavFunctiondf2()
    : m_short(-32768, shortRange), m_byte0(0, byteRange), m_data0(1024), m_data1(1024),
      m_byte1(0, functiondf2Byte1Range)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xdf2;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xbf04;
    m_status.setCount(2);
    m_status.append(&m_byte0);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_byte0);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CNavFunctiondf3::CNavFunctiondf3()
    : m_tag(0, tagRange), m_ulong0(0, ulongRange), m_ulong1(0, ulongRange), m_ulong2(0, ulongRange),
      m_byte0(0, byteRange), m_byte1(0, functiondf3Byte1Range), m_ulong3(0, ulongRange), m_data0(4005),
      m_ulong4(0, ulongRange), m_ulong5(0, ulongRange), m_byte2(0, byteRange), m_data1(4005)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xdf3;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xbf04;
    m_status.setCount(6);
    m_status.append(&m_ulong0);
    m_status.append(&m_ulong1);
    m_status.append(&m_ulong4);
    m_status.append(&m_ulong5);
    m_status.append(&m_byte2);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(7);
    m_get.append(&m_ulong0);
    m_get.append(&m_ulong1);
    m_get.append(&m_ulong2);
    m_get.append(&m_byte0);
    m_get.append(&m_byte1);
    m_get.append(&m_ulong3);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(6, 0);
}
