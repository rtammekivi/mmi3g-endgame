/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CWavePlayerEntryCompareC1ERKS_=0x085438f4 */
struct CWavePlayerEntry;

class CWavePlayerEntryCompare {
public:
    CWavePlayerEntryCompare(const CWavePlayerEntryCompare &other);
    int operator()(const CWavePlayerEntry &a, const CWavePlayerEntry &b) const __asm__("FUN_08543860");
};

int lowerBound(const CWavePlayerEntry *first, int count, const CWavePlayerEntry &entry,
               const CWavePlayerEntryCompare &compare) __asm__("FUN_08543880");

class CWavePlayerSortedList {
public:
    int position(const CWavePlayerEntry &entry) const __asm__("FUN_08543904");
    bool insert(const CWavePlayerEntry &entry) __asm__("FUN_08543d64");

private:
    const CWavePlayerEntry *pointer(int i) const __asm__("FUN_08543750");
    const CWavePlayerEntry &at(int i) const __asm__("FUN_085436a0");
    void insertAt(int i, int count, const CWavePlayerEntry &entry) __asm__("FUN_08543bfc");

    int m_count;
    int m_4[4];
    int m_allowDuplicates;
    CWavePlayerEntryCompare m_compare;
};

int CWavePlayerSortedList::position(const CWavePlayerEntry &entry) const
{
    CWavePlayerEntryCompare compare(m_compare);
    int count = m_count;
    const CWavePlayerEntry *first = count > 0 ? pointer(0) : 0;
    return lowerBound(first, count, entry, compare);
}

bool CWavePlayerSortedList::insert(const CWavePlayerEntry &entry)
{
    bool inserted = false;
    int i = position(entry);
    if (m_allowDuplicates || i >= m_count || m_compare(at(i), entry)) {
        insertAt(i, 1, entry);
        inserted = true;
    }
    return inserted;
}
