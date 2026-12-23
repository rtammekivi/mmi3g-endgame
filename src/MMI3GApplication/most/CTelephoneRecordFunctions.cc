/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN19CMostRecordFunctionC2Ev=0x08758df0 _ZTV19CTelephoneRecord424=0x09979418 _ZN19CTelephoneRecord424C1Ev=0x09010ac0 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZTV19CTelephoneRecord466=0x09979938 _ZN19CTelephoneRecord466C1Ev=0x09011b2c _ZTV19CTelephoneRecord490=0x099799b4 _ZN19CTelephoneRecord490C1Ev=0x09011d9c _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZTV19CTelephoneRecord510=0x09979f3c _ZN19CTelephoneRecord510C1Ev=0x09013a94 _ZTV19CTelephoneRecord511=0x09979fb8 _ZN19CTelephoneRecord511C1Ev=0x09013cac _ZTV19CTelephoneRecord514=0x0997a134 _ZN19CTelephoneRecord514C1Ev=0x09013f48 _ZTV19CTelephoneRecordc4f=0x0997b090 _ZN19CTelephoneRecordc4fC1Ev=0x09016f3c _ZN11CHBParaBoolC1Ei=0x0809e614 _ZTV19CTelephoneRecordc50=0x0997b10c _ZN19CTelephoneRecordc50C1Ev=0x09017220 _ZTV19CTelephoneRecordc52=0x0997b220 _ZN19CTelephoneRecordc52C1Ev=0x090177cc _ZTV19CTelephoneRecordc54=0x0997b29c _ZN19CTelephoneRecordc54C1Ev=0x09017a0c */
#include "CTelephoneRecordFunctions.h"

CTelephoneRecord424::CTelephoneRecord424()
    : m_item1(CHBString(), 40, 0, 0, 0, '?'),
      m_item2(0, telephoneRecord424Item2Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x424;
    m_fieldCount = 2;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecord466::CTelephoneRecord466()
    : m_item1(0, byteRange),
      m_item2(0, byteRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x466;
    m_fieldCount = 2;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecord490::CTelephoneRecord490()
    : m_item1(0, telephoneRecord490Item1Range),
      m_item2(0, telephoneRecord490Item2Range),
      m_item3(1999, telephoneRecord490Item3Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x490;
    m_fieldCount = 3;
    m_e0 = 1;
    m_opTypes = 0x9007;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_get.setCount(2);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_get.append(&m_item3);
    m_setGet.setCount(2);
    m_setGet.append(&m_item1);
    m_setGet.append(&m_item2);
    m_setGet.append(&m_item3);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecord510::CTelephoneRecord510()
    : m_item1(0, tagRange),
      m_item2(0, tagRange),
      m_item3(0, tagRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x510;
    m_fieldCount = 3;
    m_e0 = 1;
    m_opTypes = 0x9007;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_get.setCount(2);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_get.append(&m_item3);
    m_setGet.setCount(2);
    m_setGet.append(&m_item1);
    m_setGet.append(&m_item2);
    m_setGet.append(&m_item3);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecord511::CTelephoneRecord511()
    : m_item1(0, tagRange),
      m_item2(0, tagRange),
      m_item3(0, byteRange),
      m_item4(0, byteRange),
      m_item5(CHBString(), 0, 0, 0, 0, '?')
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x511;
    m_fieldCount = 5;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecord514::CTelephoneRecord514()
    : m_item1(0, telephoneRecord514Item1Range),
      m_item2(0, telephoneRecord514Item2Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x514;
    m_fieldCount = 2;
    m_e0 = 1;
    m_opTypes = 0x9007;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_get.setCount(2);
    m_get.append(&m_item1);
    m_get.append(&m_item2);
    m_setGet.setCount(2);
    m_setGet.append(&m_item1);
    m_setGet.append(&m_item2);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecordc4f::CTelephoneRecordc4f()
    : m_item1(0, telephoneRecordc4fItem1Range),
      m_item2(CHBString(), 40, 0, 0, 0, '?'),
      m_item3(0, telephoneRecordc4fItem3Range),
      m_item4(0),
      m_item5(0, telephoneRecordc4fItem5Range),
      m_item6(0, telephoneRecordc4fItem6Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0xc4f;
    m_fieldCount = 6;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_status.append(&m_item5);
    m_status.append(&m_item6);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecordc50::CTelephoneRecordc50()
    : m_item1(0, telephoneRecordc50Item1Range),
      m_item2(0, telephoneRecordc50Item2Range),
      m_item3(0, telephoneRecordc50Item3Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0xc50;
    m_fieldCount = 3;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecordc52::CTelephoneRecordc52()
    : m_item1(0, telephoneRecordc52Item1Range),
      m_item2(0, telephoneRecordc52Item2Range),
      m_item3(0),
      m_item4(0, telephoneRecordc52Item4Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0xc52;
    m_fieldCount = 4;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}

CTelephoneRecordc54::CTelephoneRecordc54()
    : m_item1(0, telephoneRecordc54Item1Range),
      m_item2(0, telephoneRecordc54Item2Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0xc54;
    m_fieldCount = 2;
    m_e0 = 1;
    m_opTypes = 0x9002;
    m_status.setCount(1);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_get.setCount(0);
    m_setGet.setCount(0);
    m_error.set(m_fieldCount, 0);
}
