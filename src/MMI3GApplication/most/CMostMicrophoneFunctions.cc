/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV26CMostMicrophoneFunction113=0x0997690c _ZN26CMostMicrophoneFunction113C1Ev=0x09003240 _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN9CHBStringD1Ev=0x08077774 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV26CMostMicrophoneFunctionC00=0x09976984 _ZN26CMostMicrophoneFunctionC00C1Ev=0x090034fc _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZTV26CMostMicrophoneFunctionC21=0x09976a1c _ZN26CMostMicrophoneFunctionC21C1Ev=0x09003794 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN13CMostLongItemC1EiRK10CMostRange=0x0809cdf4 */
#include "CMostMicrophoneFunctions.h"

CMostMicrophoneFunction113::CMostMicrophoneFunction113()
    : m_item1(0, byteRange), m_item2(0)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x113;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9006;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_set.setCount(0);
    m_setGet.setCount(2);
    m_setGet.append(&m_item1);
    m_setGet.append(&m_item2);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_error.set(2, 0);
}

CMostMicrophoneFunctionC00::CMostMicrophoneFunctionC00()
    : m_item1(0, microphoneFunctionC00Item1Range)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc00;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_status.append(&m_item1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostMicrophoneFunctionC21::CMostMicrophoneFunctionC21()
    : m_item1(0, byteRange), m_item2(2147483649, microphoneFunctionC21Item1Range), m_item3(2147483649, microphoneFunctionC21Item1Range), m_item4(0, tagRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xc21;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_item1);
    m_status.append(&m_item3);
    m_status.append(&m_item2);
    m_status.append(&m_item4);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_error.set(4, 0);
}
