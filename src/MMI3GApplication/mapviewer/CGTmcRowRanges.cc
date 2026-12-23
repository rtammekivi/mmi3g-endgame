/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGTmcRowRangeC1ERKS_=0x0923b4b4 _ZN13CGTmcRowRangeD1Ev=0x0808b128 */
struct CGTmcRowRange {
    CGTmcRowRange(const CGTmcRowRange &other);
    ~CGTmcRowRange();

    unsigned short m_first;
    unsigned short m_last;
};

int findFirstRow(const CGTmcRowRange *rows, int count, const int &key, int compare) __asm__("FUN_093497ac");
int findLastRow(const CGTmcRowRange *rows, int count, const int &key, int compare) __asm__("FUN_0934983c");

class CGTmcRowRanges {
public:
    void add(CGTmcRowRange range) __asm__("FUN_0934a3d8");

private:
    CGTmcRowRange &at(int index) __asm__("FUN_0808b28c");
    void insert(int index, int n, const CGTmcRowRange *ranges) __asm__("FUN_0808bc24");
    void remove(int first, int last) __asm__("FUN_0808bfd4");
    int findFirst(const int &row)
    {
        int count = m_count;
        return findFirstRow(&at(0), count, row, 0);
    }
    int findLast(const int &row)
    {
        int count = m_count;
        return findLastRow(&at(0), count, row, 0);
    }

    int m_count;
    int m_capacity;
    CGTmcRowRange *m_data;
};

void CGTmcRowRanges::add(CGTmcRowRange range)
{
    if (!m_count) {
        insert(0, 1, &range);
        return;
    }
    int first = findFirst(range.m_first);
    int last = findLast(range.m_last);
    if (last < m_count) {
        const CGTmcRowRange &next = at(last);
        if (next.m_first <= range.m_last)
            range.m_last = next.m_last;
        else
            last--;
    } else {
        last = m_count - 1;
        const CGTmcRowRange &next = at(last);
        if (range.m_last < next.m_last)
            range.m_last = next.m_last;
    }
    if (first < m_count) {
        if (first <= last)
            remove(first, last);
    }
    bool isMerged = false;
    if (first > 0) {
        CGTmcRowRange &previous = at(first - 1);
        isMerged = previous.m_last >= range.m_first;
        if (isMerged)
            previous.m_last = range.m_last;
    }
    if (!isMerged)
        insert(first, 1, &range);
}
