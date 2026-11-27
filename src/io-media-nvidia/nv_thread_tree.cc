/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdlPv=0x08045420 */
#include <map>

struct NvThreadInfo;

struct INvThreading {
    const void *vt;
};

extern char d_082b5456[];

typedef std::pair<const int, NvThreadInfo *> nv_thread_pair;
typedef std::_Rb_tree<int, nv_thread_pair, std::_Select1st<nv_thread_pair>, std::less<int>, std::allocator<nv_thread_pair> > nv_thread_tree_base;

void rb_increment(std::_Rb_tree_base_iterator *it) __asm__("FUN_08103a00");
void rb_decrement(std::_Rb_tree_base_iterator *it) __asm__("FUN_080a5880");
void rb_rebalance(std::_Rb_tree_node_base *x, std::_Rb_tree_node_base *&root) __asm__("FUN_080a5a20");
void rb_rotate_left(std::_Rb_tree_node_base *x, std::_Rb_tree_node_base *&root) __asm__("FUN_080a5b80");
void rb_rotate_right(std::_Rb_tree_node_base *x, std::_Rb_tree_node_base *&root) __asm__("FUN_080a5c00");
std::_Rb_tree_node_base *rb_rebalance_for_erase(std::_Rb_tree_node_base *z, std::_Rb_tree_node_base *&root,
                                                 std::_Rb_tree_node_base *&leftmost,
                                                 std::_Rb_tree_node_base *&rightmost) __asm__("FUN_08164e80");

struct nv_thread_tree : nv_thread_tree_base {
    void erase_(_Link_type x) __asm__("FUN_08164860");
    iterator lower_bound_(const int &k) __asm__("FUN_081648c0");
    iterator insert_unique_(iterator position, const value_type &v) __asm__("FUN_08164900");
    iterator find_(const int &k) __asm__("FUN_08164a20");
    size_type erase_key(const int &k) __asm__("FUN_08164aa0");
    std::pair<iterator, bool> insert_one(const value_type &v) __asm__("FUN_08164b60");
    iterator insert_at(_Base_ptr x, _Base_ptr y, const value_type &v) __asm__("FUN_08164c60");
    iterator upper_bound_(const int &k) __asm__("FUN_08164d60");
    void erase_range(iterator first, iterator last) __asm__("FUN_08164da0");
    _Link_type create_node_(const value_type &x) __asm__("FUN_08165260");

    std::pair<iterator, iterator> equal_range_(const int &__k)
    {
        return std::pair<iterator, iterator>(lower_bound_(__k), upper_bound_(__k));
    }
};

static inline int nv_distance_(nv_thread_tree::iterator __first, nv_thread_tree::iterator __last,
                                std::bidirectional_iterator_tag)
{
    int __n = 0;
    while (__first != __last) {
        rb_increment(&__first);
        ++__n;
    }
    return __n;
}

static inline int nv_distance(nv_thread_tree::iterator __first, nv_thread_tree::iterator __last)
{
    return nv_distance_(__first, __last, std::__iterator_category(__first));
}

void nv_thread_tree::erase_(_Link_type __x)
{
    while (__x != 0) {
        erase_(_S_right(__x));
        _Link_type __y = _S_left(__x);
        destroy_node(__x);
        __x = __y;
    }
}

nv_thread_tree::iterator nv_thread_tree::lower_bound_(const int &__k)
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

nv_thread_tree::iterator nv_thread_tree::insert_unique_(iterator __position, const value_type &__v)
{
    if (__position._M_node == _M_header->_M_left) {
        if (size() > 0 && _M_key_compare(std::_Select1st<nv_thread_pair>()(__v), _S_key(__position._M_node)))
            return insert_at(__position._M_node, __position._M_node, __v);
        else
            return insert_one(__v).first;
    } else if (__position._M_node == _M_header) {
        if (_M_key_compare(_S_key(_M_rightmost()), std::_Select1st<nv_thread_pair>()(__v)))
            return insert_at(0, _M_rightmost(), __v);
        else
            return insert_one(__v).first;
    } else {
        iterator __before = __position;
        rb_decrement(&__before);
        if (_M_key_compare(_S_key(__before._M_node), std::_Select1st<nv_thread_pair>()(__v))
            && _M_key_compare(std::_Select1st<nv_thread_pair>()(__v), _S_key(__position._M_node))) {
            if (_S_right(__before._M_node) == 0)
                return insert_at(0, __before._M_node, __v);
            else
                return insert_at(__position._M_node, __position._M_node, __v);
        } else
            return insert_one(__v).first;
    }
}

