/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN11CNavIntPairC1Ev=0x08560a74 _Z10hbListCopyI11CNavIntPairEvPT_PKS1_i=0x08566804 _ZN7CHBListI11CNavIntPairE6insertEiiPKS0_=0x08566864 _Z10hbListCopyI11CNavIntQuadEvPT_PKS1_i=0x0856a338 _ZN7CHBListI11CNavIntQuadE7reserveEi=0x08576aa4 _ZN14CSystemFscListC1Ev=0x08099b5c _ZN14CSystemFscListD1Ev=0x080728e0 _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN16CGMapTrafficAreaD1Ev=0x0811175c _ZN20CPNavAudiNG3AppPOISMC1EP12CGNavAppImpliiiiiRK9CHBStringi=0x0856f618 _ZTV20CPNavAudiNG3AppPOISM=0x09563bb8 _ZN13CGNavAppPOISMC2EP12CGNavAppImpliiiiiRK9CHBStringi=0x0814194c */
class CPNavAudiNG3AppOnOffSM {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void slot10();
    virtual void startBootstrap() __asm__("FUN_0856f2c0");

    void runBootstrap() __asm__("FUN_08145e5c");

private:
    int m_4[7];
    int m_32;
};

void CPNavAudiNG3AppOnOffSM::startBootstrap()
{
    if (m_32 == 0)
        slot10();
    else
        runBootstrap();
}
