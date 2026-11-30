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
    CNvBaseObject(void *s)
    {
        x4 = s;
        refs = 0;
    }
    int AddRef();
    int Release();
    int v2();
    int v3();
    void *x4;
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
    CNvBuffer(unsigned n, void *sem);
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
