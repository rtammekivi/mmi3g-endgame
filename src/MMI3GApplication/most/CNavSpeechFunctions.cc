/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZTV26CNavSpeechLanguageFunction=0x0985eb54 _ZN26CNavSpeechLanguageFunctionC1Ev=0x08e06cac _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV15CNavFunction44a=0x0985ebcc _ZN15CNavFunction44aC1Ev=0x08e070a0 _ZTV24CNavSpeechStatusFunction=0x0985ec44 _ZN24CNavSpeechStatusFunctionC1Ev=0x08e074a0 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZTV24CNavSpeechVolumeFunction=0x0985ecbc _ZN24CNavSpeechVolumeFunctionC1Ev=0x08e07728 _ZTV15CNavFunctiond11=0x0985edcc _ZN15CNavFunctiond11C1Ev=0x08e07aec _ZTV15CNavFunctiond12=0x0985ee44 _ZN15CNavFunctiond12C1Ev=0x08e07c60 _ZTV15CNavFunctiond13=0x0985eebc _ZN15CNavFunctiond13C1Ev=0x08e07dc8 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZTV22CNavSpeechListFunction=0x09860b6c _ZN22CNavSpeechListFunctionC1Ev=0x08e145b4 _ZTV15CNavFunctionf21=0x09860c04 _ZN15CNavFunctionf21C1Ev=0x08e148bc _ZTV15CNavFunctionf22=0x09860c9c _ZN15CNavFunctionf22C1Ev=0x08e14b10 _ZTV15CNavFunctionf23=0x09860d34 _ZN15CNavFunctionf23C1Ev=0x08e14de4 _ZTV22CNavSpeechTestFunction=0x0986177c _ZN22CNavSpeechTestFunctionC1Ev=0x08e18ed4 */
#include "CNavSpeechFunctions.h"

extern const CMostRange speechVolumeByteRange __asm__("d_09d10568");

CNavSpeechLanguageFunction::CNavSpeechLanguageFunction()
    : m_byte0(0, byteRange), m_byte1(0, byteRange), m_tag(0, tagRange), m_byte2(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x449;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(4);
    m_status.append(&m_byte0);
    m_status.append(&m_byte1);
    m_status.append(&m_tag);
    m_status.append(&m_byte2);
    m_set.setCount(3);
    m_set.append(&m_byte0);
    m_set.append(&m_byte1);
    m_set.append(&m_tag);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(4, 0);
}

CNavFunction44a::CNavFunction44a()
    : m_byte0(0, byteRange), m_byte1(0, byteRange), m_tag(0, tagRange), m_data(1023)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0x44a;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_byte0);
    m_status.append(&m_byte1);
    m_status.append(&m_tag);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_byte0);
    m_get.append(&m_byte1);
    m_get.append(&m_tag);
    m_error.set(4, 0);
}

CNavSpeechStatusFunction::CNavSpeechStatusFunction()
    : m_state(0, byteRange), m_active(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x44b;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9003;
    m_status.setCount(2);
    m_status.append(&m_state);
    m_status.append(&m_active);
    m_set.setCount(1);
    m_set.append(&m_state);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CNavSpeechVolumeFunction::CNavSpeechVolumeFunction()
    : m_byte(0, speechVolumeByteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x44c;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9806;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_byte);
    m_result.setCount(1);
    m_error.set(1, 0);
}

CNavFunctiond11::CNavFunctiond11()
    : m_data(4024)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd11;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_error.set(1, 0);
}

CNavFunctiond12::CNavFunctiond12()
    : m_data(64)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd12;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x8001;
    m_status.setCount(0);
    m_set.setCount(1);
    m_set.append(&m_data);
    m_setGet.setCount(0);
    m_get.setCount(0);
    m_error.set(0, 0);
}

CNavFunctiond13::CNavFunctiond13()
    : m_data(1024)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd13;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x8001;
    m_status.setCount(0);
    m_set.setCount(1);
    m_set.append(&m_data);
    m_setGet.setCount(0);
    m_get.setCount(0);
    m_error.set(0, 0);
}

CNavSpeechListFunction::CNavSpeechListFunction()
    : m_data(32767), m_list(CHBString(), 255, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf20;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_list);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunctionf21::CNavFunctionf21()
    : m_text(CHBString(), 255, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf21;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_text);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavFunctionf22::CNavFunctionf22()
    : m_data0(4024), m_data1(4024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf22;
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

CNavFunctionf23::CNavFunctionf23()
    : m_data0(4024), m_data1(4024)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf23;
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

CNavSpeechTestFunction::CNavSpeechTestFunction()
    : m_tag0(0, tagRange), m_tag1(0, tagRange), m_text(CHBString(), 255, 0, 0, 0, '?'), m_resultValue(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf4c;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_resultValue);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_tag0);
    m_get.append(&m_tag1);
    m_get.append(&m_text);
    m_result.setCount(0);
    m_error.set(1, 0);
}
