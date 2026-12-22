/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN21CtemicscpEventHandlerC2EPKc=0x08182f60 _ZN21CtemicscpEventHandlerD2Ev=0x08182f1c _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZTV17CtemicscpCallback=0x09727cbc _ZN17CtemicscpCallbackD0Ev=0x089ed76c _ZN17CtemicscpCallbackD1Ev=0x089ed728 _ZN17CtemicscpCallbackD2Ev=0x089ed6e4 _ZN21CtemicscpCallbackBaseD2Ev=0x0923a89c _ZN14CtemicSyncWaitD1Ev=0x0809a928 */
#include "CtemicscpCallback.h"

CtemicscpCallback::~CtemicscpCallback()
{
    delete m_wait;
}
