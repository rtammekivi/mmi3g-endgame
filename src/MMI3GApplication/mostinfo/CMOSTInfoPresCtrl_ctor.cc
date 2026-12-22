/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SDeviceInfoC1Ev=0x09194564 _ZN11SDeviceInfoD1Ev=0x091945ac _ZN16CPersistenceDataC1Ei=0x08386b84 _ZN14CHBDebugClientC2Ev=0x08075388 _ZN16CSPHMOSTInfoStubC2Ev=0x09194678 _ZN15CNetBlockClientC2Ev=0x08dea980 _ZN14CServiceClientC2Ev=0x0808adb8 _ZN18CPersistenceClientC2Ev=0x0871a370 _ZTV17CMOSTInfoPresCtrl=0x096a6124 _ZN17CMOSTInfoPresCtrlC1Ev=0x088d62e0 */
#include "CMOSTInfoPresCtrl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d01ad8");
extern const char *netBlockName __asm__("d_09a502d0");
extern const char *serviceName __asm__("d_09a502cc");
extern const char *persistenceName __asm__("d_09a502c8");
extern const char fileName[] __asm__("s_096a620c");

CMOSTInfoPresCtrl::CMOSTInfoPresCtrl()
    : m_netBlock(CNetBlockBroker::attach(netBlockName)),
      m_service(CServiceBroker::attach(serviceName)),
      m_persistence(CPersistenceBroker::attach(persistenceName)),
      m_received(),
      m_versionData(3),
      m_valid(1)
{
    CHBTrace trace(&traceConstructor);
    if (!m_netBlock)
        hbAssertFailed(96, fileName);
    if (!m_service)
        hbAssertFailed(97, fileName);
    if (!m_persistence)
        hbAssertFailed(98, fileName);
    for (unsigned char i = 0; i < PART_COUNT; i++)
        m_received[i] = 0;
    m_netBlock->request(0xc0000000, this);
    m_netBlock->request(0xc0000001, this);
    m_netBlock->request(0xc0000002, this);
    m_service->request(0xc0000004, this);
    m_persistence->request(0x80000003, this);
    m_persistence->request(0x80000005, this);
    SDeviceInfo info;
    info.m_deviceId = 0xffff;
    info.m_groupId = 0xff;
    info.m_instance = 0xff;
    CSPHMOSTInfoStub::updateDeviceInfo(info);
    CSPHMOSTInfoStub::updateCommunicationState(1);
    CSPHMOSTInfoStub::updateNodeCount(0);
}
