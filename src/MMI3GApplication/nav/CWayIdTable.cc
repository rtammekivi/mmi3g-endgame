/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CWayIdList {
public:
    const int *at(unsigned int index) const __asm__("FUN_0822666c");

    int m_ids[35];
    unsigned int m_count;
};

class CWayIdTable {
public:
    bool contains(int id) const __asm__("FUN_08226684");

private:
    char m_header[132];
    CWayIdList m_list;
};

bool CWayIdTable::contains(int id) const
{
    bool found = false;
    for (unsigned int i = 0; i < m_list.m_count; i++) {
        if (*m_list.at(i) == id) {
            found = true;
            break;
        }
    }
    return found;
}
