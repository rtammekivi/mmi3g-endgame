/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN7CHBListIcEC1ERKS0_=0x08065248 _ZN7CHBListIcE4swapERS0_=0x080653cc _ZN7CHBListIcED1Ev=0x08048b88 _ZN7CHBListIcEaSERKS0_=0x080653f8 */
template <class T> struct CHBList {
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
    CHBList(const CHBList &o);
    ~CHBList();
    void swap(CHBList &other);
    CHBList &operator=(const CHBList &o);
};

template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &o)
{
    if (this != &o) {
        CHBList tmp(o);
        swap(tmp);
    }
    return *this;
}

template CHBList<char> &CHBList<char>::operator=(const CHBList<char> &o);
