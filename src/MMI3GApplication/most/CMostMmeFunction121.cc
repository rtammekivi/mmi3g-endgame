/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV19CMostMmeFunction121=0x09976da4 _ZN19CMostMmeFunction121C1Ev=0x09004ecc _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN15CMostStringItemC1Ev=0x0809b87c */
#include "CMostMmeFunctions.h"

class CMostSettings {
public:
    virtual int value0();
    virtual int value1();
    virtual int value2();
    virtual int value3();
    virtual int value4();
    virtual int value5();
    virtual int value6();
    virtual int value7();
    virtual int value8();
    virtual int value9();
};

CMostSettings *getMostSettings() __asm__("FUN_0855666c");

CMostMmeFunction121::CMostMmeFunction121()
    : m_item1(0, byteRange), m_item2(0, byteRange), m_item4(0, byteRange), m_item5(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x121;
    m_124 = 1;
    m_138 = 100;
    m_13c = getMostSettings()->value9();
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
