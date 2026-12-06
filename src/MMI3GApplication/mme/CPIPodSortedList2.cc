/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPIPodSortBCmpC1ERKS_=0x087bd320 _ZN14CPIPodSortCCmpC1ERKS_=0x087bf24c */

struct CPIPodSortBElem {
    char m_d[36];
};

struct CPIPodSortBCmp {
    CPIPodSortBCmp(const CPIPodSortBCmp &c);
    int compare(const CPIPodSortBElem &a, const CPIPodSortBElem &b) const __asm__("FUN_087bd150");
};

struct CPIPodSortBList {
    int m_count;
    int m_capacity;
    CPIPodSortBElem *m_data;
    CPIPodSortBElem m_default;
    const CPIPodSortBElem &operator[](int i) const __asm__("FUN_087bbae4");
    CPIPodSortBElem &operator[](int i) __asm__("FUN_087bbb34");
    void insert(int index, int n, const CPIPodSortBElem *values) __asm__("FUN_087bd4bc");
};

int ipodLowerBound(const CPIPodSortBElem *first, int n, const CPIPodSortBElem &value, const CPIPodSortBCmp &compare)
    __asm__("FUN_087bd17c");

int ipodLowerBound(const CPIPodSortBElem *first, int n, const CPIPodSortBElem &value, const CPIPodSortBCmp &compare)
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

struct CPIPodSortBedList {
    int find(const CPIPodSortBElem &value) const __asm__("FUN_087bd330");
    int indexOf(const CPIPodSortBElem &value) const __asm__("FUN_087bd384");
    int insert(const CPIPodSortBElem &value) __asm__("FUN_087bd628");

    CPIPodSortBList m_list;
    int m_multi;
    CPIPodSortBCmp m_compare;
};

int CPIPodSortBedList::find(const CPIPodSortBElem &value) const
{
    CPIPodSortBCmp compare(m_compare);
    int n = m_list.m_count;
    return ipodLowerBound(n > 0 ? &m_list[0] : 0, n, value, compare);
}

int CPIPodSortBedList::insert(const CPIPodSortBElem &value)
{
    int inserted = 0;
    int pos = find(value);
    if (m_multi || pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0) {
        m_list.insert(pos, 1, &value);
        inserted = 1;
    }
    return inserted;
}


int CPIPodSortBedList::indexOf(const CPIPodSortBElem &value) const
{
    int pos = find(value);
    if (pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0)
        pos = -1;
    return pos;
}


struct CPIPodSortCElem {
    char m_d[20];
};

struct CPIPodSortCCmp {
    CPIPodSortCCmp(const CPIPodSortCCmp &c);
    int compare(const CPIPodSortCElem &a, const CPIPodSortCElem &b) const __asm__("FUN_087bdab4");
};

struct CPIPodSortCList {
    int m_count;
    int m_capacity;
    CPIPodSortCElem *m_data;
    CPIPodSortCElem m_default;
    const CPIPodSortCElem &operator[](int i) const __asm__("FUN_087bcfb8");
    CPIPodSortCElem &operator[](int i) __asm__("FUN_087bd1f4");
    void insert(int index, int n, const CPIPodSortCElem *values) __asm__("FUN_087bf504");
};

int ipodLowerBound(const CPIPodSortCElem *first, int n, const CPIPodSortCElem &value, const CPIPodSortCCmp &compare)
    __asm__("FUN_087bdad0");

int ipodLowerBound(const CPIPodSortCElem *first, int n, const CPIPodSortCElem &value, const CPIPodSortCCmp &compare)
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

struct CPIPodSortCedList {
    int find(const CPIPodSortCElem &value) const __asm__("FUN_087bf25c");
    int indexOf(const CPIPodSortCElem &value) const __asm__("FUN_087bf2b0");
    int insert(const CPIPodSortCElem &value) __asm__("FUN_087bf670");

    CPIPodSortCList m_list;
    int m_multi;
    CPIPodSortCCmp m_compare;
};

int CPIPodSortCedList::find(const CPIPodSortCElem &value) const
{
    CPIPodSortCCmp compare(m_compare);
    int n = m_list.m_count;
    return ipodLowerBound(n > 0 ? &m_list[0] : 0, n, value, compare);
}

int CPIPodSortCedList::insert(const CPIPodSortCElem &value)
{
    int inserted = 0;
    int pos = find(value);
    if (m_multi || pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0) {
        m_list.insert(pos, 1, &value);
        inserted = 1;
    }
    return inserted;
}


int CPIPodSortCedList::indexOf(const CPIPodSortCElem &value) const
{
    int pos = find(value);
    if (pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0)
        pos = -1;
    return pos;
}
