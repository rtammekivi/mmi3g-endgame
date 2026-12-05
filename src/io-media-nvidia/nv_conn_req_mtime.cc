/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=FUN_0823b4c0=d_0837eaf8 -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZN42CNvNetDirectoryFileModificationTimeRequest9SerializeEP9INvBuffer=0x082785e0 FUN_0822b880=0x0822b880 _ZN30CNvNetDirectoryGenericResponseC2Ev=0x082766c0 _ZN30CNvNetDirectoryGenericResponseD2Ev=0x08276700 _ZN30CNvNetDirectoryGenericResponse11DeserializeEP9INvBuffer=0x082767e0 */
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

struct NvFileInfo {
    CNvUnicode name;
    CNvUnicode date;
    unsigned w[4];
    NvFileInfo() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
};

struct NvNetFileInfo {
    CNvUnicode name;
    CNvUnicode date;
    unsigned long w[4];
    NvNetFileInfo() { w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; }
};

struct INvBuffer;

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct nd_generic : INvNetDirectoryPacket {
    int result;
    CNvBinarySerializer ser;
    nd_generic();
    virtual ~nd_generic();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryFileModificationTimeRequest : INvNetDirectoryPacket {
    NvNetFileInfo info;
    CNvUnicode path;
    CNvBinarySerializer ser;
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryFileModificationTimeResponse : nd_generic {
    int GetType();
};

int cr_resolve_u(const CNvUnicode &name, CNvUnicode &s, unsigned *id) __asm__("FUN_08270ec0");
int cr_local_mtime(const CNvUnicode &n, const NvFileInfo &info) __asm__("FUN_0822b880");
int cr_req_mtime(cr_link *l, const CNvUnicode &n, const NvFileInfo &info) __asm__("FUN_0823b4c0");
int cr_req_mtime(cr_link *const l, const CNvUnicode &n, const NvFileInfo &info)
{
    CNvUnicode s;
    unsigned id = 0;
    cr_resolve_u(n, s, &id);
    if (id == 0)
        return cr_local_mtime(n, info);
    int r = cr_link_open(l, id);
    if (__builtin_expect(r < 0, 1))
        return r;
    {
        CNvNetDirectoryFileModificationTimeRequest q;
        CNvNetDirectoryFileModificationTimeResponse v;
        NvNetFileInfo &qi = q.info;
        qi.name = info.name;
        qi.date = info.date;
        qi.w[0] = info.w[0];
        qi.w[1] = info.w[1];
        qi.w[2] = info.w[2];
        qi.w[3] = info.w[3];
        unsigned id2;
        cr_resolve_u(info.name, q.info.name, &id2);
        q.path = s;
        q.Serialize((INvBuffer *)l->buf);
        r = cr_link_call(l, id);
        if (__builtin_expect(r < 0, 1))
            return r;
        v.Deserialize((INvBuffer *)l->buf);
        return v.result;
    }
}

CR_SETS
__asm__(".set _ZNSaIcED1Ev, FUN_08063a36\n"
        ".set _ZN19CNvBinarySerializerC1Ev, FUN_08245f40\n"
        ".set _ZN19CNvBinarySerializerD1Ev, FUN_0817e680\n"
        ".set _ZN13NvNetFileInfoD1Ev, FUN_08245c40\n"
        ".set _ZN10nd_genericC2Ev, _ZN30CNvNetDirectoryGenericResponseC2Ev\n"
        ".set _ZN10nd_genericD2Ev, _ZN30CNvNetDirectoryGenericResponseD2Ev\n"
        ".set _ZN10nd_generic11DeserializeEP9INvBuffer, _ZN30CNvNetDirectoryGenericResponse11DeserializeEP9INvBuffer\n"
        ".set _ZTV13INvSerializer, 0x082b5f44 - 8\n"
        ".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8\n"
        ".set _ZTV42CNvNetDirectoryFileModificationTimeRequest, 0x082c1754 - 8\n"
        ".set _ZTV43CNvNetDirectoryFileModificationTimeResponse, 0x082c1738 - 8");
