/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
#include "CHBString.h"

extern const char ircStringEnd[] __asm__("s_0806f588");

static inline unsigned int swap32(unsigned int x)
{
    return (x & 0xff) << 24 | (x & 0xff00) << 8 | (x & 0xff0000) >> 8 | x >> 24;
}

class IrcStream {
public:
    virtual int transfer(const void *p, int n);
    int readString(char *buf, unsigned short size) __asm__("FUN_08045f7c");
    int read(CHBString &s) __asm__("FUN_08045fe0");
    int read(unsigned short &v) __asm__("FUN_080463f8");
    int read(int &v) __asm__("FUN_08046428");
    int read(unsigned int &v) __asm__("FUN_08046470");
    int read(long long &v) __asm__("FUN_080464b8");
    int write(const CHBString &s) __asm__("FUN_08045f24");
    int write(unsigned short v) __asm__("FUN_08046264");
    int write(int v) __asm__("FUN_0804628c");
    int write(unsigned int v) __asm__("FUN_080462cc");
    int write(long long v) __asm__("FUN_0804630c");
};

int IrcStream::write(const CHBString &s)
{
    int len = s.size() + 1;
    int n = transfer(s.c_str(), len > 255 ? 255 : len);
    if (len > 255)
        n += transfer(ircStringEnd, 1);
    return n;
}

int IrcStream::readString(char *buf, unsigned short size)
{
    int n = -1;
    if ((buf != 0 && size != 0) != 0) {
        n = 0;
        size--;
        while (transfer(buf, 1) > 0) {
            n++;
            if (*buf == 0)
                return n;
            if (size == 0)
                break;
            size--;
            buf++;
        }
        *buf = 0;
    }
    return n;
}

int IrcStream::read(CHBString &s)
{
    char buf[256];
    int n = readString(buf, 256);
    s = buf;
    return n;
}

int IrcStream::write(unsigned short v)
{
    unsigned short t = v << 8 | v >> 8;
    return transfer(&t, 2);
}

int IrcStream::write(int v)
{
    unsigned int t = swap32(v);
    return transfer(&t, 4);
}

int IrcStream::write(unsigned int v)
{
    unsigned int t = swap32(v);
    return transfer(&t, 4);
}

int IrcStream::write(long long v)
{
    unsigned long long u = v;
    int n = write((int)(u >> 32));
    n += write((int)u);
    return n;
}

int IrcStream::read(unsigned short &v)
{
    unsigned short t;
    int n = transfer(&t, 2);
    v = t << 8 | t >> 8;
    return n;
}

int IrcStream::read(int &v)
{
    unsigned int t;
    int n = transfer(&t, 4);
    v = swap32(t);
    return n;
}

int IrcStream::read(unsigned int &v)
{
    unsigned int t;
    int n = transfer(&t, 4);
    v = swap32(t);
    return n;
}

int IrcStream::read(long long &v)
{
    int lo = 0;
    int hi = 0;
    int n = read(hi);
    n += read(lo);
    v = ((unsigned long long)(unsigned int)hi << 32) + (unsigned int)lo;
    return n;
}
