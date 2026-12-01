/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 */
__asm__(".set _ZTV13INvSerializer, 0x082b5f44 - 8");
__asm__(".set _ZTV19CNvBinarySerializer, 0x082b7f4c - 8");
__asm__(".set _ZTV16INvNetFilePacket, 0x082c2358 - 8");
__asm__(".set _ZTV22CNvNetFileBasicCommand, 0x082c210c - 8");
__asm__(".set _ZTV21CNvNetFileReadCommand, 0x082c20f0 - 8");
__asm__(".set _ZTV22CNvNetFileWriteCommand, 0x082c20d4 - 8");
__asm__(".set _ZTV21CNvNetFileSeekCommand, 0x082c20b8 - 8");
__asm__(".set _ZTV20CNvNetFilePosCommand, 0x082c209c - 8");
__asm__(".set _ZTV21CNvNetFileSizeCommand, 0x082c2080 - 8");
__asm__(".set _ZTV27CNvNetFileDisconnectCommand, 0x082c2064 - 8");
__asm__(".set _ZTV18CNvNetFileResponse, 0x082c2048 - 8");
__asm__(".set _ZTV24CNvNetFileVersionRequest, 0x082c2010 - 8");
__asm__(".set _ZTV25CNvNetFileVersionResponse, 0x082c1ff4 - 8");

__asm__(".global FUN_08283e00\n.set FUN_08283e00, _ZN21CNvNetFileReadCommandC1Ev");
__asm__(".global FUN_08283e40\n.set FUN_08283e40, _ZN21CNvNetFileReadCommandD1Ev");
__asm__(".global FUN_08283e80\n.set FUN_08283e80, _ZN21CNvNetFileReadCommand9SerializeEP9INvBuffer");
__asm__(".global FUN_082848e0\n.set FUN_082848e0, _ZN18CNvNetFileResponseC1Ev");
__asm__(".global FUN_08284940\n.set FUN_08284940, _ZN18CNvNetFileResponseD1Ev");
__asm__(".global FUN_08284a20\n.set FUN_08284a20, _ZN18CNvNetFileResponse11DeserializeEP9INvBuffer");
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

struct INvSerializer {
    virtual void s0() = 0;
    ~INvSerializer() {}
};

struct CNvBinarySerializer : INvSerializer {
    virtual void s0();
    void PutU32(unsigned v, unsigned char *p) __asm__("FUN_0817e320");
    void PutU64(unsigned long long v, unsigned char *p) __asm__("FUN_0817e340");
    unsigned GetU32(const unsigned char *p) __asm__("FUN_0817e4e0");
    unsigned long long GetU64(const unsigned char *p) __asm__("FUN_0817e500");
    ~CNvBinarySerializer() {}
};

struct INvNetFilePacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileBasicCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFileBasicCommand();
    virtual ~CNvNetFileBasicCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
};

struct CNvNetFileCloseCommand : CNvNetFileBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetFileFlushCommand : CNvNetFileBasicCommand {
    virtual void key();
    int GetType();
};

struct CNvNetFileReadCommand : INvNetFilePacket {
    unsigned m_size;
    CNvBinarySerializer m_ser;
    CNvNetFileReadCommand();
    virtual ~CNvNetFileReadCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileWriteCommand : INvNetFilePacket {
    unsigned m_size;
    CNvBinarySerializer m_ser;
    CNvNetFileWriteCommand();
    virtual ~CNvNetFileWriteCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileSeekCommand : INvNetFilePacket {
    unsigned long long m_offset;
    unsigned m_whence;
    CNvBinarySerializer m_ser;
    CNvNetFileSeekCommand();
    virtual ~CNvNetFileSeekCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFilePosCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFilePosCommand();
    virtual ~CNvNetFilePosCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileSizeCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFileSizeCommand();
    virtual ~CNvNetFileSizeCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileDisconnectCommand : INvNetFilePacket {
    CNvBinarySerializer m_ser;
    CNvNetFileDisconnectCommand();
    virtual ~CNvNetFileDisconnectCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileResponse : INvNetFilePacket {
    int m_result;
    unsigned m_value;
    unsigned long long m_value64;
    CNvBinarySerializer m_ser;
    CNvNetFileResponse();
    virtual ~CNvNetFileResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileVersionRequest : INvNetFilePacket {
    unsigned m_version;
    CNvBinarySerializer m_ser;
    CNvNetFileVersionRequest();
    virtual ~CNvNetFileVersionRequest();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

struct CNvNetFileVersionResponse : INvNetFilePacket {
    int m_result;
    unsigned m_version;
    CNvBinarySerializer m_ser;
    CNvNetFileVersionResponse();
    virtual ~CNvNetFileVersionResponse();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

int CNvNetFileCloseCommand::GetType()
{
    return 1;
}

CNvNetFileBasicCommand::CNvNetFileBasicCommand()
{
}

CNvNetFileBasicCommand::~CNvNetFileBasicCommand()
{
}

int CNvNetFileBasicCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    b->SetSize(12);
    return 0;
}

int CNvNetFileBasicCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    return 0;
}

CNvNetFileReadCommand::CNvNetFileReadCommand()
{
    m_size = 0;
}

CNvNetFileReadCommand::~CNvNetFileReadCommand()
{
}

int CNvNetFileReadCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_size, p);
    b->SetSize(16);
    return 0;
}

int CNvNetFileReadCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_size = m_ser.GetU32(p + 8);
    return 0;
}

int CNvNetFileReadCommand::GetType()
{
    return 2;
}

CNvNetFileWriteCommand::CNvNetFileWriteCommand()
{
    m_size = 0;
}

CNvNetFileWriteCommand::~CNvNetFileWriteCommand()
{
}

int CNvNetFileWriteCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_size, p);
    b->SetSize(16);
    return 0;
}

int CNvNetFileWriteCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_size = m_ser.GetU32(p + 8);
    return 0;
}

int CNvNetFileWriteCommand::GetType()
{
    return 3;
}

CNvNetFileSeekCommand::CNvNetFileSeekCommand()
{
    m_offset = 0;
}

CNvNetFileSeekCommand::~CNvNetFileSeekCommand()
{
}

int CNvNetFileSeekCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU64(m_offset, p);
    p += 8;
    m_ser.PutU32(m_whence, p);
    b->SetSize(24);
    return 0;
}

int CNvNetFileSeekCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_offset = m_ser.GetU64(p + 8);
    m_whence = m_ser.GetU32(p + 16);
    return 0;
}

int CNvNetFileSeekCommand::GetType()
{
    return 4;
}

CNvNetFilePosCommand::CNvNetFilePosCommand()
{
}

CNvNetFilePosCommand::~CNvNetFilePosCommand()
{
}

int CNvNetFilePosCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    b->SetSize(12);
    return 0;
}

int CNvNetFilePosCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    return 0;
}

int CNvNetFilePosCommand::GetType()
{
    return 6;
}

CNvNetFileSizeCommand::CNvNetFileSizeCommand()
{
}

CNvNetFileSizeCommand::~CNvNetFileSizeCommand()
{
}

int CNvNetFileSizeCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    b->SetSize(12);
    return 0;
}

int CNvNetFileSizeCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    return 0;
}

int CNvNetFileSizeCommand::GetType()
{
    return 7;
}

CNvNetFileDisconnectCommand::CNvNetFileDisconnectCommand()
{
}

CNvNetFileDisconnectCommand::~CNvNetFileDisconnectCommand()
{
}

int CNvNetFileDisconnectCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    b->SetSize(12);
    return 0;
}

int CNvNetFileDisconnectCommand::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    return 0;
}

int CNvNetFileDisconnectCommand::GetType()
{
    return 8;
}

CNvNetFileResponse::CNvNetFileResponse()
{
    m_result = NETFILE_EFAIL;
    m_value = 0;
    m_value64 = 0;
}

CNvNetFileResponse::~CNvNetFileResponse()
{
}

int CNvNetFileResponse::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_result, p);
    p += 4;
    m_ser.PutU32(m_value, p);
    p += 4;
    m_ser.PutU64(m_value64, p);
    b->SetSize(28);
    return 0;
}

int CNvNetFileResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_result = m_ser.GetU32(p + 8);
    m_value = m_ser.GetU32(p + 12);
    m_value64 = m_ser.GetU64(p + 16);
    return 0;
}

int CNvNetFileResponse::GetType()
{
    return 9;
}

int CNvNetFileFlushCommand::GetType()
{
    return 5;
}

CNvNetFileVersionRequest::CNvNetFileVersionRequest() : m_version(0x200)
{
}

CNvNetFileVersionRequest::~CNvNetFileVersionRequest()
{
}

int CNvNetFileVersionRequest::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_version, p);
    b->SetSize(16);
    return 0;
}

int CNvNetFileVersionRequest::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_version = m_ser.GetU32(p + 8);
    return 0;
}

int CNvNetFileVersionRequest::GetType()
{
    return 10;
}

CNvNetFileVersionResponse::CNvNetFileVersionResponse() : m_result(NETFILE_EFAIL), m_version(0x200)
{
}

CNvNetFileVersionResponse::~CNvNetFileVersionResponse()
{
}

int CNvNetFileVersionResponse::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    p += 4;
    m_ser.PutU32(NETFILE_MAGIC, p);
    p += 4;
    m_ser.PutU32(GetType(), p);
    p += 4;
    m_ser.PutU32(m_version, p);
    b->SetSize(16);
    return 0;
}

int CNvNetFileVersionResponse::Deserialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    if (m_ser.GetU32(p) != NETFILE_MAGIC)
        return NETFILE_EFAIL;
    if (GetType() != (int)m_ser.GetU32(p + 4))
        return NETFILE_EFAIL;
    m_version = m_ser.GetU32(p + 8);
    return 0;
}

int CNvNetFileVersionResponse::GetType()
{
    return 11;
}
