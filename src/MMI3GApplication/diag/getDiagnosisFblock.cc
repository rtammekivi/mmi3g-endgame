/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN17CMostRegistryLockD1Ev=0x08075598 _ZN16CDiagnosisFblockC1EhjPvS0_S0_=0x0874ce94 */
#include "../most/CMostFblockRegistry.h"

class CDiagnosisFblock : public CMostFblock {
public:
    CDiagnosisFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);

private:
    char m_0[1928];
};

extern const char s_diagnosisFile[] __asm__("s_095d0f30");
CMostFblock *getDiagnosisFblock(unsigned instance, void *device, int reserved) __asm__("FUN_086f1d20");

CMostFblock *getDiagnosisFblock(unsigned instance, void *device, int reserved)
{
    if (reserved)
        hbAssertFailed(763, s_diagnosisFile);
    unsigned char id = configuredFblockId(mostConfiguration(), 253);
    unsigned address = id << 8 | instance;
    CMostFblockRegistry *registry = fblockRegistry();
    CDiagnosisFblock *fblock = static_cast<CDiagnosisFblock *>(registry->find(address));
    if (!fblock) {
        CMostRegistryLock lock;
        void *client = mostControlClient();
        fblock = new CDiagnosisFblock(id, instance, device, client, 0);
        registry->add(address, fblock);
    } else {
        fblock->addDevice(device);
    }
    return fblock;
}
