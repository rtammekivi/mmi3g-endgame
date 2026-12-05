/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c memcmp=0x08045828 memset=0x08045954 strchr=0x08045d50 strncpy=0x0804575c __movstr_i4_odd=0x0804527c _ZNSsC1EPKcRKSaIcE=0x08045a74 _ZNSsC1ERKSs=0x080451c8 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fq_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fq_gthr_##x()
#include <bits/c++config.h>
#include <bits/gthr.h>
#define __gthread_mutex_unlock fq_mutex_unlock
inline int fq_mutex_unlock(__gthread_mutex_t *mutex) __asm__("FUN_08197ca0");
inline int fq_mutex_unlock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_unlock (mutex);
  else
    return 0;
}
#include <map>
#include <string>
#include <string.h>

struct ud_ext {
    int x0;
    int x4;
    int x8;
    unsigned start;
    unsigned size;
    unsigned lba;
    unsigned x18;
    unsigned off;
};

struct ud_node {
    char name[0xfc];
    ud_ext ext;
};

typedef std::map<std::string, ud_node> fq_map;
typedef std::pair<const std::string, ud_node> fq_pair;
typedef std::_Rb_tree<std::string, fq_pair, std::_Select1st<fq_pair>, std::less<std::string>, std::allocator<fq_pair> > fq_tree;
template<> fq_tree::iterator fq_tree::find(const std::string &k);
template<> fq_tree::iterator fq_tree::lower_bound(const std::string &k);
template<> fq_tree::iterator fq_tree::insert_unique(iterator pos, const fq_pair &v);
__asm__(".set _ZNSt8_Rb_treeISsSt4pairIKSs7ud_nodeESt10_Select1stIS3_ESt4lessISsESaIS3_EE4findERS1_, FUN_08197f40");
__asm__(".set _ZNSt8_Rb_treeISsSt4pairIKSs7ud_nodeESt10_Select1stIS3_ESt4lessISsESaIS3_EE11lower_boundERS1_, FUN_08198060");
__asm__(".set _ZNSt8_Rb_treeISsSt4pairIKSs7ud_nodeESt10_Select1stIS3_ESt4lessISsESaIS3_EE13insert_uniqueESt17_Rb_tree_iteratorIS3_RS3_PS3_ERKS3_, FUN_08198100");

struct CNvUdf {
    void *vt;
    char d[72];
    int Find(ud_node *d, const char *name, ud_node *o);
};
__asm__(".set _ZN6CNvUdf4FindEP7ud_nodePKcS1_, FUN_08180140");

struct FqFile {
    virtual int m0();
    int x4;
    void *dev;
    std::string name;
    int x10;
    void *sink;
    int x18;
    int open;
    unsigned start;
    int x24;
    unsigned long long pos;
    fq_map cache;
    CNvUdf udf;
    ud_node root;
    int Locate(const char *name, unsigned *lba, unsigned *size) __asm__("FUN_08197380");
};

int FqFile::Locate(const char *path, unsigned *lba, unsigned *size)
{
    fq_map::iterator it = cache.find(path);
    if (it != cache.end()) {
        *lba = it->second.ext.lba + it->second.ext.start;
        *size = it->second.ext.size;
        return 1;
    }
    ud_node cur = root;
    ud_node next;
    char part[260];
    const char *p = path;
    const char *q;
    while ((q = strchr(p, '/')) != 0) {
        int n = q - p;
        strncpy(part, p, n);
        part[n] = 0;
        if (udf.Find(&cur, part, &next))
            return 0;
        p = q + 1;
        cur = next;
    }
    if (udf.Find(&cur, p, &next))
        return 0;
    *lba = next.ext.lba + next.ext.start;
    *size = next.ext.size;
    cache[path] = next;
    return 1;
}
