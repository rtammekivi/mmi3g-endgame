/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>
#include <algorithm>
extern "C" void _ZdlPv(void *p);

struct NvRefObj;
struct NvRefObjVt {
    void *v[3];
    void (*del)(NvRefObj *o);
};
struct NvRefImpl {
    int x0;
    unsigned long count;
};
struct NvRefObj {
    NvRefObjVt *vt;
    NvRefImpl impl;
};

unsigned long cdda_release(NvRefObj *o) __asm__("FUN_0810da20");
unsigned long cdda_release(NvRefObj *o)
{
    NvRefImpl *i = &o->impl;
    unsigned long r = --i->count;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

int cd_93c0(char *p) __asm__("FUN_081093c0");
int cd_9ac0(char *p) __asm__("FUN_08109ac0");
int cd_d3c0(char *p) __asm__("FUN_0810d3c0");
int cd_d440(char *p) __asm__("FUN_0810d440");
int cd_d480(char *p) __asm__("FUN_0810d480");
int cd_d4c0(char *p) __asm__("FUN_0810d4c0");
int cd_d4e0(char *p) __asm__("FUN_0810d4e0");
int cd_d6e0(char *p) __asm__("FUN_0810d6e0");
int cd_d700(char *p) __asm__("FUN_0810d700");
int cd_d740(char *p) __asm__("FUN_0810d740");
int cd_d780(char *p) __asm__("FUN_0810d780");

unsigned long th_0810da60(char *p) __asm__("FUN_0810da60");
unsigned long th_0810da60(char *p)
{
    return cdda_release((NvRefObj *)(p + *(int *)(*(char **)p - 16)));
}

int th_0810da80(char *p) __asm__("FUN_0810da80");
int th_0810da80(char *p)
{
    return cd_93c0(p + *(int *)(*(char **)p - 20));
}

int th_0810daa0(char *p) __asm__("FUN_0810daa0");
int th_0810daa0(char *p)
{
    return cd_93c0(p - 20);
}

int th_0810dac0(char *p) __asm__("FUN_0810dac0");
int th_0810dac0(char *p)
{
    return cd_93c0(p - 16);
}

int th_0810dae0(char *p) __asm__("FUN_0810dae0");
int th_0810dae0(char *p)
{
    return cd_93c0(p - 12);
}

int th_0810db00(char *p) __asm__("FUN_0810db00");
int th_0810db00(char *p)
{
    return cd_93c0(p - 4);
}

int th_0810db20(char *p) __asm__("FUN_0810db20");
int th_0810db20(char *p)
{
    return cd_9ac0(p + *(int *)(*(char **)p - 20));
}

int th_0810db40(char *p) __asm__("FUN_0810db40");
int th_0810db40(char *p)
{
    return cd_9ac0(p - 20);
}

int th_0810db60(char *p) __asm__("FUN_0810db60");
int th_0810db60(char *p)
{
    return cd_9ac0(p - 16);
}

int th_0810db80(char *p) __asm__("FUN_0810db80");
int th_0810db80(char *p)
{
    return cd_9ac0(p - 12);
}

int th_0810dba0(char *p) __asm__("FUN_0810dba0");
int th_0810dba0(char *p)
{
    return cd_9ac0(p - 4);
}

int th_0810dbc0(char *p) __asm__("FUN_0810dbc0");
int th_0810dbc0(char *p)
{
    return cd_d3c0(p - 12);
}

int th_0810dbe0(char *p) __asm__("FUN_0810dbe0");
int th_0810dbe0(char *p)
{
    return cd_d440(p - 12);
}

int th_0810dc00(char *p) __asm__("FUN_0810dc00");
int th_0810dc00(char *p)
{
    return cd_d480(p - 12);
}

int th_0810dc20(char *p) __asm__("FUN_0810dc20");
int th_0810dc20(char *p)
{
    return cd_d4c0(p - 16);
}

int th_0810dc40(char *p) __asm__("FUN_0810dc40");
int th_0810dc40(char *p)
{
    return cd_d4e0(p - 16);
}

int th_0810dc60(char *p) __asm__("FUN_0810dc60");
int th_0810dc60(char *p)
{
    return cd_d6e0(p - 16);
}

int th_0810dc80(char *p) __asm__("FUN_0810dc80");
int th_0810dc80(char *p)
{
    return cd_d700(p - 16);
}

int th_0810dca0(char *p) __asm__("FUN_0810dca0");
int th_0810dca0(char *p)
{
    return cd_d740(p - 16);
}

int th_0810dcc0(char *p) __asm__("FUN_0810dcc0");
int th_0810dcc0(char *p)
{
    return cd_d780(p - 20);
}

typedef std::vector<long long> LV;
struct llvec2 : LV {
    llvec2 &assign(const llvec2 &x) __asm__("FUN_0810dce0");
};

long long *llvec2_alloc_copy(llvec2 *v, unsigned n, LV::const_iterator first, LV::const_iterator last) __asm__("FUN_0810dec0");

llvec2 &llvec2::assign(const llvec2 &__x)
{
    if (&__x != this) {
        const size_type __xlen = __x.size();
        if (__xlen > capacity()) {
            pointer __tmp = llvec2_alloc_copy(this, __xlen, __x.begin(), __x.end());
            std::_Destroy(_M_start, _M_finish);
            _M_deallocate(_M_start, _M_end_of_storage - _M_start);
            _M_start = __tmp;
            _M_end_of_storage = _M_start + __xlen;
        } else if (size() >= __xlen) {
            iterator __i(std::copy(__x.begin(), __x.end(), begin()));
            std::_Destroy(__i, end());
        } else {
            std::copy(__x.begin(), __x.begin() + size(), _M_start);
            std::uninitialized_copy(__x.begin() + size(), __x.end(), _M_finish);
        }
        _M_finish = _M_start + __xlen;
    }
    return *this;
}

void handle_dtor(void **p) __asm__("FUN_0810dde0");
void handle_dtor(void **p)
{
    *p = (void *)0x082a689c;
}

void handle_ddtor(void **p) __asm__("FUN_0810de00");
void handle_ddtor(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}

struct IVB {
    int *_M_start;
    int *_M_finish;
    int *_M_end_of_storage;
};

void ivb_dtor(IVB *v) __asm__("FUN_0810de20");
void ivb_dtor(IVB *v)
{
    std::__simple_alloc<int, std::__alloc>::deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
    __asm__ __volatile__("");
}

long long *ll_upper_bound(long long *first, long long *last, const long long &val) __asm__("FUN_0810de60");
long long *ll_upper_bound(long long *first, long long *last, const long long &val)
{
    int __len = std::distance(first, last);
    int __half;
    long long *__middle;

    while (__len > 0) {
        __half = __len >> 1;
        __middle = first;
        std::advance(__middle, __half);
        if (val < *__middle)
            __len = __half;
        else {
            first = __middle;
            ++first;
            __len = __len - __half - 1;
        }
    }
    return first;
}

long long *llvec2_alloc_copy(llvec2 *v, unsigned n, LV::const_iterator first, LV::const_iterator last)
{
    long long *result = std::__simple_alloc<long long, std::__alloc>::allocate(n);
    std::uninitialized_copy(first, last, result);
    return result;
}
