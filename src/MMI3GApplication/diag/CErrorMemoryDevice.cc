/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN18CErrorMemoryObjectC2Ev=0x08075388 _ZN18CErrorMemoryObjectD2Ev=0x080753b4 _ZN16CErrorMemoryStubC2Ev=0x09029e94 _ZN16CErrorMemoryStubD2Ev=0x09029ec8 _ZN22CErrorMemoryClientStubC2Ev=0x0902ba20 _ZN22CErrorMemoryClientStubD2Ev=0x0902ba4c _ZN26CErrorMemoryFblockListenerC2Ev=0x080b44a4 _ZN26CErrorMemoryFblockListenerD2Ev=0x080b43a4 _ZN23CErrorMemoryApplicationC2Ev=0x08071044 _ZN23CErrorMemoryApplicationD2Ev=0x0807105c _ZN8CDtcListC1Ev=0x08073e7c _ZN8CDtcListD1Ev=0x0804d504 _ZN11CDtcClientsC1Ev=0x080642b0 _ZN11CDtcClientsD1Ev=0x0804d4b0 _ZN16CDtcRequestQueueC1Ev=0x089ba658 _ZN16CDtcRequestQueueD1Ev=0x089ba9b8 _ZN18CErrorMemoryDeviceC1Ev=0x089bbde8 _ZN18CErrorMemoryDeviceD1Ev=0x089bcad4 _ZN18CErrorMemoryDeviceD0Ev=0x089bc8cc _ZTV18CErrorMemoryDevice=0x0971a26c */
#include "CErrorMemoryDevice.h"

extern const CHBTraceInfo constructorTrace __asm__("d_09d08ac4");

CErrorMemoryDevice::CErrorMemoryDevice()
    : m_fblock(CErrorMemoryFblock::create(1, this, 0))
{
    CHBTrace trace(&constructorTrace);
    m_fblock->errorMemory()->addListener(this);
    m_fblock->dtcStatus()->addListener(this);
    setServiceState(0);
    m_codes.add(0x3fef0e);
    m_codes.add(0x3fdb0e);
    m_codes.add(0x3ff90e);
    m_codes.add(0x3ff60e);
    m_codes.add(0xccc00);
    m_codes.add(0x1800b);
    m_codes.add(0x1c501);
    m_codes.add(0xa1702);
    m_codes.add(0x21401);
    m_codes.add(0x21402);
    m_codes.add(0x29204);
    m_codes.add(0x2920c);
    m_codes.add(0x8c400);
    m_codes.add(0x9cd00);
    m_codes.add(0x8d10e);
    m_codes.add(0x41200);
    m_codes.add(0x41400);
    m_codes.add(0xc6700);
    m_codes.add(0xd3d00);
    m_codes.add(0xc5500);
    m_codes.add(0x82405);
    m_codes.add(0x82f00);
    m_codes.add(0x82f08);
    m_codes.add(0x8d30e);
    m_codes.add(0x8170c);
    m_codes.add(0x8d304);
    m_codes.add(0x8d308);
    m_codes.add(0x9940e);
    m_codes.add(0x99404);
    m_codes.add(0x99408);
    m_codes.add(0x9950e);
    m_codes.add(0x99504);
    m_codes.add(0x99508);
    m_codes.add(0x8d401);
    m_codes.add(0x8d402);
    m_codes.add(0xca801);
    m_codes.add(0xca802);
    m_codes.add(0xca901);
    m_codes.add(0xca902);
    m_codes.add(0xd2701);
    m_codes.add(0xd2702);
    m_codes.add(0xd2801);
    m_codes.add(0xd2802);
    m_codes.add(0xd2901);
    m_codes.add(0xd2902);
    m_codes.add(0xd2a00);
    m_codes.add(0xabe00);
    m_codes.add(0x41300);
    m_codes.add(0x8780c);
    m_codes.add(0x8780b);
    m_codes.add(0x8790c);
    m_codes.add(0x8790b);
    m_codes.add(0x8c403);
    m_codes.add(0x98c00);
    m_codes.add(0x98d00);
    m_codes.add(0x98e04);
    m_codes.add(0x35e0c);
    m_codes.add(0x35e0b);
    m_codes.add(0x98f04);
    m_codes.add(0x99008);
    m_codes.add(0xb6f01);
    m_codes.add(0xb6e01);
    m_codes.add(0x5f40c);
    m_codes.add(0x5f40b);
    m_codes.add(0x6490e);
    m_codes.add(0xca50c);
    m_codes.add(0xca50b);
    m_codes.add(0x8f004);
    m_codes.add(0xa5d04);
    m_codes.add(0xa5d0b);
    m_codes.add(0x7e800);
    m_codes.add(0xca000);
    m_codes.add(0xa340b);
    m_codes.add(0xe1609);
    m_codes.add(0xcce00);
    m_codes.add(0xcb600);
    m_codes.add(0xe2700);
    m_codes.add(0x33604);
    m_codes.add(0xe5b00);
    m_codes.add(0xe5c00);
    m_codes.add(0xe6000);
}

CErrorMemoryDevice::~CErrorMemoryDevice()
{
    setServiceState(0);
    for (int i = 0; i < m_requests.count(); i++)
        delete m_requests.at(i);
    m_requests.resize(0, 0);
    m_fblock->dtcStatus()->abort();
    m_fblock->errorMemory()->removeListener(this);
    m_fblock->dtcStatus()->removeListener(this);
    m_fblock->release(this);
}
