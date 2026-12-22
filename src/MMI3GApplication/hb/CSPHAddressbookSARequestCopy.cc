/* cflags: -gcc=3.4 -Os -fno-optimize-sibling-calls -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CSPHAddressbookSARequestC1ERKS_=0x0908ed80 _ZN10Arguments8C1ERKS_=0x0908ec88 _ZN12Arguments352C1ERKS_=0x0908ec9c _ZN12Arguments732C1ERKS_=0x0908eccc _ZN12Arguments740C1ERKS_=0x0908ece0 _ZN12Arguments760C1ERKS_=0x0908ecf4 _ZN12Arguments780C1ERKS_=0x0908ed08 _ZN12Arguments824C1ERKS_=0x0908ed1c _ZN12Arguments836C1ERKS_=0x0908ed30 _ZN12Arguments840C1ERKS_=0x0908ed44 _ZN12Arguments844C1ERKS_=0x0908ed58 _ZN12Arguments852C1ERKS_=0x0908ed6c __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */

struct Arguments0 {
    int m_0[2];
};

struct Arguments8 {
    Arguments8(const Arguments8 &other);

    int m_0[84];
};

struct Arguments352 {
    Arguments352(const Arguments352 &other);

    int m_0[85];
};

struct Arguments704 {
    int m_0[2];
};

struct Arguments712 {
    int m_0[3];
};

struct Arguments724 {
    int m_0[2];
};

struct Arguments732 {
    Arguments732(const Arguments732 &other);

    int m_0[2];
};

struct Arguments740 {
    Arguments740(const Arguments740 &other);

    int m_0[4];
};

struct Arguments760 {
    Arguments760(const Arguments760 &other);

    int m_0[5];
};

struct Arguments780 {
    Arguments780(const Arguments780 &other);

    int m_0[4];
};

struct Arguments796 {
    int m_0[2];
};

struct Arguments804 {
    int m_0[3];
};

struct Arguments816 {
    int m_0[2];
};

struct Arguments824 {
    Arguments824(const Arguments824 &other);

    int m_0[2];
};

struct Arguments836 {
    Arguments836(const Arguments836 &other);

    int m_0[1];
};

struct Arguments840 {
    Arguments840(const Arguments840 &other);

    int m_0[1];
};

struct Arguments844 {
    Arguments844(const Arguments844 &other);

    int m_0[1];
};

struct Arguments852 {
    Arguments852(const Arguments852 &other);

    int m_0[6];
};

struct CSPHAddressbookSARequest {
    CSPHAddressbookSARequest(const CSPHAddressbookSARequest &other);

    Arguments0 m_0;
    Arguments8 m_8;
    long long m_344;
    Arguments352 m_352;
    long long m_692;
    char m_700[4];
    Arguments704 m_704;
    Arguments712 m_712;
    Arguments724 m_724;
    Arguments732 m_732;
    Arguments740 m_740;
    int m_756;
    Arguments760 m_760;
    Arguments780 m_780;
    Arguments796 m_796;
    Arguments804 m_804;
    Arguments816 m_816;
    Arguments824 m_824;
    int m_832;
    Arguments836 m_836;
    Arguments840 m_840;
    Arguments844 m_844;
    int m_848;
    Arguments852 m_852;
};

CSPHAddressbookSARequest::CSPHAddressbookSARequest(const CSPHAddressbookSARequest &other)
    : m_0(other.m_0),
      m_8(other.m_8),
      m_344(other.m_344),
      m_352(other.m_352),
      m_692(other.m_692),
      m_704(other.m_704),
      m_712(other.m_712),
      m_724(other.m_724),
      m_732(other.m_732),
      m_740(other.m_740),
      m_756(other.m_756),
      m_760(other.m_760),
      m_780(other.m_780),
      m_796(other.m_796),
      m_804(other.m_804),
      m_816(other.m_816),
      m_824(other.m_824),
      m_832(other.m_832),
      m_836(other.m_836),
      m_840(other.m_840),
      m_844(other.m_844),
      m_848(other.m_848),
      m_852(other.m_852)
{
}
