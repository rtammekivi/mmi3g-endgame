/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct SDiagMemoryKey {
    unsigned m_address;
    unsigned char m_kind;
};

int isGreater(const SDiagMemoryKey &first, const SDiagMemoryKey &second) __asm__("FUN_093a6e34");

int isGreater(const SDiagMemoryKey &first, const SDiagMemoryKey &second)
{
    return first.m_address > second.m_address || (first.m_address == second.m_address && first.m_kind > second.m_kind);
}
