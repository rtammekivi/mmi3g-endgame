/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memcmp=0x08045828 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c _ZNSsC1ERKSs=0x080451c8 __movstr_i4_odd=0x0804527c _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <map>
#include <string>

struct fq_val {
    int w[71];
};

typedef std::pair<const std::string, fq_val> fq_pair;
typedef std::_Rb_tree<std::string, fq_pair, std::_Select1st<fq_pair>, std::less<std::string>, std::allocator<fq_pair> > fq_tree_base;

void fq_rb_decrement(std::_Rb_tree_base_iterator *it) __asm__("FUN_080a5880");
void fq_rb_rebalance(std::_Rb_tree_node_base *x, std::_Rb_tree_node_base *&root) __asm__("FUN_080a5a20");

struct fq_tree : fq_tree_base {
    iterator find_(const std::string &k) __asm__("FUN_08197f40");
    iterator lower_bound_(const std::string &k) __asm__("FUN_08198060");
    iterator insert_unique_(iterator position, const value_type &v) __asm__("FUN_08198100");
    iterator insert_at(_Base_ptr x, _Base_ptr y, const value_type &v) __asm__("FUN_081982e0");
    std::pair<iterator, bool> insert_one(const value_type &v) __asm__("FUN_08198420");
    _Link_type create_node_(const value_type &v) __asm__("FUN_08198560");
};

fq_tree::iterator fq_tree:: find_(const std::string &__k)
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

fq_tree::iterator fq_tree:: lower_bound_(const std::string &__k)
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

fq_tree::iterator fq_tree:: insert_unique_(iterator __position, const value_type &__v)
{
    if (__position._M_node == _M_header->_M_left) {
        if (size() > 0 && _M_key_compare(std::_Select1st<fq_pair>()(__v), _S_key(__position._M_node)))
            return insert_at(__position._M_node, __position._M_node, __v);
        else
            return insert_one(__v).first;
    } else if (__position._M_node == _M_header) {
        if (_M_key_compare(_S_key(_M_rightmost()), std::_Select1st<fq_pair>()(__v)))
            return insert_at(0, _M_rightmost(), __v);
        else
            return insert_one(__v).first;
    } else {
        iterator __before = __position;
        fq_rb_decrement(&__before);
        if (_M_key_compare(_S_key(__before._M_node), std::_Select1st<fq_pair>()(__v))
            && _M_key_compare(std::_Select1st<fq_pair>()(__v), _S_key(__position._M_node))) {
            if (_S_right(__before._M_node) == 0)
                return insert_at(0, __before._M_node, __v);
            else
                return insert_at(__position._M_node, __position._M_node, __v);
        } else
            return insert_one(__v).first;
    }
}

fq_tree::iterator fq_tree:: insert_at(_Base_ptr __x_, _Base_ptr __y_, const value_type &__v)
{
    _Link_type __x = (_Link_type)__x_;
    _Link_type __y = (_Link_type)__y_;
    _Link_type __z;

    if (__y == _M_header || __x != 0 || _M_key_compare(std::_Select1st<fq_pair>()(__v), _S_key(__y))) {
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
    fq_rb_rebalance(__z, _M_header->_M_parent);
    ++_M_node_count;
    return iterator(__z);
}

std::pair<fq_tree::iterator, bool> fq_tree:: insert_one(const value_type &__v)
{
    _Link_type __y = _M_header;
    _Link_type __x = _M_root();
    bool __comp = true;
    while (__x != 0) {
        __y = __x;
        __comp = _M_key_compare(std::_Select1st<fq_pair>()(__v), _S_key(__x));
        __x = __comp ? _S_left(__x) : _S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp)
        if (__j == begin())
            return std::pair<iterator, bool>(insert_at(__x, __y, __v), true);
        else
            fq_rb_decrement(&__j);
    if (_M_key_compare(_S_key(__j._M_node), std::_Select1st<fq_pair>()(__v)))
        return std::pair<iterator, bool>(insert_at(__x, __y, __v), true);
    return std::pair<iterator, bool>(__j, false);
}

fq_tree::_Link_type fq_tree:: create_node_(const value_type &__x)
{
    _Link_type __tmp = _M_get_node();
    try {
        std::_Construct(&__tmp->_M_value_field, __x);
    } catch (...) {
        _M_put_node(__tmp);
        __throw_exception_again;
    }
    return __tmp;
}

struct FqDevBase {
    void *vt;
};

extern char fq_dev_vtbl __asm__("d_082b94e4");
void fq_base_ctor(FqDevBase *d) __asm__("FUN_081810c0");

void fq_dev_ctor2(FqDevBase *d)
{
    fq_base_ctor(d);
    d->vt = &fq_dev_vtbl;
}
