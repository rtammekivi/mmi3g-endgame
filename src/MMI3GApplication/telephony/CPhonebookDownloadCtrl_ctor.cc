/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN26CPhonebookDownloadCtrlBaseC2Ev=0x091cabe8 _ZN22CPhonebookDeviceClientC1EP22CPhonebookDownloadCtrl9CHBString=0x089a1078 _ZN39CPhonebookDownloadCtrlActionHandlerImplC1EP22CPhonebookDownloadCtrl=0x0899e3e8 _ZN25CPhonebookDownloadCtrlFSMC1EP35CPhonebookDownloadCtrlActionHandler=0x0921d92c _ZN21CProfileManagerClientC1EP22CPhonebookDownloadCtrl=0x0899de48 _ZN25CPhonebookBluetoothClientC1EP22CPhonebookDownloadCtrl=0x0899d260 _ZN9THBVectorI19TelPhonebookStorageEC1Ev=0x084be93c _ZN9THBVectorI23CPhonebookStorageDeviceEC1Ev=0x089a2530 _ZN24CPhonebookConnectionInfoC1Ev=0x089a2550 _ZN13CPdcDmsClientC1EP22CPhonebookDownloadCtrl=0x0899d650 _ZN26CPhonebookStorageProtocolsC1Ev=0x089a2904 _ZTV22CPhonebookDownloadCtrl=0x0970db38 _ZN22CPhonebookDownloadCtrlC1EP15CTelephonyPhone=0x089a291c */
#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo phonebookDownloadCtrlTrace __asm__("d_09d07980");
extern const char bluephoneName[] __asm__("s_0970dbd0");
extern const char nadPhoneName[] __asm__("s_0970dbdc");
extern const char emptyText[] __asm__("d_0970dbe8");

CPhonebookDownloadCtrl::CPhonebookDownloadCtrl(CTelephonyPhone *phone)
    : m_phone(phone), m_bluephone(this, bluephoneName), m_nad(this, nadPhoneName), m_client(0), m_actionHandler(this), m_fsm(&m_actionHandler),
      m_profileManager(this), m_bluetooth(this), m_database(this), m_abortPending(0), m_downloadPending(0)
{
    CHBTrace trace(&phonebookDownloadCtrlTrace);
    m_connectionInfo.m_bdAddr = emptyText;
    m_connectionInfo.m_simId = emptyText;
    m_connectionInfo.m_name = emptyText;
    m_fsm.getStatus().m_disconnecting = 0;
    m_fsm.start();
    setAvailable(0);
    setState(1);
    m_fsm.getStatus().m_downloadState = 1;
}
