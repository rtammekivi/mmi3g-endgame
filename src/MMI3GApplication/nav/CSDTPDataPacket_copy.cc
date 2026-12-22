/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CSDTPDataPacket {
public:
    CSDTPDataPacket &operator=(const CSDTPDataPacket &other) __asm__("FUN_08e4afe8");

private:
    unsigned short m_channel;
    unsigned char m_kind;
    CHBByteBuffer m_data;
};

CSDTPDataPacket &CSDTPDataPacket::operator=(const CSDTPDataPacket &other)
{
    if (&other != this) {
        m_channel = other.m_channel;
        m_kind = other.m_kind;
        m_data = other.m_data;
    }
    return *this;
}
