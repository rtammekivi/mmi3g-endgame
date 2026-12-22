/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN31CSGObjectAccessDeviceClientBaseC2EPv=0x08fdb13c _ZN31CSGObjectAccessDeviceClientBaseD2Ev=0x08fdb1a8 _ZN31CSGObjectAccessDeviceClientBaseD1Ev=0x08fdb228 _ZN31CSGObjectAccessDeviceClientBaseD0Ev=0x08fdb2a8 _ZThn16_N31CSGObjectAccessDeviceClientBaseD1Ev=0x08fdb21c _ZThn16_N31CSGObjectAccessDeviceClientBaseD0Ev=0x08fdb29c _ZThn16_N31CSGObjectAccessDeviceClientBase7notify1Ev=0x08fdbc2c _ZThn16_N31CSGObjectAccessDeviceClientBase7notify2Ev=0x08fdbc48 _ZTV31CSGObjectAccessDeviceClientBase=0x0996fc8c _ZN18CHBClient_084c99a4C2Ev=0x084c99a4 _ZN18CHBClient_084c99a4D2Ev=0x084c99c8 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSGObjectAccessDeviceClientBase.h"

extern const char sourceFile[] __asm__("s_0996fe80");

CSGObjectAccessDeviceClientBase::CSGObjectAccessDeviceClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSGObjectAccessDeviceClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSGObjectAccessDeviceClientBase::~CSGObjectAccessDeviceClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSGObjectAccessDeviceClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

void CSGObjectAccessDeviceClientBase::objectAccessReady() { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf4() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf5() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf6() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf7() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf8() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf9() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf10() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf11() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf12() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf13() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf14() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf15() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf16() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf17() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf18() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf19() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf20() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf21() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf22() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf23() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf24() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf25() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf26() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf27() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf28() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf29() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf30() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf31() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf32() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf33() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf34() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf35() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf36() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf37() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf38() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf39() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf40() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf41() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf42() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf43() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf44() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf45() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf46() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf47() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf48() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf49() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf50() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf51() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf52() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseObjectTypes(const int &error, const CIdList &types) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf54() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseObjectType(const int &error, const CHBString &name) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf56() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf57() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf58() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf59() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf60() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf61() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf62() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf63() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf64() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf65() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf66() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseObjects(const int &error, const CIdList &objects) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf68() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseGet(const int &error, const CIdList &types, const CRecordList &records) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf70() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf71() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf72() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseModify(const int &error, const int &object) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf74() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf75() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf76() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf77() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf78() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf79() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf80() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf81() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf82() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf83() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf84() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseComplexTypes(const int &error, const CIdList &types, const CStringList &names) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf86() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf87() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf88() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf89() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf90() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf91() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf92() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf93() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf94() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf95() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf96() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf97() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf98() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseDelete(const int &error, const int &object) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf100() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf101() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf102() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf103() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf104() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf105() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf106() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::responseGetAll(const int &error, const CIdList &types, const CRecordList &records) { hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf108() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf109() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf110() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf111() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf112() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf113() { return hbNotSupported(); }
int CSGObjectAccessDeviceClientBase::vf114() { return hbNotSupported(); }
void CSGObjectAccessDeviceClientBase::notify1() {}
void CSGObjectAccessDeviceClientBase::notify2() {}
