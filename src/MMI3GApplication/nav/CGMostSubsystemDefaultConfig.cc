/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/waveplayer */
/* asmtree-syms: _ZN17CMostRegistryLockD1Ev=0x08075598 _Znwj=0x0807e738 _ZN20CNetworkMasterFblockC1EhjPvS0_S0_=0x08de687c */
#include "CMostFblockRegistry.h"
#include "CNetworkMasterFblock.h"

CMostFblock *createNetworkMasterFblock(int instance, int client, int options) __asm__("FUN_08de0428");
extern const char sCGMostSubsystemDefaultConfigCpp[] __asm__("s_09856950");

enum { FBLOCK_NETWORK_MASTER = 2 };

CMostFblock *createNetworkMasterFblock(int instance, int client, int options)
{
    if (options)
        hbAssertFailed(763, sCGMostSubsystemDefaultConfigCpp);
    unsigned char id = configuredFblockId(mostConfiguration(), FBLOCK_NETWORK_MASTER);
    int address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CMostFblock *existing = registry->find(address);
    CMostFblock *fblock = existing;
    if (!existing) {
        CMostRegistryLock lock;
        void *control = mostControlClient();
        fblock = (CMostFblock *)new CNetworkMasterFblock(id, instance, (void *)client, control, existing);
        registry->add(address, fblock);
    } else {
        fblock->addDevice((void *)client);
    }
    return fblock;
}
