/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV25CMostTelephoneFunction202=0x0997882c _ZN25CMostTelephoneFunction202C1Ev=0x0900e614 _ZTV25CMostTelephoneFunction251=0x0997893c _ZN25CMostTelephoneFunction251C1Ev=0x0900ead0 _ZTV25CMostTelephoneFunction402=0x09979068 _ZN25CMostTelephoneFunction402C1Ev=0x0900fe6c _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN17CMostTextPropertyC2Ev=0x084f4cc0 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 */
#include "CMostTelephoneFunctions.h"

CMostTelephoneFunction202::CMostTelephoneFunction202()
    : m_value(0, telephoneFunction202Range)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_c4 = 0;
    m_cc = 0;
    m_functionId = 0x202;
    m_d0[4] = 1;
    m_opTypes = 0x9002;
    m_status.append(&m_value);
    m_error.set(1, 0);
}

CMostTelephoneFunction251::CMostTelephoneFunction251()
    : m_value(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x251;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9805;
    m_status.setCount(1);
    m_set.setCount(1);
    m_set.append(&m_value);
    m_get.setCount(1);
    m_get.append(&m_value);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CMostTelephoneFunction402::CMostTelephoneFunction402()
    : m_first(0, telephoneFunction402FirstRange), m_second(0, telephoneFunction402SecondRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x402;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9805;
    m_status.setCount(2);
    m_status.append(&m_second);
    m_status.append(&m_first);
    m_set.setCount(1);
    m_set.append(&m_second);
    m_get.setCount(1);
    m_get.append(&m_second);
    m_result.setCount(0);
    m_error.set(2, 0);
}
