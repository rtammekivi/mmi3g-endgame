#include <pthread.h>
#pragma weak pthread_create
static inline int nv_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nv_gthr_##x()
#include <string>
#include <vector>

typedef std::vector<std::string> VS;
__asm__(".set _ZNSt6vectorISsSaISsEE5eraseEN9__gnu_cxx17__normal_iteratorIPSsS1_EES5_, FUN_080bdca0");
template<> VS::iterator VS::erase(VS::iterator first, VS::iterator last);

struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct nv_ent {
    std::string name;
    VS v;
    int val;
    long used;
    int x24;
};

struct T20;

struct nv_tab {
    int x0;
    int count;
    nv_ent ent[32];
    char pad[20];
    char lock[16];
    int Free(int i);
    int Alloc(const char *name, int *out);
    int Set(int i, int k, const char *str);
    int Resize(int i, int n);
    int List(std::vector<T20> *out);
};
