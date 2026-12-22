/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CMostRegistryLockD1Ev=0x08075598 _ZN27CInfotainmentRecorderFblockC1EhjPvS0_S0_=0x084fad38 */
#include "CMostFblockRegistry.h"

class CInfotainmentRecorderFblock : public CMostFblock {
public:
    CInfotainmentRecorderFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[19756];
};

extern const char fileOfInfotainmentRecorder[] __asm__("s_09541020");
CMostFblock *getInfotainmentRecorderFblock(unsigned instance, void *device, int reserved) __asm__("FUN_084dfa7c");

CMostFblock *getInfotainmentRecorderFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, fileOfInfotainmentRecorder);
    unsigned char id = configuredFblockId(mostConfiguration(), 226);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CInfotainmentRecorderFblock *fblock = static_cast<CInfotainmentRecorderFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CInfotainmentRecorderFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}
