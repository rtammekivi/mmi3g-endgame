/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlMostTargetC1ERK9CHBStringi=0x086d7458 _ZTV15CSwdlMostTarget=0x095cb23c _ZN16CSwdlMostControlC2Ev=0x086aa568 _ZN15CSwdlMostClientC2Ev=0x086aa58c _ZN15CSwdlTargetBaseC2ERK9CHBStringiiii=0x086b2828 _ZN18CSwdlDeviceVersionC1Ev=0x086e4808 */
#include "CSwdlMostTarget.h"

CSwdlMostTarget::CSwdlMostTarget(const CHBString &name, int device)
    : CSwdlTargetBase(name, 0, 0, 0, 512), m_job(0), m_download(0), m_upload(0), m_device(device), m_1e8(0), m_1ec(0), m_1f0(0),
      m_1f4(0), m_1f8(0), m_1fc(0), m_200(0)
{
    start();
    readVersions();
    setReady(0);
}
