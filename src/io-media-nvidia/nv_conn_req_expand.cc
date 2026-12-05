/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZN32CNvNetDirectoryExpandPathRequest9SerializeEP9INvBuffer=0x082788c0 _ZN33CNvNetDirectoryExpandPathResponse11DeserializeEP9INvBuffer=0x08278ae0 FUN_0822c6c0=0x0822c6c0 */
#include <pthread.h>
#pragma weak pthread_create
#include <bits/c++config.h>
#define __gthread_active_p cr_gthread_active_p
#include <bits/gthr.h>
#undef __gthread_active_p
static inline int __gthread_active_p(void)
{
  void *const __gthread_active_ptr = (void *) &pthread_create;
  return __gthread_active_ptr != 0;
}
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
#include "nv_conn_req.h"

class INvSerializer {
public:
    virtual ~INvSerializer() {}
    virtual int PutU32(unsigned v, unsigned char *p) = 0;
};

class CNvBinarySerializer : public virtual INvSerializer {
public:
    CNvBinarySerializer() throw();
    virtual int PutU32(unsigned v, unsigned char *p);
};

struct CNvUnicode {
    std::string s;
    CNvUnicode() {}
};

struct CNvSpecialFolders {
    static int PrependServerAddressToPath(CNvUnicode &path, const unsigned &server) __asm__("FUN_08271740");
};

struct INvBuffer;

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectoryExpandPathRequest : INvNetDirectoryPacket {
    CNvUnicode path;
    CNvUnicode base;
    CNvBinarySerializer ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryExpandPathResponse : INvNetDirectoryPacket {
    int result;
    CNvUnicode path;
    CNvBinarySerializer ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int cr_resolve_u(const CNvUnicode &name, CNvUnicode &s, unsigned *id) __asm__("FUN_08270ec0");
int cr_local_expand(const CNvUnicode &n, CNvUnicode &path) __asm__("FUN_0822c6c0");
int cr_req_expand(cr_link *l, const CNvUnicode &n, CNvUnicode &path) __asm__("FUN_0823e500");
int cr_req_expand(cr_link *const l, const CNvUnicode &n, CNvUnicode &path)
{
    CNvUnicode s;
    unsigned id = 0;
    cr_resolve_u(n, s, &id);
    if (id == 0)
        return cr_local_expand(n, path);
    int r = cr_link_open(l, id);
    if (__builtin_expect(r < 0, 1))
        return r;
    {
        CNvNetDirectoryExpandPathRequest q;
        CNvNetDirectoryExpandPathResponse v;
        q.path.s = s.s;
        q.base.s = path.s;
        q.Serialize((INvBuffer *)l->buf);
        r = cr_link_call(l, id);
        if (__builtin_expect(r < 0, 1))
            return r;
        v.Deserialize((INvBuffer *)l->buf);
        path.s = v.path.s;
        CNvSpecialFolders::PrependServerAddressToPath(path, id);
        return v.result;
    }
}

CR_SETS
__asm__(".set _ZNSaIcED1Ev, FUN_08063a36\n"
        ".set _ZN19CNvBinarySerializerC1Ev, FUN_08245f40\n"
        ".set _ZN19CNvBinarySerializerD1Ev, FUN_0817e680\n"
        ".set _ZTV13INvSerializer, 0x082b5f44 - 8\n"
        ".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8\n"
        ".set _ZTV32CNvNetDirectoryExpandPathRequest, 0x082c16ac - 8\n"
        ".set _ZTV33CNvNetDirectoryExpandPathResponse, 0x082c1690 - 8");
