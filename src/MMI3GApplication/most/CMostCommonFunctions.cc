/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZN15CMostStringItemC1Ev=0x0809b87c _ZTV22CMostCommonFunction100=0x0986af60 _ZN22CMostCommonFunction100C1Ev=0x08e3f8c0 _ZTV22CMostCommonFunction101=0x0986afd8 _ZN22CMostCommonFunction101C1Ev=0x08e3fbf0 _ZTV22CMostCommonFunction102=0x0986b070 _ZN22CMostCommonFunction102C1Ev=0x08e3ffc8 _ZTV22CMostCommonFunction105=0x0986b180 _ZN22CMostCommonFunction105C1Ev=0x08e40514 _ZTV22CMostCommonFunction106=0x0986b218 _ZN22CMostCommonFunction106C1Ev=0x08e408b0 _ZTV22CMostCommonFunctionFE1=0x0986b2b0 _ZN22CMostCommonFunctionFE1C1Ev=0x08e40b44 _ZTV22CMostCommonFunctionFE2=0x0986b348 _ZN22CMostCommonFunctionFE2C1Ev=0x08e41080 _ZTV22CMostCommonFunctionFE3=0x0986b3e0 _ZN22CMostCommonFunctionFE3C1Ev=0x08e41490 _ZTV22CMostCommonFunctionFE4=0x0986b478 _ZN22CMostCommonFunctionFE4C1Ev=0x08e41990 _ZTV22CMostCommonFunctionFE5=0x0986b510 _ZN22CMostCommonFunctionFE5C1Ev=0x08e41da0 _ZTV17CMostCommonFblock=0x0986b588 _ZN17CMostCommonFblockC2Eiiiii=0x08e42018 _ZN15CMostFblockBaseC2Eiiiii=0x0808fc4c _ZN22CMostCommonFunction104C1Ev=0x08e4025c */
#include "CMostCommonFunctions.h"

CMostCommonFunction100::CMostCommonFunction100()
    : m_item1(0, byteRange), m_item2(0, commonFunction100Item2Range)
{
    m_valid = 1;
    m_c0 = 0;
    m_instance = 0;
    m_c8 = 0;
    m_enabled = 1;
    m_functionId = 0x100;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_error.set(3, 0);
}

CMostCommonFunction101::CMostCommonFunction101()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item3(60)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x101;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(3);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CMostCommonFunction102::CMostCommonFunction102()
    : m_item1(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x102;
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

CMostCommonFunction105::CMostCommonFunction105()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item3(60)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x105;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_item1);
    m_get.append(&m_item3);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CMostCommonFunction106::CMostCommonFunction106()
    : m_item1(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x106;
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

CMostCommonFunctionFE1::CMostCommonFunctionFE1()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item3(0, commonFunctionFE1Item3Range), m_item4(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfe1;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(5);
    m_status.append(&m_item1);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item2);
    m_status.append(&m_item5);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_item1);
    m_get.append(&m_item3);
    m_get.append(&m_item4);
    m_result.setCount(0);
    m_error.set(5, 0);
}

CMostCommonFunctionFE2::CMostCommonFunctionFE2()
    : m_item1(0, byteRange), m_item2(0, commonFunctionFE2Item2Range), m_item3(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfe2;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(3);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_get.append(&m_item3);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CMostCommonFunctionFE3::CMostCommonFunctionFE3()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item3(60), m_item4(0, byteRange), m_item5(0, commonFunctionFE3Item5Range)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfe3;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(4);
    m_status.append(&m_item1);
    m_status.append(&m_item5);
    m_status.append(&m_item4);
    m_status.append(&m_item2);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_item1);
    m_get.append(&m_item5);
    m_get.append(&m_item4);
    m_get.append(&m_item3);
    m_result.setCount(0);
    m_error.set(4, 0);
}

CMostCommonFunctionFE4::CMostCommonFunctionFE4()
    : m_item1(0, byteRange), m_item2(0, commonFunctionFE4Item2Range), m_item3(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfe4;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(3);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_get.append(&m_item3);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CMostCommonFunctionFE5::CMostCommonFunctionFE5()
    : m_item2(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xfe5;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item2);
    m_status.append(&m_item1);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item2);
    m_error.set(2, 0);
}

CMostCommonFblock::CMostCommonFblock(int device, int fblock, int instance, int connection, int isRegistered)
    : CMostFblockBase(device, fblock, instance, connection, isRegistered)
{
    registerFunctions(device, isRegistered);
}
