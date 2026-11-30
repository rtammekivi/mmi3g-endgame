/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdlPv=0x08045420 srand=0x0804596c pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

extern const char nv_assert_init[] __asm__("s_082b5318");
extern const char nv_assert_destroy[] __asm__("s_082b5398");
extern const char nv_assert_fmt[] __asm__("s_082b534c");
extern const char nv_assert_file[] __asm__("s_082b536c");

#define NV_ASSERT(c, s, l) ((c) || (fprintf(stderr, nv_assert_fmt, nv_assert_file, l, s) && --*(volatile int *)0))

struct NvThreadInfo;

unsigned long long nv_get_ms(void) __asm__("FUN_08164680");

struct INvThreading {
    virtual int v0() = 0;
    virtual int v1() = 0;
    virtual int v2() = 0;
    virtual int v3() = 0;
    virtual int v4() = 0;
    virtual int v5() = 0;
    virtual int v6() = 0;
    virtual int v7() = 0;
    virtual int v8() = 0;
    virtual int v9() = 0;
    virtual int v10() = 0;
    virtual int v11() = 0;
    virtual int v12() = 0;
    virtual int v13() = 0;
    virtual int v14() = 0;
    virtual int v15() = 0;
    virtual int v16() = 0;
    virtual int v17() = 0;
    virtual int v18() = 0;
    virtual int v19() = 0;
    virtual int v20() = 0;
    virtual int v21() = 0;
    virtual int v22() = 0;
    virtual ~INvThreading() {}
};

struct CNvThreadingQnx : INvThreading {
    CNvThreadingQnx();
    int v0();
    int v1();
    int v2();
    int v3();
    int v4();
    int v5();
    int v6();
    int v7();
    int v8();
    int v9();
    int v10();
    int v11();
    int v12();
    int v13();
    int v14();
    int v15();
    int v16();
    int v17();
    int v18();
    int v19();
    int v20();
    int v21();
    int v22();
    ~CNvThreadingQnx();
    pthread_mutex_t mutex;
    std::map<int, NvThreadInfo *> threads;
    int seed;
};

__asm__(".set _ZNSt8_Rb_treeIiSt4pairIKiP12NvThreadInfoESt10_Select1stIS4_ESt4lessIiESaIS4_EE8_M_eraseEPSt13_Rb_tree_nodeIS4_E, FUN_08164860");
__asm__(".set _ZTV12INvThreading, 0x082b5458");
__asm__(".set _ZTV15CNvThreadingQnx, 0x082b53c8");
__asm__(".global FUN_08163120\n.set FUN_08163120, _ZN15CNvThreadingQnxC1Ev");
__asm__(".global FUN_08163300\n.set FUN_08163300, _ZN15CNvThreadingQnxD2Ev");
__asm__(".global FUN_081634e0\n.set FUN_081634e0, _ZN15CNvThreadingQnxD1Ev");
__asm__(".global FUN_081636c0\n.set FUN_081636c0, _ZN15CNvThreadingQnxD0Ev");

CNvThreadingQnx::CNvThreadingQnx()
{
    seed = nv_get_ms();
    srand(seed);
    NV_ASSERT(pthread_mutex_init(&mutex, 0) == 0, nv_assert_init, 49);
}

CNvThreadingQnx::~CNvThreadingQnx()
{
    NV_ASSERT(pthread_mutex_destroy(&mutex) == 0, nv_assert_destroy, 54);
}
