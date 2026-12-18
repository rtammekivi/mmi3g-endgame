/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN13CGIrcLogEntry4readER11CGIrcStream=0x080620f4 _ZN13CGIrcLogEntry5writeER11CGIrcStream=0x080621bc */
extern const char ircSourceFile[] __asm__("s_08070534");

#include "GIrcLogs.h"

class IrcStream {
public:
    int read(unsigned char &v) __asm__("FUN_080463cc");
    int read(unsigned short &v) __asm__("FUN_080463f8");
    int read(int &v) __asm__("FUN_08046428");
    int read(unsigned int &v) __asm__("FUN_08046470");
    int read(long long &v) __asm__("FUN_080464b8");
    int read(CHBString &v) __asm__("FUN_08045fe0");
    int write(unsigned char v) __asm__("FUN_08046228");
    int write(unsigned short v) __asm__("FUN_08046264");
    int write(int v) __asm__("FUN_0804628c");
    int write(unsigned int v) __asm__("FUN_080462cc");
    int write(long long v) __asm__("FUN_0804630c");
    int write(const CHBString &v) __asm__("FUN_08045f24");
};

struct E08043d44Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062484");
    int write(IrcStream &s) __asm__("FUN_080624cc");
    char m_pad10[6];
    unsigned short m_10;
    unsigned short m_12;
};

int E08043d44Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    return n;
}

int E08043d44Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    return n;
}

struct E080445ccFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_080650c4");
    int write(IrcStream &s) __asm__("FUN_08065150");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    char m_pad16[2];
    unsigned int m_16;
    unsigned int m_20;
    unsigned int m_24;
    unsigned int m_28;
};

int E080445ccFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_11);
    n += s.read(m_12);
    n += s.read(m_13);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_24);
    n += s.read(m_28);
    return n;
}

int E080445ccFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_11);
    n += s.write(m_12);
    n += s.write(m_13);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_24);
    n += s.write(m_28);
    return n;
}

struct E08044d6cFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_080637c0");
    int write(IrcStream &s) __asm__("FUN_08063838");
    char m_pad12[8];
    int m_12;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    unsigned char m_23;
};

int E08044d6cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_21);
    n += s.read(m_22);
    n += s.read(m_23);
    return n;
}

int E08044d6cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_21);
    n += s.write(m_22);
    n += s.write(m_23);
    return n;
}

struct E08044da4Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063914");
    int write(IrcStream &s) __asm__("FUN_0806396c");
    char m_pad12[8];
    int m_12;
    unsigned char m_16;
    unsigned char m_17;
};

int E08044da4Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_17);
    return n;
}

int E08044da4Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_17);
    return n;
}

struct E08046e1cFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062ca0");
    int write(IrcStream &s) __asm__("FUN_08062ce8");
    char m_pad12[8];
    CHBString m_12;
    CHBString m_16;
};

int E08046e1cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    return n;
}

int E08046e1cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    return n;
}

struct E08046e78Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063c48");
    int write(IrcStream &s) __asm__("FUN_08063c84");
    char m_pad10[6];
    unsigned char m_10;
};

int E08046e78Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    return n;
}

int E08046e78Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    return n;
}

struct E08046eb0Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_0806255c");
    int write(IrcStream &s) __asm__("FUN_080625d0");
    char m_pad12[8];
    CHBString m_12;
    int m_16;
    int m_20;
    unsigned char m_24;
    char m_pad28[3];
    int m_28;
};

int E08046eb0Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_24);
    n += s.read(m_28);
    return n;
}

int E08046eb0Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_24);
    n += s.write(m_28);
    return n;
}

struct E080481d4Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062900");
    int write(IrcStream &s) __asm__("FUN_0806296c");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    char m_pad16[2];
    long long m_16;
};

int E080481d4Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_11);
    n += s.read(m_12);
    n += s.read(m_13);
    n += s.read(m_16);
    return n;
}

int E080481d4Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_11);
    n += s.write(m_12);
    n += s.write(m_13);
    n += s.write(m_16);
    return n;
}

