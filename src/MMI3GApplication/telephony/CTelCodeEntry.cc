/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CTelCodeEntryC1ERKS_=0x08419430 */

class CTelCodeEntry {
public:
    CTelCodeEntry(const CTelCodeEntry &other);

private:
    unsigned char m_kind;
    short m_code;
};

CTelCodeEntry::CTelCodeEntry(const CTelCodeEntry &other) : m_kind(other.m_kind), m_code(other.m_code)
{
}
