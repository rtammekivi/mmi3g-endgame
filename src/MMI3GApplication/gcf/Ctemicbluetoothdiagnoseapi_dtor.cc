/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZTV26Ctemicbluetoothdiagnoseapi=0x099e8a3c _ZN26CtemicbluetoothdiagnoseapiD1Ev=0x0922cae0 _ZN26CtemicbluetoothdiagnoseapiD0Ev=0x0922cb08 _ZN12CtemicscpapiD2Ev=0x089ec67c _ZdlPv=0x0807e414 */
#include "Ctemicbluetoothdiagnoseapi.h"

Ctemicbluetoothdiagnoseapi::~Ctemicbluetoothdiagnoseapi()
{
    m_registered = 0;
}
