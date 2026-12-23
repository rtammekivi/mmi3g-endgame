/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostRemoteBlockC2EhiiPvi=0x08e42018 _ZN16CMostRemoteBlockD2Ev=0x08e42124 _ZN15CMmeFunction116C1Ev=0x0900490c _ZN15CMmeFunction120C1Ev=0x09004b74 _ZN15CMmeFunction121C1Ev=0x09004ecc _ZN15CMmeFunction122C1Ev=0x0900535c _ZN15CMmeFunction123C1Ev=0x090057d4 _ZN15CMmeFunction124C1Ev=0x09005b88 _ZN15CMmeFunction125C1Ev=0x09005fcc _ZTV15CMmeRemoteBlock=0x0997705c _ZN15CMmeRemoteBlockC1EhiiPvS0_=0x090065b0 _ZN15CMmeRemoteBlockC2EhiiPvS0_=0x09006670 */
#include "CMmeRemoteBlock.h"

CMmeRemoteBlock::CMmeRemoteBlock(unsigned char id, int instance, int client, void *bus, void *existing)
    : CMostRemoteBlock(id, instance, client, bus, 1)
{
    registerProperties(id, existing);
}
