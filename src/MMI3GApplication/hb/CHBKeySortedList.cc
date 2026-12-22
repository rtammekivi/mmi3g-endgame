/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-guess-branch-probability -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
struct CHBKeyOrder {
    int compare(const unsigned &a, const unsigned &b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

int hbKeyLowerBound(const unsigned *keys, int count, const unsigned &key, const CHBKeyOrder &order) __asm__("FUN_0808ebcc");

int hbKeyLowerBound(const unsigned *keys, int count, const unsigned &key, const CHBKeyOrder &order)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (order.compare(keys[first + half], key) < 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

class CHBKeySortedList {
public:
    int indexOf(const unsigned &key) const __asm__("FUN_0808eca0");

private:
    int find(const unsigned &key) const __asm__("FUN_0808ec60");
    const unsigned &at(int index) const __asm__("FUN_0808ec18");

    int m_count;
    int m_capacity;
    unsigned *m_keys;
    unsigned m_default;
    int m_allowDuplicates;
    CHBKeyOrder m_order;
};

int CHBKeySortedList::indexOf(const unsigned &key) const
{
    int position = find(key);
    if (position >= m_count || m_order.compare(at(position), key) != 0)
        position = -1;
    return position;
}
