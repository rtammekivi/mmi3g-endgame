/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CPlayStatusC1ERKS_=0x0876c710 */

class CPlayStatus {
public:
    CPlayStatus(const CPlayStatus &other);

private:
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned char m_24;
    unsigned char m_25;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    unsigned char m_52;
    unsigned char m_53;
};

CPlayStatus::CPlayStatus(const CPlayStatus &other)
    : m_0(other.m_0),
      m_4(other.m_4),
      m_8(other.m_8),
      m_12(other.m_12),
      m_16(other.m_16),
      m_20(other.m_20),
      m_24(other.m_24),
      m_25(other.m_25),
      m_28(other.m_28),
      m_32(other.m_32),
      m_36(other.m_36),
      m_40(other.m_40),
      m_44(other.m_44),
      m_48(other.m_48),
      m_52(other.m_52),
      m_53(other.m_53)
{
}
