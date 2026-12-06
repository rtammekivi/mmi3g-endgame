/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CPIPodSortCmpC1ERKS_=0x087b45a8 _ZN14CPIPodSortElemC1Ev=0x087b3728 _ZN14CPIPodSortElemD1Ev=0x087b3748 */

struct CPIPodSortElem {
    CPIPodSortElem();
    ~CPIPodSortElem();
    char m_d[20];
};

struct CPIPodSortCmp {
    CPIPodSortCmp(const CPIPodSortCmp &c);
    int compare(const CPIPodSortElem &a, const CPIPodSortElem &b) const __asm__("FUN_087b44e8");
};

struct CPIPodSortList {
    int m_count;
    int m_capacity;
    CPIPodSortElem *m_data;
    CPIPodSortElem m_default;
    const CPIPodSortElem &operator[](int i) const __asm__("FUN_087b4358");
    CPIPodSortElem &operator[](int i) __asm__("FUN_087b43bc");
    void insert(int index, int n, const CPIPodSortElem *values) __asm__("FUN_087b4b74");
};

int ipodLowerBound(const CPIPodSortElem *first, int n, const CPIPodSortElem &value, const CPIPodSortCmp &compare)
    __asm__("FUN_087b4504");

int ipodLowerBound(const CPIPodSortElem *first, int n, const CPIPodSortElem &value, const CPIPodSortCmp &compare)
{
    int pos = 0;
    while (n > 0) {
        int half = n / 2;
        int next = half;
        if (compare.compare(first[pos + half], value) > 0) {
            next++;
            n -= next;
            pos += next;
            next = n;
        }
        n = next;
    }
    return pos;
}

struct CPIPodSortedList {
    int find(const CPIPodSortElem &value) const __asm__("FUN_087b45b8");
    int insert(const CPIPodSortElem &value) __asm__("FUN_087b4ce0");
    int insertDefault() __asm__("FUN_087b4d54");

    CPIPodSortList m_list;
    int m_multi;
    CPIPodSortCmp m_compare;
};

int CPIPodSortedList::find(const CPIPodSortElem &value) const
{
    CPIPodSortCmp compare(m_compare);
    int n = m_list.m_count;
    return ipodLowerBound(n > 0 ? &m_list[0] : 0, n, value, compare);
}

int CPIPodSortedList::insert(const CPIPodSortElem &value)
{
    int inserted = 0;
    int pos = find(value);
    if (m_multi || pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0) {
        m_list.insert(pos, 1, &value);
        inserted = 1;
    }
    return inserted;
}

int CPIPodSortedList::insertDefault()
{
    CPIPodSortElem e;
    return insert(e);
}
