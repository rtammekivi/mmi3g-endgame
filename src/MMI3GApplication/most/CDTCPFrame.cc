/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CDTCPFrameC1Ehihiihh=0x0873bc50 */

class CDTCPFrame {
public:
    CDTCPFrame(unsigned char type, int address, unsigned char operation, int data, int size,
               const unsigned char flags, const unsigned char index);
    void setLength(unsigned short length) __asm__("FUN_0873cac8");

private:
    unsigned char m_0;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    int m_12;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
};

CDTCPFrame::CDTCPFrame(unsigned char type, int address, unsigned char operation, int data, int size,
                       const unsigned char flags, const unsigned char index)
{
    m_0 = type;
    m_4 = address;
    m_8 = operation;
    m_12 = data;
    m_16 = size;
    m_20 = flags;
    m_21 = index;
}

void CDTCPFrame::setLength(unsigned short length)
{
    unsigned char high = length >> 8;
    m_8 = high;
    m_9 = length;
}
