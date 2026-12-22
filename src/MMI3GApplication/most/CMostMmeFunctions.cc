/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV19CMostMmeFunction116=0x09976c94 _ZN19CMostMmeFunction116C1Ev=0x0900490c _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN9CHBStringD1Ev=0x08077774 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV19CMostMmeFunction120=0x09976d0c _ZN19CMostMmeFunction120C1Ev=0x09004b74 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZTV19CMostMmeFunction122=0x09976e3c _ZN19CMostMmeFunction122C1Ev=0x0900535c _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZN15CMostStringItemC1Ev=0x0809b87c _ZTV19CMostMmeFunction123=0x09976ed4 _ZN19CMostMmeFunction123C1Ev=0x090057d4 _ZTV19CMostMmeFunction124=0x09976f4c _ZN19CMostMmeFunction124C1Ev=0x09005b88 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZTV19CMostMmeFunction125=0x09976fc4 _ZN19CMostMmeFunction125C1Ev=0x09005fcc */
#include "CMostMmeFunctions.h"

CMostMmeFunction116::CMostMmeFunction116()
    : m_item1(0, byteRange), m_item2(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x116;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_error.set(2, 0);
}

CMostMmeFunction120::CMostMmeFunction120()
    : m_item1(0, byteRange), m_item2(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x120;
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
    m_get.append(&m_item2);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CMostMmeFunction122::CMostMmeFunction122()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item4(0, byteRange), m_item5(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x122;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item3);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_get.append(&m_item3);
    m_result.setCount(0);
    m_error.set(3, 0);
}

CMostMmeFunction123::CMostMmeFunction123()
    : m_item1(0, byteRange), m_item2(0, mmeFunction123Item1Range), m_item3(0, byteRange), m_item4(0, mmeFunction123Item2Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x123;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_error.set(4, 0);
}

CMostMmeFunction124::CMostMmeFunction124()
    : m_item1(0, byteRange), m_item2(0, mmeFunction124Item1Range), m_item3(0, byteRange), m_item4(0, tagRange), m_item5(0, tagRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0x124;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9002;
    m_status.setCount(5);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item1);
    m_error.set(5, 0);
}

CMostMmeFunction125::CMostMmeFunction125()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item3(0, byteRange), m_item4(0, byteRange), m_item5(0, mmeFunction125Item1Range), m_item6(0, byteRange), m_item7(0, tagRange), m_item8(0, tagRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x125;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_set.setCount(0);
    m_get.setCount(8);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_get.append(&m_item3);
    m_get.append(&m_item4);
    m_get.append(&m_item5);
    m_get.append(&m_item6);
    m_get.append(&m_item7);
    m_get.append(&m_item8);
    m_result.setCount(0);
    m_error.set(2, 0);
}
