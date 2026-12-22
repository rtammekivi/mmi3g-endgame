/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CFlagIndexList {
public:
    int size() const __asm__("FUN_08226812");
    int at(int index) const __asm__("FUN_08226822");
};

class CIndexedFlags {
public:
    void assign(const CFlagIndexList &list) __asm__("FUN_08226848");
    bool isSet(int index) const __asm__("FUN_08226894");

private:
    unsigned int m_flags;
};

void CIndexedFlags::assign(const CFlagIndexList &list)
{
    m_flags = 0;
    for (int i = 0; i < list.size(); i++)
        m_flags |= 1 << list.at(i);
}

bool CIndexedFlags::isSet(int index) const
{
    return (m_flags & (1 << index)) != 0;
}
