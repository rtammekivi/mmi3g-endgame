/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN14CHBTraceStreamC1Ev=0x0806ccf8 _ZN14CHBTraceStreamD1Ev=0x0806cd2c _ZN15CHBTraceMessageC1Eiij=0x0806cd6c _ZN15CHBTraceMessageD1Ev=0x0806cd50 __udivdi3_i4=0x0806d720 */
#include "CHBTraceStream.h"

extern "C" unsigned strlen(const char *s);
unsigned long long hbClockTime(int id) __asm__("FUN_0806abd8");

CHBTraceMessage::CHBTraceMessage(int type, int arg, unsigned length)
{
    m_header[0] = type;
    m_28 = 0;
    m_header[1] = arg;
    m_header[2] = length;
    m_header[3] = length >> 8;
}

void CHBTraceStream::writeByte(char value)
{
    write(&value, 1);
}

void CHBTraceStream::writeShort(unsigned short value)
{
    char c = value;
    write(&c, 1);
    c = value >> 8;
    write(&c, 1);
}

void CHBTraceStream::writeLong(int value)
{
    char c = value;
    write(&c, 1);
    c = value >> 8;
    write(&c, 1);
    unsigned short high = value >> 16;
    c = high;
    write(&c, 1);
    c = high >> 8;
    write(&c, 1);
}

void CHBTraceStream::writeString(const char *text, unsigned size, unsigned width)
{
    if (text) {
        unsigned length = strlen(text);
        char zero = 0;
        if (size != 0 && length > size - 1)
            length = size - 1;
        write(text, length);
        int fits = width != 0 && width > length;
        int pad = width - length;
        if (!fits)
            pad = 1;
        while (--pad >= 0)
            write(&zero, 1);
    }
}

unsigned hbTraceTime()
{
    return hbClockTime(0) / 1000000;
}
