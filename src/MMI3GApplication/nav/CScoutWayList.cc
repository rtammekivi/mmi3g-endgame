/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CScoutWayListC1Ev=0x0823a90c */
struct ScoutLimit {
    int m_minimum;
    int m_maximum;
};

extern const ScoutLimit defaultScoutLimit __asm__("d_09427084");

class CScoutWayList {
public:
    CScoutWayList();
    void limitLengths() __asm__("FUN_0823b340");
    void setMode(int mode) __asm__("FUN_0823b378");
    bool isActive(int mode) __asm__("FUN_0823b41a");

private:
    struct Entry {
        Entry() : m_way(0), m_direction(0), m_limit(defaultScoutLimit) {}

        int m_way;
        int m_direction;
        ScoutLimit m_limit;
    };

    int m_mode;
    int m_state;
    Entry m_entries[16];
    int m_count;
    int m_start;
    int m_end;
    short m_flags;
};

CScoutWayList::CScoutWayList() : m_mode(0), m_state(0), m_count(0), m_start(0), m_end(0), m_flags(0)
{
}

void CScoutWayList::limitLengths()
{
    int longest = 212;
    for (int i = 0; i < m_count; i++) {
        Entry &entry = m_entries[i];
        if (entry.m_limit.m_minimum > longest)
            entry.m_limit.m_minimum = longest;
    }
}

void CScoutWayList::setMode(int mode)
{
    m_mode = mode;
    if (mode == 1)
        limitLengths();
    switch (m_mode) {
    case 1:
        if (m_state == 1)
            m_state = 2;
        break;
    case 2:
        m_state = 0;
        break;
    }
}

bool CScoutWayList::isActive(int mode)
{
    switch (mode) {
    case 1:
        return m_state == 1;
    case 2:
        return m_state == 1 || m_state == 2;
    }
    return false;
}
