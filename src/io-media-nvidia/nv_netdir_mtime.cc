/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");

#define NETDIR_MAGIC 0x4e455444
#define NETDIR_EFAIL ((int)0x8000000a)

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
    void PutUString(const CNvUString &s, unsigned char *p) __asm__("FUN_0817e3e0");
    unsigned GetU32(const unsigned char *p) __asm__("FUN_0817e4e0");
    void GetUString(CNvUString &s, const unsigned char *p) __asm__("FUN_0817e5a0");
    ~CNvBinarySerializer() {}
};

struct INvNetDirectoryPacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetDirectoryPacket() {}
};

struct CNvNetDirectoryBasicCommand : INvNetDirectoryPacket {
    CNvUString m_path;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
};

struct CNvNetDirectoryFileModificationTimeRequest : INvNetDirectoryPacket {
    CNvUString m_server;
    CNvUString m_share;
    unsigned m_time[4];
    CNvUString m_path;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
};

int CNvNetDirectoryFileModificationTimeRequest::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    m_ser.PutU32(NETDIR_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    m_ser.PutUString(m_path, p + 12);
    unsigned off = m_path.length() * 2 + 16;
    m_ser.PutUString(m_server, p + off);
    off += m_server.length() * 2 + 4;
    m_ser.PutUString(m_share, p + off);
    off += m_share.length() * 2 + 4;
    m_ser.PutU32(m_time[0], p + off);
    off += 4;
    m_ser.PutU32(m_time[1], p + off);
    off += 4;
    m_ser.PutU32(m_time[2], p + off);
    off += 4;
    m_ser.PutU32(m_time[3], p + off);
    off += 4;
    b->SetSize(off);
    return 0;
}

int CNvNetDirectoryFileModificationTimeRequest::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_ser.GetUString(m_path, p + 8);
    unsigned off = m_path.length() * 2 + 12;
    m_ser.GetUString(m_server, p + off);
    off += m_server.length() * 2 + 4;
    m_ser.GetUString(m_share, p + off);
    off += m_share.length() * 2 + 4;
    m_time[0] = m_ser.GetU32(p + off);
    off += 4;
    m_time[1] = m_ser.GetU32(p + off);
    off += 4;
    m_time[2] = m_ser.GetU32(p + off);
    off += 4;
    m_time[3] = m_ser.GetU32(p + off);
    return 0;
}
