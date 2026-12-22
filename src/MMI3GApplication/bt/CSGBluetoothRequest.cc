/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CBTDeviceC1Ev=0x08f6e750 _ZN13CBTLinkPolicyC1Ev=0x08fafdc4 _ZN16CBTClassOfDeviceC1Ev=0x08f6ed60 _ZN19CSGBluetoothRequestC1Ev=0x08fb4ec4 _ZN19CSGBluetoothRequestC1ER11CHBStreamIn=0x08fb5140 */

#include "CSGBluetoothMessage.h"

CHBStreamIn &operator>>(CHBStreamIn &stream, CSGBluetoothRequest &request) __asm__("FUN_08fb4fc4");

CSGBluetoothRequest::CSGBluetoothRequest()
{
}

CSGBluetoothRequest::CSGBluetoothRequest(CHBStreamIn &stream)
{
    stream >> *this;
}
