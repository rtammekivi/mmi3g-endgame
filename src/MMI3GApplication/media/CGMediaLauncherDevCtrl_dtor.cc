/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CGMediaLauncherDevCtrlD1Ev=0x085dd63c _ZN22CGMediaLauncherDevCtrlD0Ev=0x085dd458 _ZTV22CGMediaLauncherDevCtrl=0x09592590 _ZdlPv=0x0807e414 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CMediaRuleListD1Ev=0x08c779a4 _ZN20CSGMediaLauncherStubD2Ev=0x085f7ea8 _ZN9CHBDevObjD2Ev=0x080753b4 _ZN27CMediaLauncherTimerListenerD2Ev=0x080857fc _ZN23CDeviceInsertedListenerD2Ev=0x085dd3d8 _ZN22CDeviceEjectedListenerD2Ev=0x085dd3f8 _ZN14CUsbDeviceInfoD1Ev=0x085f7288 _ZN22CUsbDeviceInfoExtendedD1Ev=0x085f738c _ZN13CSdDeviceInfoD1Ev=0x085f74e0 _ZN21CSdDeviceInfoExtendedD1Ev=0x085f75d0 */
#include "CGMediaLauncherDevCtrl.h"

void removeEjectedListener(CDeviceEjectedListener *listener) __asm__("FUN_085dccf8");
void removeInsertedListener(CDeviceInsertedListener *listener) __asm__("FUN_085dcd14");
int waitForProcess(unsigned short process) __asm__("FUN_080836a4");
int closeFile(int file) __asm__("FUN_0804d12c");

CGMediaLauncherDevCtrl::~CGMediaLauncherDevCtrl()
{
    removeEjectedListener(this);
    removeInsertedListener(this);
    waitForProcess(m_thread);
    if (m_file) {
        closeFile(m_file);
        m_file = -1;
    }
    if (m_usbDeviceInfo) {
        delete m_usbDeviceInfo;
        m_usbDeviceInfo = 0;
    }
    if (m_usbDeviceInfoExtended) {
        delete m_usbDeviceInfoExtended;
        m_usbDeviceInfoExtended = 0;
    }
    if (m_sdDeviceInfo) {
        delete m_sdDeviceInfo;
        m_sdDeviceInfo = 0;
    }
    if (m_sdDeviceInfoExtended) {
        delete m_sdDeviceInfoExtended;
        m_sdDeviceInfoExtended = 0;
    }
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
        m_timer = 0;
    }
}
