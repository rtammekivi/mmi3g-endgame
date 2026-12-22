/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV26CMostObjectPushFunctionC12=0x099771b8 _ZN26CMostObjectPushFunctionC12C1Ev=0x09006ce8 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN9CHBStringD1Ev=0x08077774 _ZN11CHBParaBoolC1Ei=0x0809e614 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZN15CMostStringItemC1Ev=0x0809b87c _ZTV26CMostObjectPushFunctionC11=0x09977250 _ZN26CMostObjectPushFunctionC11C1Ev=0x09006ff8 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV26CMostObjectPushFunctionC02=0x09977380 _ZN26CMostObjectPushFunctionC02C1Ev=0x09007424 _ZTV26CMostObjectPushFunctionC01=0x09977418 _ZN26CMostObjectPushFunctionC01C1Ev=0x090077a8 */
#include "CMostObjectPushFunctions.h"

CMostObjectPushFunctionC12::CMostObjectPushFunctionC12()
    : m_item2(0), m_item3(0, ulongRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc12;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_item3);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_item2);
    m_get.append(&m_item1);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostObjectPushFunctionC11::CMostObjectPushFunctionC11()
    : m_item1(0, objectPushFunctionC11Item1Range), m_item2(CHBString(), 50, 0, 0, 0, '?'), m_item3(0, ulongRange), m_item4(6)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc11;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_item4);
    m_get.append(&m_item1);
    m_get.append(&m_item3);
    m_get.append(&m_item2);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostObjectPushFunctionC02::CMostObjectPushFunctionC02()
    : m_item2(0, ulongRange), m_item3(0)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc02;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(2);
    m_status.append(&m_item3);
    m_status.append(&m_item1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item2);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CMostObjectPushFunctionC01::CMostObjectPushFunctionC01()
    : m_item1(0)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xc01;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_result.setCount(0);
    m_error.set(1, 0);
}