nv_thread_tree::iterator nv_thread_tree::find_(const int &__k)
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

nv_thread_tree::size_type nv_thread_tree::erase_key(const int &__x)
{
    std::pair<iterator, iterator> __p = equal_range_(__x);
    size_type __n = nv_distance(__p.first, __p.second);
    erase_range(__p.first, __p.second);
    return __n;
}

std::pair<nv_thread_tree::iterator, bool> nv_thread_tree::insert_one(const value_type &__v)
{
    _Link_type __y = _M_header;
    _Link_type __x = _M_root();
    bool __comp = true;
    while (__x != 0) {
        __y = __x;
        __comp = _M_key_compare(std::_Select1st<nv_thread_pair>()(__v), _S_key(__x));
        __x = __comp ? _S_left(__x) : _S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp) {
        if (__j == begin())
            return std::pair<iterator, bool>(insert_at(__x, __y, __v), true);
        else
            rb_decrement(&__j);
    }
    if (_M_key_compare(_S_key(__j._M_node), std::_Select1st<nv_thread_pair>()(__v)))
        return std::pair<iterator, bool>(insert_at(__x, __y, __v), true);
    return std::pair<iterator, bool>(__j, false);
}

void inv_threading_dtor(INvThreading *t) __asm__("FUN_08164c20");
void inv_threading_dtor(INvThreading *t)
{
    t->vt = d_082b5456 + 10;
}

void inv_threading_delete(INvThreading *t) __asm__("FUN_08164c40");
void inv_threading_delete(INvThreading *t)
{
    t->vt = d_082b5456 + 10;
    operator delete(t);
}

nv_thread_tree::iterator nv_thread_tree::insert_at(_Base_ptr __x_, _Base_ptr __y_, const value_type &__v)
{
    _Link_type __x = (_Link_type)__x_;
    _Link_type __y = (_Link_type)__y_;
    _Link_type __z;

    if (__y == _M_header || __x != 0 || _M_key_compare(std::_Select1st<nv_thread_pair>()(__v), _S_key(__y))) {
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
    rb_rebalance(__z, _M_header->_M_parent);
    ++_M_node_count;
    return iterator(__z);
}

nv_thread_tree::iterator nv_thread_tree::upper_bound_(const int &__k)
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

void nv_thread_tree::erase_range(iterator __first, iterator __last)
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
            rb_increment(&__first);
            _Link_type __y = (_Link_type)rb_rebalance_for_erase(__tmp._M_node, _M_header->_M_parent, _M_header->_M_left,
                                                               _M_header->_M_right);
            destroy_node(__y);
            --_M_node_count;
        }
}