struct E0804823cFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062a44");
    int write(IrcStream &s) __asm__("FUN_08062a80");
    char m_pad10[6];
    unsigned short m_10;
};

int E0804823cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    return n;
}

int E0804823cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    return n;
}

struct E08048274Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062af4");
    int write(IrcStream &s) __asm__("FUN_08062b30");
    char m_pad12[8];
    int m_12;
};

int E08048274Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    return n;
}

int E08048274Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    return n;
}

struct E080482ccFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062b98");
    int write(IrcStream &s) __asm__("FUN_08062bf0");
    char m_pad12[8];
    CHBString m_12;
    unsigned char m_16;
    char m_pad20[3];
    CHBString m_20;
};

int E080482ccFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    return n;
}

int E080482ccFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    return n;
}

struct E080483d4Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062d78");
    int write(IrcStream &s) __asm__("FUN_08062dc0");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
};

int E080483d4Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_11);
    return n;
}

int E080483d4Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_11);
    return n;
}

struct E0804840cFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063098");
    int write(IrcStream &s) __asm__("FUN_080630ec");
    char m_pad12[8];
    int m_12;
    int m_16;
    int m_20;
};

int E0804840cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    return n;
}

int E0804840cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    return n;
}

struct E08048444Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063170");
    int write(IrcStream &s) __asm__("FUN_080631d4");
    char m_pad12[8];
    int m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
};

int E08048444Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_24);
    return n;
}

int E08048444Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_24);
    return n;
}

struct E080484a8Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_0806328c");
    int write(IrcStream &s) __asm__("FUN_08063360");
    char m_pad12[8];
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
};

int E080484a8Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_24);
    n += s.read(m_28);
    n += s.read(m_32);
    n += s.read(m_36);
    n += s.read(m_40);
    n += s.read(m_44);
    n += s.read(m_48);
    n += s.read(m_52);
    n += s.read(m_56);
    n += s.read(m_60);
    n += s.read(m_64);
    n += s.read(m_68);
    n += s.read(m_72);
    return n;
}

int E080484a8Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_24);
    n += s.write(m_28);
    n += s.write(m_32);
    n += s.write(m_36);
    n += s.write(m_40);
    n += s.write(m_44);
    n += s.write(m_48);
    n += s.write(m_52);
    n += s.write(m_56);
    n += s.write(m_60);
    n += s.write(m_64);
    n += s.write(m_68);
    n += s.write(m_72);
    return n;
}

struct E080484e0Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_0806348c");
    int write(IrcStream &s) __asm__("FUN_080634d8");
    char m_pad10[6];
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

int E080484e0Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    return n;
}

int E080484e0Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    return n;
}

struct E08048530Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063570");
    int write(IrcStream &s) __asm__("FUN_080635bc");
    char m_pad10[6];
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

int E08048530Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    return n;
}

int E08048530Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    return n;
}

struct E080486bcFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063b70");
    int write(IrcStream &s) __asm__("FUN_08063bb8");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
};

int E080486bcFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_11);
    return n;
}

int E080486bcFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_11);
    return n;
}

struct E080486f4Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063df4");
    int write(IrcStream &s) __asm__("FUN_08063e40");
    char m_pad10[6];
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

int E080486f4Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    return n;
}

int E080486f4Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    return n;
}

struct E08048744Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08063cf8");
    int write(IrcStream &s) __asm__("FUN_08063d4c");
    char m_pad12[8];
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
};

int E08048744Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    return n;
}

int E08048744Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    return n;
}

struct E08048910Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_0806476c");
    int write(IrcStream &s) __asm__("FUN_080647d0");
    char m_pad12[8];
    int m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
};

int E08048910Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_24);
    return n;
}

int E08048910Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_24);
    return n;
}

struct E080489f4Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08064e40");
    int write(IrcStream &s) __asm__("FUN_08064e94");
    char m_pad12[8];
    int m_12;
    int m_16;
};

int E080489f4Fields::read(IrcStream &s)
{
    unsigned char c;
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(c);
    m_12 = c;
    n += s.read(m_16);
    return n;
}

int E080489f4Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write((unsigned char)m_12);
    n += s.write(m_16);
    return n;
}
