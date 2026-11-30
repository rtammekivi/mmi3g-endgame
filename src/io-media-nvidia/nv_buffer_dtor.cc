/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: _ZdlPv=0x08045420 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400\n"
        ".set _ZTV13INvBaseObject, 0x082b820c\n"
        ".set _ZTV13CNvBaseObject, 0x082b81cc\n"
        ".set _ZTV9CNvBuffer, 0x082b8090\n"
        ".set _ZTT9CNvBuffer, 0x082b8104\n"
        ".global FUN_0817ed20\n.set FUN_0817ed20, _ZN9CNvBufferD2Ev\n"
        ".global FUN_0817ee60\n.set FUN_0817ee60, _ZN9CNvBufferD1Ev\n"
        ".global FUN_0817ef80\n.set FUN_0817ef80, _ZN9CNvBufferD0Ev\n"
        ".global FUN_0817f0c0\n.set FUN_0817f0c0, _ZN9CNvBuffer4Get4Ev\n"
        ".global FUN_0817f0e0\n.set FUN_0817f0e0, _ZN9CNvBuffer3BufEv\n"
        ".global FUN_0817f100\n.set FUN_0817f100, _ZN9CNvBuffer4DataEv\n"
        ".global FUN_0817f120\n.set FUN_0817f120, _ZN9CNvBuffer7GetDataEPPh\n"
        ".global FUN_0817f140\n.set FUN_0817f140, _ZN9CNvBuffer6GetBufEPPh\n"
        ".global FUN_0817f160\n.set FUN_0817f160, _ZN9CNvBuffer7SetSizeEj\n"
        ".global FUN_0817f180\n.set FUN_0817f180, _ZN9CNvBuffer7GetSizeEv\n"
        ".global FUN_0817f1a0\n.set FUN_0817f1a0, _ZN9CNvBuffer9SetOffsetEj\n"
        ".global FUN_0817f1c0\n.set FUN_0817f1c0, _ZN9CNvBuffer7GetFlagEv\n"
        ".global FUN_0817f1e0\n.set FUN_0817f1e0, _ZN9CNvBuffer7GetTimeEv\n"
        ".global FUN_0817f200\n.set FUN_0817f200, _ZN9CNvBuffer7SetFlagEi\n"
        ".global FUN_0817f220\n.set FUN_0817f220, _ZN9CNvBuffer7SetTimeEx\n"
        ".global FUN_0817f240\n.set FUN_0817f240, _ZN9CNvBuffer5Set40Ei\n"
        ".global FUN_0817f260\n.set FUN_0817f260, _ZN9CNvBuffer5Get40Ev\n"
        ".global FUN_0817f280\n.set FUN_0817f280, _ZN9CNvBuffer5Get36Ev\n"
        ".global FUN_0817f2a0\n.set FUN_0817f2a0, _ZN9CNvBuffer5Set36Ei");

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct INvBaseObject {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual int v2() = 0;
    virtual int v3() = 0;
    virtual ~INvBaseObject() {}
};

struct CNvBaseObject : virtual INvBaseObject {
    int AddRef();
    int Release();
    int v2();
    int v3();
    int x4;
    CNvMutex mutex;
    int refs;
};

struct INvBuffer : virtual INvBaseObject {
    virtual int Get4() = 0;
    virtual unsigned GetSize() = 0;
    virtual unsigned char *Buf() = 0;
    virtual unsigned char *Data() = 0;
    virtual int GetData(unsigned char **p) = 0;
    virtual int SetSize(unsigned n) = 0;
    virtual int GetFlag() = 0;
    virtual long long GetTime() = 0;
    virtual void SetOffset(unsigned n) = 0;
    virtual void SetTime(long long t) = 0;
    virtual void Set40(int v) = 0;
    virtual int Get40() = 0;
    virtual void Set36(int v) = 0;
    virtual int Get36() = 0;
    virtual void SetFlag(int f) = 0;
};

struct CNvBuffer : INvBuffer {
    int AddRef();
    int Release();
    int v2();
    int v3();
    ~CNvBuffer();
    int Get4();
    unsigned GetSize();
    unsigned char *Buf();
    unsigned char *Data();
    int GetData(unsigned char **p);
    int GetBuf(unsigned char **p);
    int SetSize(unsigned n);
    int GetFlag();
    long long GetTime();
    void SetOffset(unsigned n);
    void SetTime(long long t);
    void Set40(int v);
    int Get40();
    void Set36(int v);
    int Get36();
    void SetFlag(int f);
    int x4;
    unsigned off;
    unsigned char *buf;
    int x16;
    unsigned size;
    long long time;
    int flag;
    int x36;
    int x40;
    CNvBaseObject rc;
};

CNvBuffer::~CNvBuffer()
{
    delete[] buf;
}

int CNvBuffer::Get4()
{
    return x4;
}

unsigned char *CNvBuffer::Buf()
{
    return buf;
}

unsigned char *CNvBuffer::Data()
{
    return buf + off;
}

int CNvBuffer::GetData(unsigned char **p)
{
    *p = buf + off;
    return 0;
}

int CNvBuffer::GetBuf(unsigned char **p)
{
    *p = buf;
    return 0;
}

int CNvBuffer::SetSize(unsigned n)
{
    size = n;
    return 0;
}

unsigned CNvBuffer::GetSize()
{
    return size;
}

void CNvBuffer::SetOffset(unsigned n)
{
    off = n;
}

int CNvBuffer::GetFlag()
{
    return flag;
}

long long CNvBuffer::GetTime()
{
    return time;
}

void CNvBuffer::SetFlag(int f)
{
    flag = f;
}

void CNvBuffer::SetTime(long long t)
{
    time = t;
    flag = 1;
}

void CNvBuffer::Set40(int v)
{
    x40 = v;
}

int CNvBuffer::Get40()
{
    return x40;
}

int CNvBuffer::Get36()
{
    return x36;
}

void CNvBuffer::Set36(int v)
{
    x36 = v;
}
