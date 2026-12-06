#ifndef CR_GTHR
#include <pthread.h>
#pragma weak pthread_create
static inline int cr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cr_gthr_##x()
#endif
#include <string>

extern char cr_iface_vt[] __asm__("d_082bef5c");
extern char cr_sub_vt[] __asm__("d_082b5f44");
extern char cr_base_vt[] __asm__("d_082c1930");

struct cr_link {
    void *vt;
    int x4;
    void *buf;
};

int cr_link_open(cr_link *l, int arg) __asm__("FUN_08232fa0");
int cr_link_call(cr_link *l, int arg) __asm__("FUN_08232c20");
int cr_resolve(const char *name, std::string &s, int *id) __asm__("FUN_08270ec0");

struct cr_sub {
    void *vt;
    cr_sub() throw();
    ~cr_sub() { vt = cr_sub_vt; }
};

struct CNvNetDirectoryGenericResponse {
    int a;
    int b;
    int c;
    CNvNetDirectoryGenericResponse();
    ~CNvNetDirectoryGenericResponse();
    int get(void *buf) __asm__("_ZN30CNvNetDirectoryGenericResponse11DeserializeEP9INvBuffer");
};

struct cr_iface {
    union { void *vt; };
    cr_iface(void *v) : vt(v) {}
    ~cr_iface() { *(void **)this = cr_iface_vt; }
};

struct cr_base : cr_iface {
    std::string str;
    cr_sub sub;
    cr_base() : cr_iface(cr_base_vt) {}
    int put(void *buf) __asm__("_ZN27CNvNetDirectoryBasicCommand9SerializeEP9INvBuffer");
    ~cr_base() { vt = cr_base_vt; }
};

struct CNvNetDirectoryBoolResponse : cr_iface {
    union { int x; };
    int y;
    cr_sub sub;
    CNvNetDirectoryBoolResponse();
    int get(void *buf) __asm__("_ZN27CNvNetDirectoryBoolResponse11DeserializeEP9INvBuffer");
};

template <char *VT>
struct cr_req : cr_base {
    cr_req() { vt = VT; }
};

#define CR_BODY(vt, local)                     \
    {                                          \
        std::string s;                         \
        int id = 0;                            \
        cr_resolve(n, s, &id);                 \
        if (id == 0)                           \
            return local;                      \
        int r = cr_link_open(l, id);           \
        if (__builtin_expect(r < 0, 1))        \
            return r;                          \
        {                                      \
            cr_req<vt> q;                      \
            CNvNetDirectoryGenericResponse v;                          \
            q.str = s;                         \
            q.put(l->buf);                     \
            r = cr_link_call(l, id);           \
            if (__builtin_expect(r < 0, 1))    \
                return r;                      \
            v.get(l->buf);                     \
            return v.b;                        \
        }                                      \
    }

#define CR_BODY_OUT(vt, local)                     \
    {                                          \
        std::string s;                         \
        int id = 0;                            \
        cr_resolve(n, s, &id);                 \
        if (id == 0)                           \
            return local;                      \
        int r = cr_link_open(l, id);           \
        if (__builtin_expect(r < 0, 1))        \
            return r;                          \
        {                                      \
            cr_req<vt> q;                      \
            CNvNetDirectoryBoolResponse v;                          \
            q.str = s;                         \
            q.put(l->buf);                     \
            r = cr_link_call(l, id);           \
            if (__builtin_expect(r < 0, 1))    \
                return r;                      \
            v.get(l->buf);                     \
            a = v.x;                           \
            return v.y;                        \
        }                                      \
    }

#define CR_SETS                                                     \
    __asm__(".set _ZNSs20_S_empty_rep_storageE, d_083807e8\n"       \
            ".set _ZNSs4_Rep10_M_destroyERKSaIcE, FUN_08063618\n"   \
            ".set _ZN6cr_subC1Ev, FUN_08245f40\n"                   \
            ".set _ZNSs6assignERKSs, FUN_080ba480");
