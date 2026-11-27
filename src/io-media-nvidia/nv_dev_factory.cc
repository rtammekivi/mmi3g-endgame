/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <map>

struct nv_dev;
typedef int (*nv_dev_ctor)(nv_dev **out);

struct nv_dev_entry {
    unsigned type;
    nv_dev_ctor ctor;
};

typedef std::pair<const unsigned, nv_dev_ctor> nv_dev_pair;
typedef std::_Rb_tree<unsigned, nv_dev_pair, std::_Select1st<nv_dev_pair>, std::less<unsigned>, std::allocator<nv_dev_pair> > nv_dev_tree_base;

void rb_decrement(std::_Rb_tree_base_iterator *it) __asm__("FUN_080a5880");
void nv_dev_static_init(int init, int prio) __asm__("FUN_0810df20");

struct nv_dev_tree : nv_dev_tree_base {
    void erase_(_Link_type x) __asm__("FUN_0810e1e0");
    iterator lower_bound_(const unsigned &k) __asm__("FUN_0810e240");
    iterator insert_unique_(iterator position, const value_type &v) __asm__("FUN_0810e280");
    iterator find_(const unsigned &k) __asm__("FUN_0810e3a0");
    std::pair<iterator, bool> insert_one(const value_type &v) __asm__("FUN_0810e420");
    iterator insert_at(_Base_ptr x, _Base_ptr y, const value_type &v) __asm__("FUN_0810e4e0");

    iterator insert_(iterator position, const value_type &x)
    {
        return insert_unique_(position, x);
    }

    nv_dev_ctor &operator[](const unsigned &k)
    {
        iterator i = lower_bound_(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert_(i, value_type(k, nv_dev_ctor()));
        return (*i).second;
    }
};

extern nv_dev_tree nv_dev_types __asm__("d_08381b9c");

int nv_dev_register(const nv_dev_entry *e, unsigned n) __asm__("FUN_0810e0a0");
int nv_dev_register(const nv_dev_entry *e, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
        nv_dev_types[e[i].type] = e[i].ctor;
    return 0;
}

int nv_dev_create(unsigned type, nv_dev **out) __asm__("FUN_0810e140");
int nv_dev_create(unsigned type, nv_dev **out)
{
    nv_dev_tree::iterator it = nv_dev_types.find_(type);
    if (__builtin_expect(it == nv_dev_types.end(), 0))
        return 0x80000018;
    return (*it).second(out);
}

void nv_dev_global_init(void) __asm__("FUN_0810e1a0");
void nv_dev_global_init(void)
{
    nv_dev_static_init(1, 0xffff);
}

void nv_dev_global_fini(void) __asm__("FUN_0810e1c0");
void nv_dev_global_fini(void)
{
    nv_dev_static_init(0, 0xffff);
}

void nv_dev_tree::erase_(_Link_type __x)
{
    while (__x != 0) {
        erase_(_S_right(__x));
        _Link_type __y = _S_left(__x);
        destroy_node(__x);
        __x = __y;
    }
}

nv_dev_tree::iterator nv_dev_tree::lower_bound_(const unsigned &__k)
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

nv_dev_tree::iterator nv_dev_tree::insert_unique_(iterator __position, const value_type &__v)
{
    if (__position._M_node == _M_header->_M_left) {
        if (size() > 0 && _M_key_compare(std::_Select1st<nv_dev_pair>()(__v), _S_key(__position._M_node)))
            return insert_at(__position._M_node, __position._M_node, __v);
        else
            return insert_one(__v).first;
    } else if (__position._M_node == _M_header) {
        if (_M_key_compare(_S_key(_M_rightmost()), std::_Select1st<nv_dev_pair>()(__v)))
            return insert_at(0, _M_rightmost(), __v);
        else
            return insert_one(__v).first;
    } else {
        iterator __before = __position;
        rb_decrement(&__before);
        if (_M_key_compare(_S_key(__before._M_node), std::_Select1st<nv_dev_pair>()(__v))
            && _M_key_compare(std::_Select1st<nv_dev_pair>()(__v), _S_key(__position._M_node))) {
            if (_S_right(__before._M_node) == 0)
                return insert_at(0, __before._M_node, __v);
            else
                return insert_at(__position._M_node, __position._M_node, __v);
        } else
            return insert_one(__v).first;
    }
}

nv_dev_tree::iterator nv_dev_tree::find_(const unsigned &__k)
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
