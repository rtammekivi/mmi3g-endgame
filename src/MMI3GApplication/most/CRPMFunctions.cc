/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN18CMostValuePropertyC2Ev=0x08098884 _ZN14CMostFlagFieldC1Ei=0x0809e614 _ZN14CMostByteFieldC1EjRK14SMostByteRange=0x0809ca50 _ZN14CMostWordFieldC1EjRK14SMostWordRange=0x0809cc98 _ZN14CMostLongFieldC1EjRK14SMostLongRange=0x0809cf20 _ZN17CHBRPMStreamFieldC1Ev=0x0809b87c _ZTV19CRPMRequestFunction=0x09985410 _ZN19CRPMRequestFunctionC1Ev=0x0904d130 _ZTV19CRPMReleaseFunction=0x099854a8 _ZN19CRPMReleaseFunctionC1Ev=0x0904d52c _ZTV20CRPMJobStateFunction=0x09985540 _ZN20CRPMJobStateFunctionC1Ev=0x0904d830 _ZTV22CRPMReleaseAllFunction=0x099855b8 _ZN22CRPMReleaseAllFunctionC1Ev=0x0904db3c _ZTV27CRPMQueryAllocationFunction=0x09985650 _ZN27CRPMQueryAllocationFunctionC1Ev=0x0904ddd0 */
#include "CRPMFunctions.h"

CRPMRequestFunction::CRPMRequestFunction()
    : m_wait(0), m_jobId(0, fullLongRange), m_priority(1, rpmRequestRange), m_application(1, rpmRequestRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd80;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_status.append(&m_jobId);
    m_set.setCount(0);
    m_get.setCount(4);
    m_get.append(&m_application);
    m_get.append(&m_wait);
    m_get.append(&m_priority);
    m_get.append(&m_resources);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CRPMReleaseFunction::CRPMReleaseFunction()
    : m_wait(0), m_jobId(0, fullLongRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd81;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(1);
    m_status.append(&m_jobId);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_jobId);
    m_get.append(&m_wait);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CRPMJobStateFunction::CRPMJobStateFunction()
    : m_state(0, rpmJobStateRange), m_application(1, rpmJobApplicationRange), m_jobId(0, fullLongRange)
{
    m_valid = 1;
    m_c0 = 1;
    m_instance = 0;
    m_c8 = 1;
    m_enabled = 1;
    m_functionId = 0xd82;
    m_c4 = 0;
    m_cc = 0;
    m_opTypes = 0x9000;
    m_status.setCount(3);
    m_status.append(&m_jobId);
    m_status.append(&m_application);
    m_status.append(&m_state);
    m_set.setCount(0);
    m_setGet.setCount(0);
    m_get.setCount(0);
    m_error.set(3, 0);
}

CRPMReleaseAllFunction::CRPMReleaseAllFunction()
    : m_application(1, rpmReleaseAllRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd84;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9004;
    m_status.setCount(1);
    m_status.append(&m_application);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_application);
    m_result.setCount(0);
    m_error.set(1, 0);
}

CRPMQueryAllocationFunction::CRPMQueryAllocationFunction()
    : m_application(1, rpmQueryAllocationRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0xd85;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_application);
    m_status.append(&m_resources);
    m_set.setCount(0);
    m_get.setCount(1);
    m_get.append(&m_application);
    m_result.setCount(0);
    m_error.set(2, 0);
}
