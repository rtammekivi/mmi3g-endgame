/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN16CNvFileHandleNetC2Ej=d_0837eddc,_ZN16CNvFileHandleNetC1Ej=d_0837edf8 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZN19CNvFileHandleCommonD2Ev=0x08172ea0 _ZN6hb_bufD1Ev=0x08249f80 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZN19CNvFileHandleCommonC2EPKc=0x08172b40 _Znwj=0x08045c60 _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs20_S_empty_rep_storageE=0x083805e8 */
extern const char nv_rc_expr[] __asm__("s_082bf370");
extern const char nv_rc_fmt[] __asm__("s_082bf394");
extern const char nv_rc_file[] __asm__("s_082bf3b4");
#define INvSerializer nd_old_iser
#define CNvBinarySerializer nd_old_ser
#include "nv_netdir_packets.h"
#undef INvSerializer
#undef CNvBinarySerializer
class INvSerializer {
public:
    virtual ~INvSerializer() {}
    virtual int PutU32(unsigned v, unsigned char *p) = 0;
};
class CNvBinarySerializer : public virtual INvSerializer {
public:
    virtual int PutU32(unsigned v, unsigned char *p);
};
#include "nv_file_handle.h"
#include "nv_file_handle_net.h"

struct hv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};
extern hv_trace hv_trace_obj __asm__("d_083807ac");
extern char hv_trace_guard __asm__("d_0838079c");
void hv_trace_print(hv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void hv_trace_tcf(void) __asm__("FUN_0824ae00");
extern const char fh_s_cache[] __asm__("s_082bf3d8");

static inline hv_trace *hv_trace_get(void)
{
    if (hv_trace_guard == 0) {
        hv_trace *t = &hv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = new char[0x2000];
        hv_trace_guard = 1;
        atexit(hv_trace_tcf);
    }
    return &hv_trace_obj;
}

int fh_cache_get(unsigned short key, int arg, nv_fh_cache **out) __asm__("FUN_08274f00");

__asm__(".set _ZTV11INvRefCount, 0x082a6894\n"
        ".set _ZTVN7INvFile7IHandleE, 0x082b6b30\n"
        ".set _ZTV16CNvFileHandleNet, 0x082bf05c\n"
        ".set _ZTT16CNvFileHandleNet, 0x082bf1c4\n"
        ".set _ZN9nv_fh_msgC1EjPv, FUN_0817eb60\n"
        ".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 20\n"
        ".global FUN_08246240\n.set FUN_08246240, _ZN16CNvFileHandleNetC2Ej\n"
        ".global FUN_08246640\n.set FUN_08246640, _ZN16CNvFileHandleNetC1Ej");

CNvFileHandleNet::CNvFileHandleNet(unsigned n)
    : CNvFileHandleCommon(0), m_dev(0), m_buf(n), m_pos(0), m_size(0), m_x40(1), m_n(n), m_x48(1), m_x4c(0)
{
    m_msg = new nv_fh_msg(0x400, 0);
    if (__builtin_expect(fh_cache_get(0x9c41, 3000, &m_cache) < 0, 1))
        hv_trace_print(hv_trace_get(), 1, fh_s_cache);
}
