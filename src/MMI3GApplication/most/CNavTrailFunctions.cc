/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN14CMostULongItemC1EiRK10CMostRange=0x0809cf20 _ZTV26CNavTrailRecordingFunction=0x098602ec _ZN26CNavTrailRecordingFunctionC1Ev=0x08e110a4 _ZN10CHBParaTagC1EiRK10CMostRange=0x0809cc98 _ZN15CMostStringItemC1Ei=0x0809b8c0 _ZTV21CNavTrailListFunction=0x09860384 _ZN21CNavTrailListFunctionC1Ev=0x08e11384 _ZTV23CNavTrailDeleteFunction=0x0986041c _ZN23CNavTrailDeleteFunctionC1Ev=0x08e1176c _ZTV23CNavTrailRenameFunction=0x098604b4 _ZN23CNavTrailRenameFunctionC1Ev=0x08e11a3c _ZTV23CNavTrailExportFunction=0x0986054c _ZN23CNavTrailExportFunctionC1Ev=0x08e11d40 */
#include "CNavTrailFunctions.h"

extern const CMostRange trailRecordingByteRange __asm__("d_09d104b8");
extern const CMostRange trailRenameByteRange __asm__("d_09d104a8");

CNavTrailRecordingFunction::CNavTrailRecordingFunction()
    : m_byte(0, trailRecordingByteRange), m_state(0, ulongRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfaa;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_byte);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavTrailListFunction::CNavTrailListFunction()
    : m_ulong0(0, ulongRange), m_ulong1(0, ulongRange), m_tag(0, tagRange), m_data0(4024), m_data1(16)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfab;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_ulong0);
    m_get.append(&m_ulong1);
    m_get.append(&m_tag);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavTrailDeleteFunction::CNavTrailDeleteFunction()
    : m_data0(4024), m_data1(16)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfac;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data1);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data0);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavTrailRenameFunction::CNavTrailRenameFunction()
    : m_data(16), m_byte(0, trailRenameByteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfad;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_data);
    m_get.append(&m_byte);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CNavTrailExportFunction::CNavTrailExportFunction()
    : m_data(16)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xfae;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_data);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_data);
    m_result.setCount(0);
    m_error.set(1, 0);
}
