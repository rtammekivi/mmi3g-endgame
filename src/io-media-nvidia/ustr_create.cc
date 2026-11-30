/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 __cxa_call_unexpected=0x08045228 _ZSt20__throw_out_of_rangePKc=0x08045cf0 memcpy=0x0804524c _ZSt19__throw_logic_errorPKc=0x080458c4 _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE=0x083807e8 _ZSt20__throw_length_errorPKc=0x08045468 _ZNSaIcE8allocateEjPKv=0x080451e0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> ustr;
char *nv_char_alloc(std::allocator<char> *a, size_t n, const void *hint) __asm__("_ZNSaIcE8allocateEjPKv");
extern const char s_create[] __asm__("s_082a68e8");

template<>
ustr::_Rep *ustr::_Rep::_S_create(size_t capacity, const std::allocator<unsigned short> &alloc)
{
    if (capacity > _S_max_size)
        std::__throw_length_error(s_create);
    size_t size = (capacity + 1) * sizeof(unsigned short) + sizeof(_Rep);
    const size_t pagesize = 4096;
    const size_t subpagesize = 128;
    const size_t malloc_header_size = 4 * sizeof(void *);
    if ((size + malloc_header_size) > pagesize) {
        size_t extra = (pagesize - ((size + malloc_header_size) % pagesize)) % pagesize;
        capacity += extra / sizeof(unsigned short);
        size = (capacity + 1) * sizeof(unsigned short) + sizeof(_Rep);
    } else if (size > subpagesize) {
        size_t extra = (subpagesize - ((size + malloc_header_size) % subpagesize)) % subpagesize;
        capacity += extra / sizeof(unsigned short);
        size = (capacity + 1) * sizeof(unsigned short) + sizeof(_Rep);
    }
    _Raw_bytes_alloc ra(alloc);
    void *place = nv_char_alloc(&ra, size, 0);
    _Rep *p = new (place) _Rep;
    p->_M_capacity = capacity;
    p->_M_set_sharable();
    p->_M_length = 0;
    return p;
}

__asm__(".global FUN_080b0120\n.set FUN_080b0120, _ZNSbItSt11char_traitsItESaItEE4_Rep9_S_createEjRKS1_");
