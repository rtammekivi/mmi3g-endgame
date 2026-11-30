/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV16INvNetFilePacket, 0x082c2358 - 8");

#define NETFILE_MAGIC 0x4e564653
#define NETFILE_EFAIL ((int)0x8000000a)

struct INvBuffer {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual unsigned char *Data();
    virtual void b9();
    virtual void b10();
    virtual int SetSize(unsigned n);
};

struct CNvUString {
    struct Rep {
        unsigned m_length;
        unsigned m_capacity;
        int m_refcount;
    };
    unsigned short *m_p;
    const Rep *rep() const { return &((const Rep *)m_p)[-1]; }
    unsigned length() const { return rep()->m_length; }
};

struct INvSerializer {
    virtual void s0() = 0;
    ~INvSerializer() {}
};

struct CNvBinarySerializer : INvSerializer {
    virtual void s0();
    void PutU32(unsigned v, unsigned char *p) __asm__("FUN_0817e320");
    void PutU32(unsigned v, unsigned char *p, unsigned off) { PutU32(v, p + off); }
    void PutUString(const CNvUString &s, unsigned char *p, unsigned off) { PutUString(s, p + off); }
    unsigned GetU32(const unsigned char *p, unsigned off) { return GetU32(p + off); }
    void PutUString(const CNvUString &s, unsigned char *p) __asm__("FUN_0817e3e0");
    unsigned GetU32(const unsigned char *p) __asm__("FUN_0817e4e0");
    void GetUString(CNvUString &s, const unsigned char *p) __asm__("FUN_0817e5a0");
    ~CNvBinarySerializer() {}
};

static inline void put(unsigned v, CNvBinarySerializer &s, unsigned char *p, unsigned off) { s.PutU32(v, p + off); }

struct INvNetFilePacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileOpenCommand : INvNetFilePacket {
    CNvUString m_path;
    unsigned m_access;
    unsigned m_share;
    unsigned m_create;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetFileOpenCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    m_ser.PutU32(NETFILE_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    unsigned n = m_path.length() * 2;
    m_ser.PutUString(m_path, p + 12);
    put(m_access, m_ser, p, n + 16);
    put(m_share, m_ser, p, n + 20);
    put(m_create, m_ser, p, n + 24);
    b->SetSize(n + 28);
    return 0;
}

int CNvNetFileOpenCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_ser.GetUString(m_path, p + 8);
    unsigned n = m_path.length() * 2;
    m_access = m_ser.GetU32(p, n + 12);
    m_share = m_ser.GetU32(p, n + 16);
    m_create = m_ser.GetU32(p, n + 20);
    return 0;
}
