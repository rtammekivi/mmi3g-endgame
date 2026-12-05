/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZN27CNvNetDirectoryBasicCommand9SerializeEP9INvBuffer=0x08276560 _ZN31CNvNetDirectoryFileInfoResponse11DeserializeEPv=0x08278340 FUN_0822af00=0x0822af00 */
#include <pthread.h>
#pragma weak pthread_create
static inline int cr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cr_gthr_##x()
#include <bits/c++config.h>
#include <bits/gthr.h>
#define __gthread_mutex_lock cr_mutex_lock
#define __gthread_mutex_unlock cr_mutex_unlock
inline int cr_mutex_lock(__gthread_mutex_t *mutex) __asm__("FUN_08244960");
inline int cr_mutex_lock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_lock (mutex);
  else
    return 0;
}
inline int cr_mutex_unlock(__gthread_mutex_t *mutex) __asm__("FUN_082449a0");
inline int cr_mutex_unlock(__gthread_mutex_t *mutex)
{
  if (__gthread_active_p ())
    return pthread_mutex_unlock (mutex);
  else
    return 0;
}
#define CR_GTHR
#include "../nv_conn_req.h"

struct CNvUnicode {
    std::string s;
    CNvUnicode() {}
};

struct cr_rser : cr_sub {
    ~cr_rser();
};
struct NvFileInfo {
    CNvUnicode name;
    CNvUnicode date;
    unsigned mtime[2];
    unsigned size[2];
    NvFileInfo() { mtime[0] = 0; mtime[1] = 0; size[0] = 0; size[1] = 0; }
};

struct CNvSpecialFolders {
    static int PrependServerAddressToPath(CNvUnicode &path, const unsigned &server) __asm__("FUN_08271740");
};

struct INvNetDirectoryPacket {
    virtual int Serialize(void *b) = 0;
    virtual int Deserialize(void *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectoryFileInfoResponse : INvNetDirectoryPacket {
    int result;
    NvFileInfo info;
    cr_rser ser;
    CNvNetDirectoryFileInfoResponse() {}
    virtual void key();
    int Serialize(void *b);
    int Deserialize(void *b);
    int GetType();
};

extern char cr_req_info_vt[] __asm__("d_082c17c4");
int cr_resolve_u(const CNvUnicode &name, std::string &s, unsigned *id) __asm__("FUN_08270ec0");
int cr_local_info(const CNvUnicode &n, NvFileInfo &info) __asm__("FUN_0822af00");
int cr_req_info(cr_link *l, const CNvUnicode &n, NvFileInfo &info) __asm__("FUN_08239080");
int cr_req_info(cr_link *const l, const CNvUnicode &n, NvFileInfo &info)
{
    std::string s;
    unsigned id = 0;
    cr_resolve_u(n, s, &id);
    if (id == 0)
        return cr_local_info(n, info);
    int r = cr_link_open(l, id);
    if (__builtin_expect(r < 0, 1))
        return r;
    {
        cr_req<cr_req_info_vt> q;
        CNvNetDirectoryFileInfoResponse v;
        q.str = s;
        q.put(l->buf);
        r = cr_link_call(l, id);
        if (__builtin_expect(r < 0, 1))
            return r;
        v.Deserialize(l->buf);
        CNvSpecialFolders::PrependServerAddressToPath(v.info.name, id);
        info.name = v.info.name;
        info.date = v.info.date;
        info.mtime[0] = v.info.mtime[0];
        info.mtime[1] = v.info.mtime[1];
        info.size[0] = v.info.size[0];
        info.size[1] = v.info.size[1];
        return v.result;
    }
}

CR_SETS
__asm__(".set _ZNSaIcED1Ev, FUN_08063a36\n"
        ".set _ZN7cr_rserD1Ev, FUN_0817e680\n"
        ".set _ZTV31CNvNetDirectoryFileInfoResponse, 0x082c17a8 - 8\n"
        ".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");
