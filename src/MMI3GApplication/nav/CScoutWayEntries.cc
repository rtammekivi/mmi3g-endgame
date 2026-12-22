/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CScoutWayEntriesC1Ev=0x0823c8dc */
struct CScoutWayEntry {
    CScoutWayEntry() : m_node(0), m_flags(0), m_state(0) {}

    short m_node;
    int m_flags;
    int m_state;
};

class CScoutWayEntries {
public:
    CScoutWayEntries();

private:
    int m_size;
    int m_header[24];
    CScoutWayEntry m_entries[8];
};

CScoutWayEntries::CScoutWayEntries() : m_size(0)
{
}
