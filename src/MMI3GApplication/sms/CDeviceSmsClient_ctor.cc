/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN16CDeviceSmsClientC1EP20CSmsDeviceControllerPKc=0x0896fb60 _ZN12CStorageListC1Ev=0x084a2b38 _ZTV16CDeviceSmsClient=0x096efe4c _ZN31CSGTelephonyDeviceSMSClientBaseC2EPv=0x08fdf290 */
#include "CDeviceSmsClient.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d05d60");

CDeviceSmsClient::CDeviceSmsClient(CSmsDeviceController *controller, const char *name)
    : CSGTelephonyDeviceSMSClientBase((void *)name),
      m_controller(controller),
      m_name(name)
{
    CHBTrace trace(&traceCtor);
    m_storages.append(0);
    request(0xc0000000, true);
    request(0x8000000a, true);
    request(0xc0000003, true);
}
