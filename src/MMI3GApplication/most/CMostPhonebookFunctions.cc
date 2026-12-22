/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV24CMostPhonebookFunction93=0x09977574 _ZN24CMostPhonebookFunction93C1Ev=0x09008170 _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV25CMostPhonebookFunctionD00=0x099780e4 _ZN25CMostPhonebookFunctionD00C1Ev=0x090089b8 _ZN18CMostValuePropertyC2Ev=0x08098884 */
#include "CMostPhonebookFunctions.h"

CMostPhonebookFunction93::CMostPhonebookFunction93()
    : m_item1(0, byteRange), m_item2(0, tagRange), m_item3(0, tagRange), m_item4(CHBString(), 100, 0, 0, 0, '?')
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x93;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x26c0;
    m_status.setCount(0);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(0);
    m_error.set(0, 0);
}

CMostPhonebookFunctionD00::CMostPhonebookFunctionD00()
    : m_item1(0, tagRange), m_item2(0, tagRange), m_item3(1, phonebookFunctionD00Item1Range), m_item4(0, phonebookFunctionD00Item2Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd00;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9000;
    m_status.setCount(4);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(0);
    m_error.set(4, 0);
}
