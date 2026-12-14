/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */

int hbListCheckRemove(const void *list, int first, int last, int line) __asm__("FUN_08084924");

struct CEntSource {
    int m_src;
    int m_sink;
    int m_cluster;
    int m_state;
};

struct CEntSourceList {
    void remove(int first, int last) __asm__("FUN_0838bfc4");

    int m_count;
    int m_capacity;
    CEntSource *m_data;
    CEntSource m_default;
};

void CEntSourceList::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}
