/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZdlPv=0x08045420 */
#include <map>

struct NvtiIface {
    const void *vt;
};

extern char d_082b7778[];

typedef std::pair<const unsigned, void *> nvti_pair;
typedef std::_Rb_tree<unsigned, nvti_pair, std::_Select1st<nvti_pair>, std::less<unsigned>, std::allocator<nvti_pair> > nvti_tree_base;

void nvti_rb_increment(std::_Rb_tree_base_iterator *it) __asm__("FUN_08103a00");
void nvti_rb_decrement(std::_Rb_tree_base_iterator *it) __asm__("FUN_080a5880");
void nvti_rb_rebalance(std::_Rb_tree_node_base *x, std::_Rb_tree_node_base *&root) __asm__("FUN_080a5a20");
typedef std::_Rb_tree_node_base nvti_nb;
nvti_nb *nvti_rb_rebalance_for_erase(nvti_nb *z, nvti_nb *&root, nvti_nb *&leftmost, nvti_nb *&rightmost) __asm__("FUN_08164e80");

struct nvti_tree : nvti_tree_base {
    void erase_(_Link_type x) __asm__("FUN_0817bb60");
    std::pair<iterator, bool> insert_one(const value_type &v) __asm__("FUN_0817bbc0");
    iterator find_(const unsigned &k) __asm__("FUN_0817bc80");
    size_type erase_key(const unsigned &k) __asm__("FUN_0817bd00");
    iterator insert_at(_Base_ptr x, _Base_ptr y, const value_type &v) __asm__("FUN_0817be40");
    iterator lower_bound_(const unsigned &k) __asm__("FUN_0817bf40");
    iterator upper_bound_(const unsigned &k) __asm__("FUN_0817bf80");
    void erase_range(iterator first, iterator last) __asm__("FUN_0817bfc0");
    _Link_type create_node_(const value_type &x) __asm__("FUN_0817c0a0");

    std::pair<iterator, iterator> equal_range_(const unsigned &__k)
    {
        return std::pair<iterator, iterator>(lower_bound_(__k), upper_bound_(__k));
    }
};

static inline int nvti_distance_(nvti_tree::iterator __first, nvti_tree::iterator __last,
                                 std::bidirectional_iterator_tag)
{
    int __n = 0;
    while (__first != __last) {
        nvti_rb_increment(&__first);
        ++__n;
    }
    return __n;
}

static inline int nvti_distance(nvti_tree::iterator __first, nvti_tree::iterator __last)
{
    return nvti_distance_(__first, __last, std::__iterator_category(__first));
}

void nvti_tree::erase_(_Link_type __x)
{
    while (__x != 0) {
        erase_(_S_right(__x));
        _Link_type __y = _S_left(__x);
        destroy_node(__x);
        __x = __y;
    }
}

std::pair<nvti_tree::iterator, bool> nvti_tree::insert_one(const value_type &__v)
{
    _Link_type __y = _M_header;
    _Link_type __x = _M_root();
    bool __comp = true;
    while (__x != 0) {
        __y = __x;
        __comp = _M_key_compare(std::_Select1st<nvti_pair>()(__v), _S_key(__x));
        __x = __comp ? _S_left(__x) : _S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp) {
        if (__j == begin())
            return std::pair<iterator, bool>(insert_at(__x, __y, __v), true);
        else
            nvti_rb_decrement(&__j);
    }
    if (_M_key_compare(_S_key(__j._M_node), std::_Select1st<nvti_pair>()(__v)))
        return std::pair<iterator, bool>(insert_at(__x, __y, __v), true);
    return std::pair<iterator, bool>(__j, false);
}

nvti_tree::iterator nvti_tree::find_(const unsigned &__k)
{
    _Link_type __y = _M_header;
    _Link_type __x = _M_root();

    while (__x != 0)
        if (!_M_key_compare(_S_key(__x), __k))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);

    iterator __j = iterator(__y);
    return (__j == end() || _M_key_compare(__k, _S_key(__j._M_node))) ? end() : __j;
}

nvti_tree::size_type nvti_tree::erase_key(const unsigned &__x)
{
    std::pair<iterator, iterator> __p = equal_range_(__x);
    size_type __n = nvti_distance(__p.first, __p.second);
    erase_range(__p.first, __p.second);
    return __n;
}

void nvti_iaudio_dtor(NvtiIface *t) __asm__("FUN_0817bdc0");
void nvti_iaudio_dtor(NvtiIface *t)
{
    t->vt = d_082b7778 + 32;
}

void nvti_iaudio_delete(NvtiIface *t) __asm__("FUN_0817bde0");
void nvti_iaudio_delete(NvtiIface *t)
{
    t->vt = d_082b7778 + 32;
    operator delete(t);
}

void nvti_icallback_dtor(NvtiIface *t) __asm__("FUN_0817be00");
void nvti_icallback_dtor(NvtiIface *t)
{
    t->vt = d_082b7778 + 8;
}

void nvti_icallback_delete(NvtiIface *t) __asm__("FUN_0817be20");
void nvti_icallback_delete(NvtiIface *t)
{
    t->vt = d_082b7778 + 8;
    operator delete(t);
}

nvti_tree::iterator nvti_tree::insert_at(_Base_ptr __x_, _Base_ptr __y_, const value_type &__v)
{
    _Link_type __x = (_Link_type)__x_;
    _Link_type __y = (_Link_type)__y_;
    _Link_type __z;

    if (__y == _M_header || __x != 0 || _M_key_compare(std::_Select1st<nvti_pair>()(__v), _S_key(__y))) {
        __z = create_node_(__v);
        _S_left(__y) = __z;
        if (__y == _M_header) {
            _M_root() = __z;
            _M_rightmost() = __z;
        } else if (__y == _M_leftmost())
            _M_leftmost() = __z;
    } else {
        __z = create_node_(__v);
        _S_right(__y) = __z;
        if (__y == _M_rightmost())
            _M_rightmost() = __z;
    }
    _S_parent(__z) = __y;
    _S_left(__z) = 0;
    _S_right(__z) = 0;
    nvti_rb_rebalance(__z, _M_header->_M_parent);
    ++_M_node_count;
    return iterator(__z);
}

nvti_tree::iterator nvti_tree::lower_bound_(const unsigned &__k)
{
    _Link_type __y = _M_header;
    _Link_type __x = _M_root();

    while (__x != 0)
        if (!_M_key_compare(_S_key(__x), __k))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);
    return iterator(__y);
}

nvti_tree::iterator nvti_tree::upper_bound_(const unsigned &__k)
{
    _Link_type __y = _M_header;
    _Link_type __x = _M_root();

    while (__x != 0)
        if (_M_key_compare(__k, _S_key(__x)))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);
    return iterator(__y);
}

void nvti_tree::erase_range(iterator __first, iterator __last)
{
    if (__first == begin() && __last == end()) {
        if (_M_node_count != 0) {
            erase_(_M_root());
            _M_leftmost() = _M_header;
            _M_root() = 0;
            _M_rightmost() = _M_header;
            _M_node_count = 0;
        }
    } else
        while (__first != __last) {
            iterator __tmp = __first;
            nvti_rb_increment(&__first);
            _Link_type __y = (_Link_type)nvti_rb_rebalance_for_erase(__tmp._M_node, _M_header->_M_parent,
                                                                     _M_header->_M_left, _M_header->_M_right);
            destroy_node(__y);
            --_M_node_count;
        }
}

nvti_tree::_Link_type nvti_tree::create_node_(const value_type &__x)
{
    _Link_type __tmp = _M_get_node();
    std::_Construct(&__tmp->_M_value_field, __x);
    return __tmp;
}
