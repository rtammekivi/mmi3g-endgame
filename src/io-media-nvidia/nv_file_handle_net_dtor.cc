/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN16CNvFileHandleNetD2Ev=d_0837ee15,_ZN16CNvFileHandleNetD1Ev=d_0837ee27,_ZN16CNvFileHandleNetD0Ev=d_0837ee39 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZN19CNvFileHandleCommonD2Ev=0x08172ea0 _ZN6hb_bufD1Ev=0x08249f80 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
extern const char nv_rc_expr[] __asm__("s_082bf370");
extern const char nv_rc_fmt[] __asm__("s_082bf394");
extern const char nv_rc_file[] __asm__("s_082bf3b4");
#include "nv_netdir_packets.h"
#include "nv_file_handle.h"

struct hb_buf {
    int d[4];
    ~hb_buf();
};

struct nv_fh_msg {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct nv_fh_cache {
    virtual void v0();
    virtual void v1(void *dev);
};

struct CNvFileHandleNet : CNvFileHandleCommon {
    int AddRef();
    int Release();
    CNvFileHandleNet(const char *path);
    ~CNvFileHandleNet();
    int Close() __asm__("FUN_08249ca0");
    virtual int n0();
    virtual int n1();
    virtual int n2();
    nv_fh_msg *m_msg;
    void *m_dev;
    hb_buf m_buf;
    int m_x30[8];
    CNvBinarySerializer m_ser;
    int m_arg;
    std::string m_host;
    int m_x5c[2];
    nv_fh_cache *m_cache;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894\n"
        ".set _ZTV16CNvFileHandleNet, 0x082bf05c\n"
        ".set _ZTT16CNvFileHandleNet, 0x082bf1c4\n"
        ".global FUN_08246aa0\n.set FUN_08246aa0, _ZN16CNvFileHandleNetD2Ev\n"
        ".global FUN_08246de0\n.set FUN_08246de0, _ZN16CNvFileHandleNetD1Ev\n"
        ".global FUN_082471e0\n.set FUN_082471e0, _ZN16CNvFileHandleNetD0Ev");

CNvFileHandleNet::~CNvFileHandleNet()
{
    Close();
    if (m_dev)
        m_cache->v1(m_dev);
    if (m_msg)
        m_msg->v5();
}
