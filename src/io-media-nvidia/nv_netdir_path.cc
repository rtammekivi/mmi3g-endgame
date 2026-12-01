/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");
__asm__(".set _ZTV29CNvNetDirectoryVersionRequest, 0x082c1604 - 8");
__asm__(".set _ZTV30CNvNetDirectoryVersionResponse, 0x082c15e8 - 8");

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

struct CNvNetDirectoryGenericResponse : INvNetDirectoryPacket {
    int m_result;
    CNvBinarySerializer m_ser;
    virtual void key();
};

#define NETDIR_TYPE(cls, base, n) \
    struct cls : base { \
        virtual void key(); \
        int GetType(); \
    }; \
    int cls::GetType() \
    { \
        return n; \
    }

struct CNvNetDirectoryFileModificationTimeRequest : INvNetDirectoryPacket {
    virtual void key();
    int GetType();
};

int CNvNetDirectoryFileModificationTimeRequest::GetType()
{
    return 16;
}

NETDIR_TYPE(CNvNetDirectoryFileModificationTimeResponse, CNvNetDirectoryGenericResponse, 17)
NETDIR_TYPE(CNvNetDirectoryCreatePathRequest, CNvNetDirectoryBasicCommand, 18)
NETDIR_TYPE(CNvNetDirectoryCreatePathResponse, CNvNetDirectoryGenericResponse, 19)
NETDIR_TYPE(CNvNetDirectoryDeletePathRequest, CNvNetDirectoryBasicCommand, 20)
NETDIR_TYPE(CNvNetDirectoryDeletePathResponse, CNvNetDirectoryGenericResponse, 21)

#define NETDIR_TWO_PATHS(cls, n) \
    struct cls : INvNetDirectoryPacket { \
        CNvUString m_from; \
        CNvUString m_to; \
        CNvBinarySerializer m_ser; \
        virtual void key(); \
        int Serialize(INvBuffer *b); \
        int Deserialize(INvBuffer *b); \
        int GetType(); \
    }; \
    int cls::Serialize(INvBuffer *b) \
    { \
        unsigned char *p = b->Data(); \
        if (p == 0) \
            return NETDIR_EFAIL; \
        m_ser.PutU32(NETDIR_MAGIC, p + 4); \
        m_ser.PutU32(GetType(), p + 8); \
        m_ser.PutUString(m_from, p + 12); \
        unsigned off = m_from.length() * 2 + 16; \
        p += off; \
        m_ser.PutUString(m_to, p); \
        b->SetSize(m_to.length() * 2 + off + 4); \
        return 0; \
    } \
    int cls::Deserialize(INvBuffer *b) \
    { \
        unsigned char *const p = b->Data(); \
        if (p == 0) \
            return NETDIR_EFAIL; \
        if (GetType() != (int)m_ser.GetU32(p + 4)) \
            return NETDIR_EFAIL; \
        m_ser.GetUString(m_from, p + 8); \
        unsigned off = m_from.length() * 2 + 12; \
        m_ser.GetUString(m_to, p + off); \
        return 0; \
    } \
    int cls::GetType() \
    { \
        return n; \
    }

NETDIR_TWO_PATHS(CNvNetDirectoryExpandPathRequest, 22)

struct CNvNetDirectoryExpandPathResponse : INvNetDirectoryPacket {
    int m_result;
    CNvUString m_path;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetDirectoryExpandPathResponse::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    p += 4;
    m_ser.PutU32(NETDIR_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_result, p);
    p += 4;
    m_ser.PutUString(m_path, p);
    b->SetSize(m_path.length() * 2 + 20);
    return 0;
}

int CNvNetDirectoryExpandPathResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    if (m_ser.GetU32(p) != NETDIR_MAGIC)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_result = m_ser.GetU32(p + 8);
    m_ser.GetUString(m_path, p + 12);
    return 0;
}

int CNvNetDirectoryExpandPathResponse::GetType()
{
    return 23;
}

NETDIR_TYPE(CNvNetDirectoryDeleteFileRequest, CNvNetDirectoryBasicCommand, 24)
NETDIR_TYPE(CNvNetDirectoryDeleteFileResponse, CNvNetDirectoryGenericResponse, 25)
NETDIR_TWO_PATHS(CNvNetDirectoryFileCopyRequest, 26)
NETDIR_TYPE(CNvNetDirectoryFileCopyResponse, CNvNetDirectoryGenericResponse, 27)

#define NETDIR_VERSION(cls, n, magic) \
    struct cls : INvNetDirectoryPacket { \
        unsigned m_version; \
        CNvBinarySerializer m_ser; \
        cls(); \
        virtual void key(); \
        int Serialize(INvBuffer *b); \
        int Deserialize(INvBuffer *b); \
        int GetType(); \
    }; \
    cls::cls() \
    { \
        m_version = 0x200; \
    } \
    int cls::Serialize(INvBuffer *b) \
    { \
        unsigned char *p = b->Data(); \
        if (p == 0) \
            return NETDIR_EFAIL; \
        p += 4; \
        m_ser.PutU32(NETDIR_MAGIC, p); \
        p += 4; \
        m_ser.PutU32(GetType(), p); \
        p += 4; \
        m_ser.PutU32(m_version, p); \
        b->SetSize(16); \
        return 0; \
    } \
    int cls::Deserialize(INvBuffer *b) \
    { \
        unsigned char *p = b->Data(); \
        if (p == 0) \
            return NETDIR_EFAIL; \
        if (magic && m_ser.GetU32(p) != NETDIR_MAGIC) \
            return NETDIR_EFAIL; \
        if (GetType() != (int)m_ser.GetU32(p + 4)) \
            return NETDIR_EFAIL; \
        m_version = m_ser.GetU32(p + 8); \
        return 0; \
    } \
    int cls::GetType() \
    { \
        return n; \
    }

NETDIR_VERSION(CNvNetDirectoryVersionRequest, 28, false)
NETDIR_VERSION(CNvNetDirectoryVersionResponse, 29, true)

struct CNvNetDirectoryFindFirstRequest : INvNetDirectoryPacket {
    CNvUString m_pattern;
    unsigned m_flags;
    CNvBinarySerializer m_ser;
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetDirectoryFindFirstRequest::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    m_ser.PutU32(NETDIR_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    unsigned off = m_pattern.length() * 2 + 16;
    m_ser.PutUString(m_pattern, p + 12);
    m_ser.PutU32(m_flags, p + off);
    b->SetSize(off + 4);
    return 0;
}

int CNvNetDirectoryFindFirstRequest::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_ser.GetUString(m_pattern, p + 8);
    unsigned off = m_pattern.length() * 2 + 12;
    m_flags = m_ser.GetU32(p + off);
    return 0;
}

int CNvNetDirectoryFindFirstRequest::GetType()
{
    return 30;
}
