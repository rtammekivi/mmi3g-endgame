/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CMostRegistryLockD1Ev=0x08075598 _ZN10CMmeFblockC1EhjPvS0_S0_=0x090065b0 _ZN10CMmeFblockC1EhjPvS0_i=0x090065b0 */
#include "../most/CMostFblockRegistry.h"

class CMmeFblock : public CMostFblock {
public:
    CMmeFblock(unsigned char id, unsigned instance, void *device, void *client, int required);

private:
    char m_0[8312];
};

extern const char sCGMmeMostDevConfigCpp[] __asm__("s_09971250");

CMostFblock *getMmeFblock(unsigned char id, unsigned instance, void *device, int reserved) __asm__("FUN_08fe5d94");

CMostFblock *getMmeFblock(unsigned char id, unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(863, sCGMmeMostDevConfigCpp);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CMmeFblock *fblock = static_cast<CMmeFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CMmeFblock(id, instance, device, client, 1);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}
