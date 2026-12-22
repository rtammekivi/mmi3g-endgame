/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 _ZN13CNavSegmentIdC1ERKS_=0x083397d6 _ZN13CNavSegmentIdC1Ei=0x083397f2 */
class CNavSegmentId {
public:
    CNavSegmentId(const CNavSegmentId &id);
    CNavSegmentId(int id);

private:
    int m_id[4];
};

CNavSegmentId::CNavSegmentId(const CNavSegmentId &id)
{
    for (int i = 0; i < 4; i++)
        m_id[i] = id.m_id[i];
}

CNavSegmentId::CNavSegmentId(int id)
{
    for (int i = 0; i < 3; i++)
        m_id[i] = 0;
    m_id[3] = id;
}
