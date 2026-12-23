/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN17CMostRegistryLockD1Ev=0x08075598 _Znwj=0x0807e738 _ZN17CMostDeviceFblockC2EiiiPvS0_=0x0808fc4c _ZN15CNetBlockFblockC1EhiiPv=0x08de49cc _ZTV15CNetBlockFblock=0x09858464 */
#include "CNetBlockFblock.h"

CMostFblock *createNetBlock(int instance, int client, int options) __asm__("FUN_08ddae14");
extern const char sCGMOSTMsgDispatcherCpp[] __asm__("s_09854a58");

enum { FBLOCK_ALL = 0xff };

CNetBlockFblock::CNetBlockFblock(unsigned char id, int instance, int client, void *control)
    : CMostDeviceFblock(FBLOCK_ALL, instance, client, control, 0), m_state(0)
{
}

CMostFblock *createNetBlock(int instance, int client, int options)
{
    if (options)
        hbAssertFailed(763, sCGMOSTMsgDispatcherCpp);
    unsigned char id = configuredFblockId(mostConfiguration(), FBLOCK_ALL);
    int address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CMostFblock *fblock = registry->find(address);
    if (!fblock) {
        CMostRegistryLock lock;
        void *control = mostControlClient();
        fblock = (CMostFblock *)new CNetBlockFblock(id, instance, client, control);
        registry->add(address, fblock);
    } else {
        fblock->addDevice((void *)client);
    }
    return fblock;
}
