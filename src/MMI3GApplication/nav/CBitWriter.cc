/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CBitPositionC1ERKS_=0x08229b12 */
class CBitPosition {
public:
    CBitPosition(const CBitPosition &other) __asm__("FUN_08229b12");

    char *m_byte;
    unsigned char m_bit;
};

CBitPosition::CBitPosition(const CBitPosition &other) : m_byte(other.m_byte), m_bit(other.m_bit)
{
}

class CBitWriter {
public:
    char *nextByte() __asm__("FUN_08229b2a");
    bool writeByte(unsigned char value) __asm__("FUN_08229ba8");
    CBitPosition nextBit() __asm__("FUN_08229bec");
    bool writeBit(bool value) __asm__("FUN_08229c50");
    bool writeNumber(int value) __asm__("FUN_08229ca4");
    bool hasSpace() __asm__("FUN_08229b40");

private:
    int m_header[2];
    char *m_bitByte;
    char m_bit;
    char *m_next;
};

char *CBitWriter::nextByte()
{
    return m_next++;
}

bool CBitWriter::writeByte(unsigned char value)
{
    bool written = false;
    if (hasSpace()) {
        char *byte = nextByte();
        if (byte) {
            *byte = value;
            written = true;
        }
    }
    return written;
}

CBitPosition CBitWriter::nextBit()
{
    if (m_bit == 0) {
        if (hasSpace()) {
            m_bit = 7;
            m_bitByte = nextByte();
        } else {
            m_bit = 0;
            m_bitByte = 0;
        }
    } else {
        m_bit--;
    }
    return *(const CBitPosition *)&m_bitByte;
}

bool CBitWriter::writeBit(bool value)
{
    CBitPosition position = nextBit();
    if (!position.m_byte)
        return false;
    if (value)
        *position.m_byte |= 1 << position.m_bit;
    else
        *position.m_byte &= ~(1 << position.m_bit);
    return true;
}

bool CBitWriter::writeNumber(int value)
{
    bool written = true;
    if (value < 0) {
        written = written && writeBit(true);
        value = -value;
    } else {
        written = written && writeBit(false);
    }
    written = written && writeByte(value);
    value >>= 8;
    while (value != 0) {
        written = written && writeBit(true);
        written = written && writeByte(value);
        value >>= 8;
    }
    return written && writeBit(false);
}
