/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082b65a4");
extern const char nv_rc_fmt[] __asm__("s_082b65c8");
extern const char nv_rc_file[] __asm__("s_082b65e8");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
    int AddRef();
    int Release();
};

struct INvSocket : virtual INvRefCount {
    virtual int Close() = 0;
    virtual int s2() = 0;
    virtual int s3() = 0;
    virtual int s4() = 0;
    virtual int s5() = 0;
    virtual int s6() = 0;
    virtual int s7() = 0;
    virtual int s8() = 0;
    virtual int s9() = 0;
    virtual int s10() = 0;
    virtual int s11() = 0;
    virtual int s12() = 0;
    virtual int s13() = 0;
    virtual int s14() = 0;
    virtual int s15() = 0;
    virtual int s16() = 0;
    virtual int s17() = 0;
    virtual int s18() = 0;
    virtual int s19() = 0;
    virtual int s20() = 0;
    virtual int s21() = 0;
    virtual int s22() = 0;
    virtual int s23() = 0;
    virtual int s24() = 0;
    virtual int s25() = 0;
    virtual int s26() = 0;
    virtual int s27() = 0;
    virtual int s28() = 0;
    virtual int s29() = 0;
    virtual int s30() = 0;
    virtual int s31() = 0;
    virtual int s32() = 0;
    virtual int s33() = 0;
    virtual int s34() = 0;
    virtual int s35() = 0;
    virtual int s36() = 0;
    virtual int s37() = 0;
    virtual int s38() = 0;
    virtual int s39() = 0;
    virtual int s40() = 0;
    virtual int s41() = 0;
    virtual int s42() = 0;
    virtual int s43() = 0;
    virtual int s44() = 0;
    virtual int s45() = 0;
    virtual int s46() = 0;
    virtual int s47() = 0;
    virtual int s48() = 0;
    virtual int s49() = 0;
    virtual int s50() = 0;
    virtual int s51() = 0;
    virtual int s52() = 0;
    virtual int s53() = 0;
    virtual int s54() = 0;
    virtual int s55() = 0;
};

struct CNvSocket : virtual INvSocket, INvRefCountImpl {
    CNvSocket();
    int AddRef();
    int Release();
    ~CNvSocket();
    int Close();
    int s2();
    int s3();
    int s4();
    int s5();
    int s6();
    int s7();
    int s8();
    int s9();
    int s10();
    int s11();
    int s12();
    int s13();
    int s14();
    int s15();
    int s16();
    int s17();
    int s18();
    int s19();
    int s20();
    int s21();
    int s22();
    int s23();
    int s24();
    int s25();
    int s26();
    int s27();
    int s28();
    int s29();
    int s30();
    int s31();
    int s32();
    int s33();
    int s34();
    int s35();
    int s36();
    int s37();
    int s38();
    int s39();
    int s40();
    int s41();
    int s42();
    int s43();
    int s44();
    int s45();
    int s46();
    int s47();
    int s48();
    int s49();
    int s50();
    int s51();
    int s52();
    int s53();
    int s54();
    int s55();
    int fd;
    int x[4];
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV9CNvSocket, 0x082b6074");
__asm__(".set _ZTT9CNvSocket, 0x082b635c");
__asm__(".global FUN_0816d8a0\n.set FUN_0816d8a0, _Z13nv_socket_newv");
__asm__(".global FUN_0816d9e0\n.set FUN_0816d9e0, _ZN9CNvSocketC1Ev");
__asm__(".global FUN_0816da40\n.set FUN_0816da40, _ZN9CNvSocketD2Ev");
__asm__(".global FUN_0816db40\n.set FUN_0816db40, _ZN9CNvSocketD1Ev");
__asm__(".global FUN_0816dc80\n.set FUN_0816dc80, _ZN9CNvSocketD0Ev");

INvSocket *nv_socket_new()
{
    return new CNvSocket;
}

CNvSocket::CNvSocket() : fd(-1)
{
}

CNvSocket::~CNvSocket()
{
}
