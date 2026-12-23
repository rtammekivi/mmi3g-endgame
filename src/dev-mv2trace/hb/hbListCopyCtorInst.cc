/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znaj=0x08045874 _Z10hbListCopyIcEvPT_PKS0_i=0x08047994 _ZN7CHBListIcEC1ERKS0_=0x08047b00 */
void *operator new[](unsigned int size) throw();
template <class T> void hbListCopy(T *dst, const T *src, int n);
struct Base { ~Base() {} };
template <class T> struct CHBList : Base {
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
    static T *allocate(int n) { return n ? new T[n] : 0; }
    CHBList(const CHBList &other);
};
template <class T> CHBList<T>::CHBList(const CHBList &other)
    : m_count(other.m_count), m_capacity(other.m_capacity), m_data(allocate(other.m_capacity)), m_default(other.m_default)
{
    while (0) { }
    if (m_count)
        hbListCopy(m_data, other.m_data, m_count);
}
template <> void hbListCopy<char>(char *dst, const char *src, int n);
template CHBList<char>::CHBList(const CHBList<char> &other);
