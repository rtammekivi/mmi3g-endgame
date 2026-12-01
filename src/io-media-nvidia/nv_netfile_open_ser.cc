/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
#include <string>

typedef std::basic_string<unsigned short> nd_ustr;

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
    void PutWStr(const nd_ustr *s, unsigned char *p) __asm__("FUN_0817e3e0");
    unsigned GetU32(const unsigned char *p) __asm__("FUN_0817e4e0");
    void GetWStr(nd_ustr *s, const unsigned char *p) __asm__("FUN_0817e5a0");
    ~CNvBinarySerializer() {}
};

struct INvNetFilePacket {
    virtual int Serialize(INvBuffer *b) = 0;
    virtual int Deserialize(INvBuffer *b) = 0;
    virtual int GetType() = 0;
    virtual ~INvNetFilePacket() {}
};

struct CNvNetFileOpenCommand : INvNetFilePacket {
    nd_ustr m_path;
    unsigned m_access;
    unsigned m_share;
    unsigned m_create;
    CNvBinarySerializer m_ser;
    virtual ~CNvNetFileOpenCommand();
    int Serialize(INvBuffer *b);
    int Deserialize(INvBuffer *b);
    int GetType();
};

__asm__(".global FUN_08283a60\n.set FUN_08283a60, _ZN21CNvNetFileOpenCommand9SerializeEP9INvBuffer");
__asm__(".global FUN_08283b40\n.set FUN_08283b40, _ZN21CNvNetFileOpenCommand11DeserializeEP9INvBuffer");
__asm__(".global FUN_08283c00\n.set FUN_08283c00, _ZN21CNvNetFileOpenCommand7GetTypeEv");

int CNvNetFileOpenCommand::Serialize(INvBuffer *b)
{
    unsigned char *p = b->Data();
    if (p == 0)
        return NETFILE_EFAIL;
    unsigned off = 4;
    m_ser.PutU32(NETFILE_MAGIC, p + off);
    off += 4;
    m_ser.PutU32(GetType(), p + off);
    off += 4;
    unsigned len = m_path.length();
    m_ser.PutWStr(&m_path, p + off);
    off += 4 + len * 2;
    m_ser.PutU32(m_access, p + off);
    off += 4;
    m_ser.PutU32(m_share, p + off);
    off += 4;
    m_ser.PutU32(m_create, p + off);
    off += 4;
    b->SetSize(off);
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
    unsigned off = 8;
    m_ser.GetWStr(&m_path, p + off);
    off += 4 + m_path.length() * 2;
    m_access = m_ser.GetU32(p + off);
    off += 4;
    m_share = m_ser.GetU32(p + off);
    off += 4;
    m_create = m_ser.GetU32(p + off);
    return 0;
}

int CNvNetFileOpenCommand::GetType()
{
    return 0;
}
