/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 */
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV21INvNetDirectoryPacket, 0x082bef5c - 8");
__asm__(".set _ZTV30CNvNetDirectoryGenericResponse, 0x082c18dc - 8");
__asm__(".set _ZTV27CNvNetDirectoryBoolResponse, 0x082c1850 - 8");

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

struct CNvNetDirectoryCreateTreeRequest : CNvNetDirectoryBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetDirectoryDeleteTreeRequest : CNvNetDirectoryBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetDirectoryCleanPathRequest : CNvNetDirectoryBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetDirectoryExistsRequest : CNvNetDirectoryBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetDirectoryIsFileRequest : CNvNetDirectoryBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetDirectoryIsDirectoryRequest : CNvNetDirectoryBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetDirectoryGenericResponse : INvNetDirectoryPacket {
    int m_result;
    CNvBinarySerializer m_ser;
    CNvNetDirectoryGenericResponse();
    virtual ~CNvNetDirectoryGenericResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetDirectoryBoolResponse : INvNetDirectoryPacket {
    bool m_value;
    int m_result;
    CNvBinarySerializer m_ser;
    CNvNetDirectoryBoolResponse();
    virtual void key();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetDirectoryBasicCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    m_ser.PutU32(NETDIR_MAGIC, p + 4);
    m_ser.PutU32(GetType(), p + 8);
    p += 12;
    unsigned len = m_path.length();
    m_ser.PutUString(m_path, p);
    b->SetSize(len * 2 + 16);
    return 0;
}

int CNvNetDirectoryBasicCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_ser.GetUString(m_path, p + 8);
    return 0;
}

int CNvNetDirectoryCreateTreeRequest::GetType()
{
    return 0;
}

int CNvNetDirectoryDeleteTreeRequest::GetType()
{
    return 1;
}

CNvNetDirectoryGenericResponse::CNvNetDirectoryGenericResponse() : m_result(NETDIR_EFAIL)
{
}

CNvNetDirectoryGenericResponse::~CNvNetDirectoryGenericResponse()
{
}

int CNvNetDirectoryGenericResponse::Serialize(INvBuffer *b)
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
    b->SetSize(16);
    return 0;
}

int CNvNetDirectoryGenericResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    if (m_ser.GetU32(p) != NETDIR_MAGIC)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_result = m_ser.GetU32(p + 8);
    return 0;
}

int CNvNetDirectoryGenericResponse::GetType()
{
    return 3;
}

int CNvNetDirectoryCleanPathRequest::GetType()
{
    return 2;
}

int CNvNetDirectoryExistsRequest::GetType()
{
    return 4;
}

int CNvNetDirectoryIsFileRequest::GetType()
{
    return 6;
}

int CNvNetDirectoryIsDirectoryRequest::GetType()
{
    return 7;
}

CNvNetDirectoryBoolResponse::CNvNetDirectoryBoolResponse() : m_value(false)
{
}

int CNvNetDirectoryBoolResponse::GetType()
{
    return 5;
}

int CNvNetDirectoryBoolResponse::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    p += 4;
    m_ser.PutU32(NETDIR_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_value, p);
    p += 4;
    m_ser.PutU32(m_result, p);
    b->SetSize(20);
    return 0;
}

int CNvNetDirectoryBoolResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETDIR_EFAIL;
    if (m_ser.GetU32(p) != NETDIR_MAGIC)
        return NETDIR_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETDIR_EFAIL;
    m_value = m_ser.GetU32(p + 8) != 0;
    m_result = m_ser.GetU32(p + 12);
    return 0;
}
