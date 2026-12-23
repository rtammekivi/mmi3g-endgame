/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostDeviceBlockC2EhjPvS0_S0_=0x0808fc4c _ZN22CObjectPushFunctionc19C1Ev=0x09006a10 _ZN22CObjectPushFunctionc10C1Ev=0x09006b20 _ZN22CObjectPushFunctionc12C1Ev=0x09006ce8 _ZN22CObjectPushFunctionc11C1Ev=0x09006ff8 _ZN22CObjectPushFunctionc09C1Ev=0x09007314 _ZN22CObjectPushFunctionc02C1Ev=0x09007424 _ZN22CObjectPushFunctionc01C1Ev=0x090077a8 _ZN22CObjectPushFunctionc00C1Ev=0x090079d4 _ZTV22CObjectPushDeviceBlock=0x09977528 _ZN22CObjectPushDeviceBlockC1EhjPvS0_S0_=0x09007e30 */
#include "CObjectPushDeviceBlock.h"

CObjectPushDeviceBlock::CObjectPushDeviceBlock(unsigned char id, unsigned instance, void *device, void *client, void *existing)
    : CMostDeviceBlock(id, instance, device, client, existing)
{
    registerProperties(id, existing);
}
