/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" void *memset(void *, int, unsigned) throw();
void *operator new(unsigned n);
void operator delete(void *p) throw();

struct CNvCrc {
    CNvCrc(int bits, unsigned poly, unsigned init, int a, int b, int c);
    char d[0x420];
};

struct INvTsHandler {
    virtual void h0();
    virtual void Release();
};

struct CNvTransportSectionFilter : INvTsHandler {
    CNvTransportSectionFilter(void *cb)
        : fill(0), f0(0), f1(0), f2(0), f3(0), f4(0), f5(0), f6(0), f7(0), f8(0), f9(0), cb(cb),
          crc(32, 0x4c11db7, 0xffffffff, 0, 0, 0)
    {
        memset(buf, 0, sizeof(buf));
    }
    virtual void key();
    unsigned char buf[0x1800];
    int fill;
    int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
    void *cb;
    CNvCrc crc;
};

struct TsProgram {
    int x0;
    int number;
    int x8;
};

struct TsProgList {
    TsProgram *b, *e, *c;
    unsigned size() const { return e - b; }
    TsProgram &operator[](unsigned i) throw() { TsProgram *p = b; return p[i]; }
};

struct CNvTransportParser {
    virtual void v0();
    virtual ~CNvTransportParser();
    virtual int Restart();
    virtual int Start();
    virtual int SetProgram(int number);
    void ResetPids() throw();
    int x4;
    INvTsHandler **m_pids;
    int m_pid0c;
    int m_pid10;
    int m_pid14;
    int m_pid18;
    int m_pid1c;
    char pad20[0x30 - 0x20];
    int m_pid30;
    char pad34[0x4c - 0x34];
    int x4c;
    char pad50[0x90 - 0x50];
    TsProgList m_progs;
    char pad9c[0xbc - 0x9c];
    int pids[8];
    int m_xdc;
    int m_program;
};

__asm__(".set _ZN6CNvCrcC1Eijjiii, FUN_0824b700\n"
        ".set _ZTV25CNvTransportSectionFilter, d_082b9e40\n"
        ".set _ZN18CNvTransportParser9ResetPidsEv, FUN_081a8400\n"
        ".global FUN_081a8040\n.set FUN_081a8040, _ZN18CNvTransportParser10SetProgramEi");

int CNvTransportParser::SetProgram(int number)
{
    unsigned i = 0;
    m_xdc = 0;
    for (; i < m_progs.size(); i++)
        if (m_progs[i].number == number)
            break;
    if (m_program != m_progs[i].number) {
        m_program = m_progs[i].number;
        m_xdc = 0;
        for (unsigned j = 0; j < 0x2000; j++) {
            INvTsHandler *p = m_pids[j];
            if (p)
                p->Release();
            m_pids[j] = 0;
        }
        m_pid1c = 0x1fff;
        m_pid0c = 0x1fff;
        m_pid10 = 0x1fff;
        m_pid14 = 0x1fff;
        m_pid30 = 0x1fff;
        m_pid18 = 0x1fff;
        x4c = 1;
        ResetPids();
        memset(m_pids, 0, 0x8000);
        m_pids[0] = new CNvTransportSectionFilter(this);
        m_pids[0x1ffb] = new CNvTransportSectionFilter(this);
        m_pids[2] = new CNvTransportSectionFilter(this);
        return 0;
    }
    return 0;
}
