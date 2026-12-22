/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/waveplayer */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN17CMostNotificationC2Ev=0x08098884 _ZN27CRecorderStatusNotificationC2Ev=0x084f4cc0 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN13CMostWordItemC1EiRK10CMostRange=0x0809cc98 _ZN15CMostStringItemC1Ev=0x0809b87c _ZN20CRecorderProperty300C1Ev=0x084f4ec0 _ZTV20CRecorderProperty300=0x09543bb0 _ZN20CRecorderProperty501C1Ev=0x084f85bc _ZTV20CRecorderProperty501=0x09544ab0 _ZN20CRecorderProperty502C1Ev=0x084f89f0 _ZTV20CRecorderProperty502=0x09544b28 _ZN20CRecorderProperty503C1Ev=0x084f8c24 _ZTV20CRecorderProperty503=0x09544bc0 _ZN20CRecorderProperty504C1Ev=0x084f8e58 _ZTV20CRecorderProperty504=0x09544c58 _ZN20CRecorderProperty5ffC1Ev=0x084f908c _ZTV20CRecorderProperty5ff=0x09544cf0 _ZN20CRecorderPropertye00C1Ev=0x084fa494 _ZTV20CRecorderPropertye00=0x095451a0 _ZN20CRecorderPropertyf00C1Ev=0x084fa788 _ZTV20CRecorderPropertyf00=0x09545218 */
#include "CRecorderProperties.h"

extern const CMostRange property300Range __asm__("d_09cdef40");
extern const CMostRange property501Range __asm__("d_09cdef30");
extern const CMostRange property502Range __asm__("d_09cdef20");
extern const CMostRange property5ffRange __asm__("d_09cdef10");
extern const CMostRange propertyf00Range __asm__("d_09cdef00");

CRecorderProperty300::CRecorderProperty300()
    : m_item0(0, property300Range)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_functionId = 0x300;
    m_state.m_14[4] = 1;
    m_opTypes = 0x9002;
    m_status.append(&m_item0);
    m_error.set(1, 0);
}

CRecorderProperty501::CRecorderProperty501()
    : m_item0(0, property501Range), m_item1(0, wordRange), m_item2(0, byteRange), m_item3(0, wordRange)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 0;
    m_enabled = 1;
    m_functionId = 0x501;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9002;
    m_status.setCount(4);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_status.append(&m_item3);
    m_status.append(&m_item4);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(3);
    m_result.append(&m_item1);
    m_result.append(&m_item2);
    m_result.append(&m_item3);
    m_error.set(4, 0);
}

CRecorderProperty502::CRecorderProperty502()
    : m_item0(0, property502Range)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x502;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CRecorderProperty503::CRecorderProperty503()
    : m_item0(0, wordRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x503;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CRecorderProperty504::CRecorderProperty504()
    : m_item0(0, wordRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x504;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_item0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CRecorderProperty5ff::CRecorderProperty5ff()
    : m_item0(0, property5ffRange)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_functionId = 0x5ff;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9007;
    m_status.setCount(1);
    m_status.append(&m_item0);
    m_set.setCount(1);
    m_set.append(&m_item0);
    m_get.setCount(1);
    m_get.append(&m_item0);
    m_result.setCount(1);
    m_error.set(1, 0);
}

CRecorderPropertye00::CRecorderPropertye00()
    : m_item0(0, byteRange), m_item1(0, byteRange), m_item2(0, byteRange)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_functionId = 0xe00;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9002;
    m_status.setCount(3);
    m_status.append(&m_item0);
    m_status.append(&m_item1);
    m_status.append(&m_item2);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(1);
    m_error.set(3, 0);
}

CRecorderPropertyf00::CRecorderPropertyf00()
    : m_item0(0, propertyf00Range), m_item1(0, wordRange), m_item2(0, wordRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xf00;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_item0);
    m_get.append(&m_item2);
    m_get.append(&m_item1);
    m_result.setCount(0);
    m_error.set(1, 0);
}
