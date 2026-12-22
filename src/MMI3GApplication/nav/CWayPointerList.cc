/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CWayPointerList {
public:
    bool append(void *const &item) __asm__("FUN_08226a82");

private:
    int m_header;
    void **m_items;
    int m_count;
    int m_capacity;
};

bool CWayPointerList::append(void *const &item)
{
    if (m_count == m_capacity)
        return false;
    m_items[m_count++] = item;
    return true;
}
