/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07974 __asm__("d_09d07974");
extern const char s_0970dba4[] __asm__("s_0970dba4");
extern const char s_0970dbb8[] __asm__("s_0970dbb8");

void CPhonebookDownloadCtrl::setClientBase(CPhonebookDeviceClient *client)
{
    CHBTrace trace(&d_09d07974);
    if (!client)
        trace.info(s_0970dba4);
    else if (trace.isEnabled(64))
        trace.debug(s_0970dbb8, client->getName().c_str());
    m_client = client;
}

void CPhonebookDownloadCtrl::requestStorageState(const int &state)
{
    setState(state);
    m_fsm.setDownloadState(state);
}
