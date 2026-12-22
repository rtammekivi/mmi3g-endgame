/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN19CProfileItemVersionC1ERKS_=0x08084d7e */

class CProfileItemVersion {
public:
    CProfileItemVersion(const CProfileItemVersion &other);

private:
    short m_0[3];
};

class SProfileItemHeader {
public:
    CProfileItemVersion version() const __asm__("FUN_08368b20");

private:
    int m_settings[4];
    unsigned short m_setId;
    CProfileItemVersion m_version;
};

CProfileItemVersion SProfileItemHeader::version() const
{
    return m_version;
}