std::_Rb_tree_node_base *rb_rebalance_for_erase(std::_Rb_tree_node_base *__z, std::_Rb_tree_node_base *&__root,
                                                 std::_Rb_tree_node_base *&__leftmost,
                                                 std::_Rb_tree_node_base *&__rightmost)
{
    std::_Rb_tree_node_base *__y = __z;
    std::_Rb_tree_node_base *__x = 0;
    std::_Rb_tree_node_base *__x_parent = 0;
    if (__y->_M_left == 0)
        __x = __y->_M_right;
    else if (__y->_M_right == 0)
        __x = __y->_M_left;
    else {
        __y = __y->_M_right;
        while (__y->_M_left != 0)
            __y = __y->_M_left;
        __x = __y->_M_right;
    }
    if (__y != __z) {
        __z->_M_left->_M_parent = __y;
        __y->_M_left = __z->_M_left;
        if (__y != __z->_M_right) {
            __x_parent = __y->_M_parent;
            if (__x)
                __x->_M_parent = __y->_M_parent;
            __y->_M_parent->_M_left = __x;
            __y->_M_right = __z->_M_right;
            __z->_M_right->_M_parent = __y;
        } else
            __x_parent = __y;
        if (__root == __z)
            __root = __y;
        else if (__z->_M_parent->_M_left == __z)
            __z->_M_parent->_M_left = __y;
        else
            __z->_M_parent->_M_right = __y;
        __y->_M_parent = __z->_M_parent;
        std::swap(__y->_M_color, __z->_M_color);
        __y = __z;
    } else {
        __x_parent = __y->_M_parent;
        if (__x)
            __x->_M_parent = __y->_M_parent;
        if (__root == __z)
            __root = __x;
        else if (__z->_M_parent->_M_left == __z)
            __z->_M_parent->_M_left = __x;
        else
            __z->_M_parent->_M_right = __x;
        if (__leftmost == __z) {
            if (__z->_M_right == 0)
                __leftmost = __z->_M_parent;
            else
                __leftmost = std::_Rb_tree_node_base::_S_minimum(__x);
        }
        if (__rightmost == __z) {
            if (__z->_M_left == 0)
                __rightmost = __z->_M_parent;
            else
                __rightmost = std::_Rb_tree_node_base::_S_maximum(__x);
        }
    }
    if (__y->_M_color != std::_M_red) {
        while (__x != __root && (__x == 0 || __x->_M_color == std::_M_black))
            if (__x == __x_parent->_M_left) {
                std::_Rb_tree_node_base *__w = __x_parent->_M_right;
                if (__w->_M_color == std::_M_red) {
                    __w->_M_color = std::_M_black;
                    __x_parent->_M_color = std::_M_red;
                    rb_rotate_left(__x_parent, __root);
                    __w = __x_parent->_M_right;
                }
                if ((__w->_M_left == 0 || __w->_M_left->_M_color == std::_M_black)
                    && (__w->_M_right == 0 || __w->_M_right->_M_color == std::_M_black)) {
                    __w->_M_color = std::_M_red;
                    __x = __x_parent;
                    __x_parent = __x_parent->_M_parent;
                } else {
                    if (__w->_M_right == 0 || __w->_M_right->_M_color == std::_M_black) {
                        __w->_M_left->_M_color = std::_M_black;
                        __w->_M_color = std::_M_red;
                        rb_rotate_right(__w, __root);
                        __w = __x_parent->_M_right;
                    }
                    __w->_M_color = __x_parent->_M_color;
                    __x_parent->_M_color = std::_M_black;
                    if (__w->_M_right)
                        __w->_M_right->_M_color = std::_M_black;
                    rb_rotate_left(__x_parent, __root);
                    break;
                }
            } else {
                std::_Rb_tree_node_base *__w = __x_parent->_M_left;
                if (__w->_M_color == std::_M_red) {
                    __w->_M_color = std::_M_black;
                    __x_parent->_M_color = std::_M_red;
                    rb_rotate_right(__x_parent, __root);
                    __w = __x_parent->_M_left;
                }
                if ((__w->_M_right == 0 || __w->_M_right->_M_color == std::_M_black)
                    && (__w->_M_left == 0 || __w->_M_left->_M_color == std::_M_black)) {
                    __w->_M_color = std::_M_red;
                    __x = __x_parent;
                    __x_parent = __x_parent->_M_parent;
                } else {
                    if (__w->_M_left == 0 || __w->_M_left->_M_color == std::_M_black) {
                        __w->_M_right->_M_color = std::_M_black;
                        __w->_M_color = std::_M_red;
                        rb_rotate_left(__w, __root);
                        __w = __x_parent->_M_left;
                    }
                    __w->_M_color = __x_parent->_M_color;
                    __x_parent->_M_color = std::_M_black;
                    if (__w->_M_left)
                        __w->_M_left->_M_color = std::_M_black;
                    rb_rotate_right(__x_parent, __root);
                    break;
                }
            }
        if (__x)
            __x->_M_color = std::_M_black;
    }
    return __y;
}
