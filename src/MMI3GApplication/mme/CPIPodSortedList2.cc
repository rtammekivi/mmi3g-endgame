/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPIPodSortBCmpC1ERKS_=0x087bd320 _ZN14CPIPodSortCCmpC1ERKS_=0x087bf24c _ZN12CPIPodInner3C1Ev=0x087b8a6c _ZN9CHBStringD1Ev=0x08077774 _ZN11CPIPodPair3C1ERKxRK12CPIPodInner3=0x087ba804 _ZN11CPIPodPair3D1Ev=0x087ba7c0 _ZN9CPIPodKeyC1ERKiRK9CPIPodBuf=0x087bce14 _ZN9CPIPodKeyD1Ev=0x087bce34 _ZN7CHBListI9CPIPodKeyED2Ev=0x087bce44 _ZN7CHBListI9CPIPodKeyE6removeEii=0x087bf364 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#include "CHBList.h"
#include "CHBString.h"

struct CPIPodInner3 {
    CPIPodInner3();
    CPIPodInner3 &operator=(const CPIPodInner3 &i) __asm__("FUN_087b8a84");

    long long m_a;
    long long m_b;
    CHBString m_s;
    long long m_xy;
};

struct CPIPodPair3 {
    CPIPodPair3(const long long &a, const CPIPodInner3 &b);
    ~CPIPodPair3();
    CPIPodPair3 &operator=(const CPIPodPair3 &p) __asm__("FUN_087ba7d8");

    long long m_a;
    CPIPodInner3 m_inner;
};

void *ipodMemset(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");

struct CPIPodBuf {
    CPIPodBuf() { ipodMemset(this, 0, 16); }

    char m_d[16];
};

struct CPIPodKey {
    CPIPodKey(const int &a, const CPIPodBuf &b);
    ~CPIPodKey();
    CPIPodKey &operator=(const CPIPodKey &k) __asm__("FUN_087bf220");

    int m_a;
    CPIPodBuf m_b;
};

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
    int indexOfId(const long long &id) __asm__("FUN_087bd3dc");
    void set(const long long &id, const CPIPodInner3 &inner) __asm__("FUN_087bd69c");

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


int CPIPodSortBedList::indexOfId(const long long &id)
{
    return indexOf(*(CPIPodSortBElem *)&CPIPodPair3(id, CPIPodInner3()));
}

void CPIPodSortBedList::set(const long long &id, const CPIPodInner3 &inner)
{
    CPIPodPair3 pair(id, inner);
    int index = indexOf(*(CPIPodSortBElem *)&pair);
    if (index >= 0)
        *(CPIPodPair3 *)&((const CPIPodSortBList &)m_list)[index] = pair;
    else
        insert(*(CPIPodSortBElem *)&pair);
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
    int indexOfKey(const int &a) __asm__("FUN_087bf308");
    int insertKey(const int &a, const CPIPodBuf &b) __asm__("FUN_087bf6e4");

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

int CPIPodSortCedList::indexOfKey(const int &a)
{
    return indexOf(*(CPIPodSortCElem *)&CPIPodKey(a, CPIPodBuf()));
}

int CPIPodSortCedList::insertKey(const int &a, const CPIPodBuf &b)
{
    return insert(*(CPIPodSortCElem *)&CPIPodKey(a, b));
}

CPIPodPair3 &CPIPodPair3::operator=(const CPIPodPair3 &p)
{
    if (this != &p) {
        m_a = p.m_a;
        m_inner = p.m_inner;
    }
    return *this;
}

template CHBList<CPIPodKey>::~CHBList();

CPIPodKey &CPIPodKey::operator=(const CPIPodKey &k)
{
    if (this != &k) {
        m_a = k.m_a;
        m_b = k.m_b;
    }
    return *this;
}

template <> void CHBList<CPIPodKey>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    for (int i = last + 1, j = first; i < m_count; j++, i++)
        m_data[j] = m_data[i];
    m_count += first - last - 1;
}

int CPIPodSortBCmp::compare(const CPIPodSortBElem &a, const CPIPodSortBElem &b) const
{
    unsigned long long x = *(const unsigned long long *)&a;
    unsigned long long y = *(const unsigned long long *)&b;
    if (x > y)
        return -1;
    return y > x;
}
