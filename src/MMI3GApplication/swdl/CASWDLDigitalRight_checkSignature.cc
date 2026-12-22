/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CSWKeyListC1Eii=0x0860f3d4 _ZN10CSWKeyListD1Ev=0x0860c7a4 */
/* asmtree-syms: */
#include "CASWDLDigitalRight.h"
#include "CSWDeviceList.h"

bool CASWDLDigitalRight::checkSignature(int &keyMissing)
{
    CSWKeyList signature(1, 1);
    const char *bytes = m_content.m_signature;
    for (unsigned i = 0; i < 128; i++)
        signature.append(*bytes++);
    return verify(m_path, signature, 74, 128, keyMissing);
}
