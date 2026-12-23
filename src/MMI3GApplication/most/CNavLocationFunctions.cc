/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZTV15CNavFunction722=0x09861284 _ZN15CNavFunction722C1Ev=0x08e17784 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV15CNavFunction723=0x0986131c _ZN15CNavFunction723C1Ev=0x08e17b3c _ZTV15CNavFunction741=0x098613b4 _ZN15CNavFunction741C1Ev=0x08e17db4 _ZN18CMostTriggerMethodC2Ev=0x0923fc00 _ZTV15CNavFunction742=0x0986144c _ZN15CNavFunction742C1Ev=0x08e17fd0 */
#include "CNavLocationFunctions.h"

extern const CMostRange function722Byte1Range __asm__("d_09d103e8");
extern const CMostRange function722Byte2Range __asm__("d_09d103d8");
extern const CMostRange function723ByteRange __asm__("d_09d103c8");

CNavFunction722::CNavFunction722()
    : m_ulong(0, ulongRange), m_long(0x80000000, longRange), m_byte0(0, byteRange), m_tag0(0, tagRange),
      m_tag1(0, tagRange), m_byte1(0, function722Byte1Range), m_byte2(0, function722Byte2Range)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x722;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9005;
    m_status.setCount(1);
    m_status.append(&m_byte2);
    m_set.setCount(6);
    m_set.append(&m_ulong);
    m_set.append(&m_long);
    m_set.append(&m_byte0);
    m_set.append(&m_tag0);
    m_set.append(&m_tag1);
    m_set.append(&m_byte1);
    m_get.setCount(6);
    m_get.append(&m_ulong);
    m_get.append(&m_long);
    m_get.append(&m_byte0);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_byte1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction723::CNavFunction723()
    : m_data(4096), m_byte(0, function723ByteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x723;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9005;
    m_status.setCount(1);
    m_status.append(&m_byte);
    m_set.setCount(1);
    m_set.append(&m_data);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction741::CNavFunction741()
    : m_data(4096)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x741;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9005;
    m_status.setCount(1);
    m_set.setCount(1);
    m_set.append(&m_data);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunction742::CNavFunction742()
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x742;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9005;
}
