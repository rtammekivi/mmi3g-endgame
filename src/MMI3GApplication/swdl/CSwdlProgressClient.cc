/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
struct CSwdlProgress {
    int m_0[5];
    signed char m_percent;
};

struct CSwdlProgressClient {
    void reportPhase(const CSwdlProgress *progress) __asm__("FUN_086d4ffc");
    void setPercent(signed char percent) __asm__("FUN_086b1aec");
    int m_0[85];
    int m_phase;
};

void CSwdlProgressClient::reportPhase(const CSwdlProgress *progress)
{
    if (m_phase == 1)
        setPercent(progress->m_percent / 10);
    else if (m_phase == 2)
        setPercent(progress->m_percent * 89 / 100 + 10);
    else if (m_phase == 3)
        setPercent(100);
}
