/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CBTDeviceC1Ev=0x08f6e750 _ZN13CBTLinkPolicyC1Ev=0x08fafdc4 _ZN16CBTClassOfDeviceC1Ev=0x08f6ed60 _ZN13CBTProfileIdsC1Ev=0x08fafe5c _ZN16CBTDeviceRecordsC1Ev=0x08f832f8 _ZN16CBTPasskeyStatusC1Ev=0x08faff34 _ZN15CBTCompleteListC1Ev=0x08f6d7c0 _ZN16CBTInquiryResultC1Ev=0x08f6d6d8 _ZN16CSGBluetoothDataC1ERKS_=0x08fb4af4 */

#include "CSGBluetoothMessage.h"

CSGBluetoothData::CSGBluetoothData(const CSGBluetoothData &other)
{
    *this = other;
}
