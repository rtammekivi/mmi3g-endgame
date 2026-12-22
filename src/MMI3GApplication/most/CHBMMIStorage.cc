/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN18CHBMMIStorageEntryC1Eiitti=0x0805ea68 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mmiStorageFile[] __asm__("s_093d2b1c");

class CHBMMIStorageEntry {
public:
    CHBMMIStorageEntry(int type, int count, unsigned short id, unsigned short flags, int value);

    unsigned short kind() const { return (m_id & 0xf000) >> 12; }
    bool isIndirect() const { return m_flags >> 8 & 1; }

    int m_count;
    unsigned short m_id;
    unsigned short m_flags;
    int m_type;
    int m_value;
};

CHBMMIStorageEntry::CHBMMIStorageEntry(int type, int count, unsigned short id, unsigned short flags, int value)
{
    m_flags = flags;
    m_id = id;
    m_type = type;
    m_count = count;
    m_value = value;
    if (count <= 0)
        hbAssertFailed(141, mmiStorageFile);
    if (kind() == 0) {
        if (m_count <= 4 && !isIndirect()) {
            if (m_count <= 0)
                hbAssertFailed(153, mmiStorageFile);
            m_id |= (count - 1 & 15) << 8;
            m_count = 1;
        } else {
            m_id = m_id & 0xfff | 0x3000;
        }
    }
}
