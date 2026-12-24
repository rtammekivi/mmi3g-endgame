/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _Znaj=0x0807e760 _ZN13CHBScalarListIcEC1ERKS0_=0x081d044c _Z10hbListCopyIcEvPT_PKS0_i=0x08065a68 _ZN13CHBScalarListIhEC1ERKS0_=0x08085a24 _Z10hbListCopyIhEvPT_PKS0_i=0x08065a68 _ZN13CHBScalarListIaEC1ERKS0_=0x084442e8 _Z10hbListCopyIaEvPT_PKS0_i=0x0832b538 _ZN13CHBScalarListIsEC1ERKS0_=0x0808aadc _Z10hbListCopyIsEvPT_PKS0_i=0x0806234c _ZN13CHBScalarListIfEC1ERKS0_=0x081129bc _Z10hbListCopyIfEvPT_PKS0_i=0x0811296c _ZN13CHBScalarListIdEC1ERKS0_=0x08d2c5d0 _Z10hbListCopyIdEvPT_PKS0_i=0x08124ec4 _ZN13CHBScalarListIdEC1Ev=0x08124b04 */
struct CHBListSize {
    CHBListSize() : m_count(0), m_capacity(0) {}
    CHBListSize(const CHBListSize &other) : m_count(other.m_count), m_capacity(other.m_capacity) {}

    int m_count;
    int m_capacity;
};

template <class T> void hbListCopy(T *target, const T *source, int count);

template <class T> class CHBScalarList : public CHBListSize {
public:
    CHBScalarList();
    CHBScalarList(const CHBScalarList &other);
    static T *allocate(int n) { return n ? new T[n] : 0; }

    T *m_data;
    T m_default;
};

template <class T>
CHBScalarList<T>::CHBScalarList() : m_data(0), m_default(0)
{
}

template <class T>
CHBScalarList<T>::CHBScalarList(const CHBScalarList &other)
    : CHBListSize(other), m_data(allocate(other.m_capacity)), m_default(other.m_default)
{
    if (m_count)
        hbListCopy(m_data, other.m_data, m_count);
}

template CHBScalarList<char>::CHBScalarList(const CHBScalarList &other);
template CHBScalarList<unsigned char>::CHBScalarList(const CHBScalarList &other);
template CHBScalarList<signed char>::CHBScalarList(const CHBScalarList &other);
template CHBScalarList<short>::CHBScalarList(const CHBScalarList &other);
template CHBScalarList<float>::CHBScalarList(const CHBScalarList &other);
template CHBScalarList<double>::CHBScalarList(const CHBScalarList &other);
template CHBScalarList<double>::CHBScalarList();
