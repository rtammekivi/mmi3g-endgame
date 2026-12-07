/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z12hbLowerBoundI9E0892515410CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08925154 _ZNK10CHBCompareI9E08925154E7compareERKS0_S3_=0x08921a0c */

struct E08925154 {
    char m_d[20];
};

template <class T> struct CHBCompare {
    int compare(const T &a, const T &b) const;
};

template <class T, class C> int hbLowerBound(const T *first, int n, const T &value, const C &compare)
{
    int pos = 0;
    while (n > 0) {
        int half = n / 2;
        int next = half;
        if (compare.compare(first[pos + half], value) >= 0) {
            next++;
            n -= next;
            pos += next;
            next = n;
        }
        n = next;
    }
    return pos;
}

template int hbLowerBound<E08925154, CHBCompare<E08925154> >(const E08925154 *, int, const E08925154 &, const CHBCompare<E08925154> &);
