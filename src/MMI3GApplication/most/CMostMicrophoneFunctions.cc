/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZTV26CMostMicrophoneFunctionC00=0x09976984 _ZN26CMostMicrophoneFunctionC00C1Ev=0x090034fc _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 */
#include "CMostMicrophoneFunctions.h"

CMostMicrophoneFunctionC00::CMostMicrophoneFunctionC00()
    : m_value(0, microphoneFunctionC00Range)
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
    m_status.append(&m_value);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_value);
    m_result.setCount(0);
    m_error.set(1, 0);
}
