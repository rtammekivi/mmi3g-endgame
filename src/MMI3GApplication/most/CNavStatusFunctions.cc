/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV19CNavVersionFunction=0x098605e4 _ZN19CNavVersionFunctionC1Ev=0x08e11fd0 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CNavFunctiond3f=0x098606d4 _ZN15CNavFunctiond3fC1Ev=0x08e1280c _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 _ZTV15CNavFunctionc3c=0x098607e4 _ZN15CNavFunctionc3cC1Ev=0x08e12cf0 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV15CNavFunctionf01=0x0986085c _ZN15CNavFunctionf01C1Ev=0x08e12e6c _ZN14CMostShortItemC1EiRK10CMostRange=0x0809cb14 _ZTV21CNavDiagnosisFunction=0x098608d4 _ZN21CNavDiagnosisFunctionC1Ev=0x08e13040 _ZTV15CNavFunctionfce=0x0986096c _ZN15CNavFunctionfceC1Ev=0x08e1342c _ZN11CHBParaBoolC1Ei=0x0809e614 _ZTV15CNavFunctionf80=0x0986155c _ZN15CNavFunctionf80C1Ev=0x08e1824c _ZTV26CNavDatabaseUpdateFunction=0x098615d4 _ZN26CNavDatabaseUpdateFunctionC1Ev=0x08e1855c _ZTV30CNavDatabaseActivationFunction=0x098616e4 _ZN30CNavDatabaseActivationFunctionC1Ev=0x08e18b20 _ZTV15CNavFunctionc00=0x09861154 _ZN15CNavFunctionc00C1Ev=0x08e171f0 _ZTV15CNavFunctionc01=0x098611ec _ZN15CNavFunctionc01C1Ev=0x08e174b4 */
#include "CNavStatusFunctions.h"

CNavVersionFunction::CNavVersionFunction()
    : m_hardware(256), m_data(1024)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd3e;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x1003;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(1);
    m_set.append(&m_hardware);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_error.set(1, 0);
}

CNavFunctiond3f::CNavFunctiond3f()
    : m_tag0(0, tagRange), m_text0(CHBString(), 128, 0, 0, 0, '?'), m_text1(CHBString(), 128, 0, 0, 0, '?'),
      m_tag1(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd3f;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x8001;
    m_status.setCount(0);
    m_set.setCount(4);
    m_set.append(&m_tag0);
    m_set.append(&m_text0);
    m_set.append(&m_text1);
    m_set.append(&m_tag1);
    m_get.setCount(0);
    m_result.setCount(0);
    m_error.set(0, 0);
}

CNavFunctionc3c::CNavFunctionc3c()
    : m_long(0x80000000, longRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xc3c;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_long);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_long);
    m_error.set(1, 0);
}

CNavFunctionf01::CNavFunctionf01()
    : m_byte(0, byteRange), m_data(512)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf01;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(2);
    m_status.append(&m_byte);
    m_status.append(&m_data);
    m_set.setCount(2);
    m_set.append(&m_byte);
    m_set.append(&m_data);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_byte);
    m_error.set(2, 0);
}

CNavDiagnosisFunction::CNavDiagnosisFunction()
    : m_short(-32768, shortRange), m_text(CHBString(), 255, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfcd;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x2700;
    m_status.setCount(0);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(0);
    m_error.set(0, 0);
}

CNavFunctionfce::CNavFunctionfce()
    : m_short(-32768, shortRange), m_text(CHBString(), 128, 0, 0, 0, '?')
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfce;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(2);
    m_status.append(&m_short);
    m_status.append(&m_text);
    m_set.setCount(2);
    m_set.append(&m_short);
    m_set.append(&m_text);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavFunctionf80::CNavFunctionf80()
    : m_tag(0, tagRange), m_flag(0), m_byte(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xf80;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_tag);
    m_status.append(&m_flag);
    m_status.append(&m_byte);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(3, 0);
}

CNavDatabaseUpdateFunction::CNavDatabaseUpdateFunction()
    : m_text(CHBString(), 256, 0, 0, 0, '?'), m_progress(4024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf81;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_progress);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_text);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavDatabaseActivationFunction::CNavDatabaseActivationFunction()
    : m_tag0(0, tagRange), m_tag1(0, tagRange), m_text(CHBString(), 255, 0, 0, 0, '?'), m_state(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfcc;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_text);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunctionc00::CNavFunctionc00()
    : m_tag0(0, tagRange), m_tag1(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc00;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xb044;
    m_status.setCount(1);
    m_status.append(&m_tag1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunctionc01::CNavFunctionc01()
    : m_tag0(0, tagRange), m_tag1(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc01;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0xb044;
    m_status.setCount(1);
    m_status.append(&m_tag1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_tag1);
    m_result.setCount(0);
    m_error.set(1, 0);
}
