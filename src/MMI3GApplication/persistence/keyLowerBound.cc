/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CKeyCompareC1ERKS_=0x08921ab0 */
struct SKeyEntry {
    long long m_key;
    int m_values[3];
};

class CKeyCompare {
public:
    CKeyCompare(const CKeyCompare &other);
    int compare(const SKeyEntry &entry, const long long &key) const __asm__("FUN_08921a0c");
};

class CKeyEntryList {
public:
    const SKeyEntry &at(int index) const __asm__("FUN_08921984");
    int find(const long long &key) const __asm__("FUN_08921ac0");

private:
    int m_count;
    int m_capacity;
    SKeyEntry *m_entries;
    SKeyEntry m_default;
    int m_allowDuplicates;
    CKeyCompare m_compare;
};

int lowerBound(const SKeyEntry *entries, int count, const long long &key, const CKeyCompare &compare) __asm__("FUN_08921a38");

int lowerBound(const SKeyEntry *entries, int count, const long long &key, const CKeyCompare &compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int size = half;
        if (compare.compare(entries[first + half], key) > 0) {
            size++;
            first += size;
            size = count - size;
        }
        count = size;
    }
    return first;
}

int CKeyEntryList::find(const long long &key) const
{
    CKeyCompare compare(m_compare);
    int count = m_count;
    return lowerBound(count > 0 ? &at(0) : 0, count, key, compare);
}
