#pragma interface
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

struct NvFs;
NvFs *nv_fs_get(void) __asm__("FUN_08170040");

namespace INvFile {
struct IHandle : INvRefCount {
    virtual int h0() = 0;
    virtual int h1() = 0;
    virtual int h2() = 0;
    virtual int h3() = 0;
    virtual int h4() = 0;
    virtual int h5() = 0;
    virtual int h6() = 0;
    virtual int h7() = 0;
    virtual int h8() = 0;
    virtual int h9() = 0;
    virtual int h10() = 0;
    virtual int h11() = 0;
    virtual int h12() = 0;
    virtual int h13() = 0;
    virtual int h14() = 0;
    virtual int h15() = 0;
    virtual int h16() = 0;
    virtual int h17() = 0;
    virtual int h18() = 0;
    virtual int h19() = 0;
    virtual int h20() = 0;
    virtual int h21() = 0;
    virtual int h22() = 0;
    virtual int h23() = 0;
    virtual int h24() = 0;
    virtual int h25() = 0;
    virtual int h26() = 0;
    virtual int h27() = 0;
    virtual int h28() = 0;
    virtual int h29() = 0;
    virtual int h30() = 0;
};
}

struct CNvFileHandleCommon : virtual INvFile::IHandle, virtual INvRefCountImpl {
    CNvFileHandleCommon(const char *path);
    int AddRef();
    int Release();
    ~CNvFileHandleCommon();
    int h0();
    int h1();
    int h2();
    int h3();
    int h4();
    int h5();
    int h6();
    int h7();
    int h8();
    int h9();
    int h10();
    int h11();
    int h12();
    int h13();
    int h14();
    int h15();
    int h16();
    int h17();
    int h18();
    int h19();
    int h20();
    int h21();
    int h22();
    int h23();
    int h24();
    int h25();
    int h26();
    int h27();
    int h28();
    int h29();
    int h30();
    virtual int c0();
    virtual int c1();
    virtual int c2();
    char *m_path;
    int m_swap;
    int m_host;
    int m_order;
    NvFs *m_fs;
};

struct FILE;

struct CNvFileHandleLinux : CNvFileHandleCommon {
    CNvFileHandleLinux(const char *path, FILE *fp, int sync);
    int AddRef();
    int Release();
    ~CNvFileHandleLinux();
    int m_open;
    FILE *m_fp;
    int m_sync;
    int m_x36;
};

struct CNvFileBuf {
    CNvFileBuf(unsigned n);
    ~CNvFileBuf();
    int d[4];
};

struct CNvFileHandleQnx : CNvFileHandleCommon {
    CNvFileHandleQnx(const char *path, int fd);
    int AddRef();
    int Release();
    ~CNvFileHandleQnx();
    int m_fd;
    CNvFileBuf m_buf;
    long long m_pos;
    long long m_size;
};
