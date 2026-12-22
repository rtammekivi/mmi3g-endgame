/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CInterfaceVersionC1Ettt=0x08084d2c _ZN17CInterfaceVersionC1Ett=0x08084d62 _ZN17CInterfaceVersionC1ERKS_=0x08084d7e */
class CInterfaceVersion {
public:
    CInterfaceVersion(unsigned short major, unsigned short minor, unsigned short patch);
    CInterfaceVersion(unsigned short major, unsigned short minor);
    CInterfaceVersion(const CInterfaceVersion &other);

private:
    unsigned short m_major;
    unsigned short m_minor;
    unsigned short m_patch;
};

CInterfaceVersion::CInterfaceVersion(unsigned short major, unsigned short minor, unsigned short patch) : m_major(major), m_minor(minor), m_patch(patch)
{
}

CInterfaceVersion::CInterfaceVersion(unsigned short major, unsigned short minor) : m_major(major), m_minor(minor), m_patch(0)
{
}

CInterfaceVersion::CInterfaceVersion(const CInterfaceVersion &other) : m_major(other.m_major), m_minor(other.m_minor), m_patch(other.m_patch)
{
}
