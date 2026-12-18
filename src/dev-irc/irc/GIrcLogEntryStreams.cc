/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN13CGIrcLogEntry4readER11CGIrcStream=0x080620f4 _ZN13CGIrcLogEntry5writeER11CGIrcStream=0x080621bc _ZN13CGIrcLogEntryaSERKS_=0x08062260 */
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

extern int ircFileVersion2 __asm__("d_080761e0");
void *ircMemcpy(void *d, const void *s, int n) __asm__("FUN_080424cc");

static inline unsigned int swap32(unsigned int x)
{
    return (x & 0xff) << 24 | (x & 0xff00) << 8 | (x & 0xff0000) >> 8 | x >> 24;
}

struct CGIrcLogEntryFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_080620f4");
    int write(IrcStream &s) __asm__("FUN_080621bc");
    CGIrcLogEntryFields &operator=(const CGIrcLogEntryFields &o) __asm__("FUN_08062260");
    unsigned int m_4;
    unsigned short m_8;
};

int CGIrcLogEntryFields::read(IrcStream &s)
{
    int n = 0;
    unsigned char b[4] = { 0, 0, 0, 0 };
    if (ircFileVersion2) {
        int t = 0;
        n = s.read(t);
        m_8 = t & 0xff;
        m_4 = (unsigned int)t >> 8;
    } else {
        n = s.read(b[1]);
        n += s.read(b[2]);
        n += s.read(b[3]);
        unsigned int u;
        ircMemcpy(&u, b, 4);
        m_4 = swap32(u);
        n += s.read(m_8);
    }
    return n;
}

int CGIrcLogEntryFields::write(IrcStream &s)
{
    int n = 0;
    unsigned char b[4] = { 0, 0, 0, 0 };
    unsigned int u = swap32(m_4);
    ircMemcpy(b, &u, 4);
    n = s.write(b[1]);
    n += s.write(b[2]);
    n += s.write(b[3]);
    n += s.write(m_8);
    return n;
}

CGIrcLogEntryFields &CGIrcLogEntryFields::operator=(const CGIrcLogEntryFields &o)
{
    if (this != &o)
        ircMemcpy(&m_4, &o.m_4, 6);
    return *this;
}

struct E08043d44Fields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_08062484");
    int write(IrcStream &s) __asm__("FUN_080624cc");
    E08043d44Fields &operator=(const E08043d44Fields &o) __asm__("FUN_0806251c");
    char m_pad10[6];
    unsigned short m_10;
    unsigned short m_12;
};

E08043d44Fields &E08043d44Fields::operator=(const E08043d44Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_12 = o.m_12;
    }
    return *this;
}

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
    E080445ccFields &operator=(const E080445ccFields &o) __asm__("FUN_080651e4");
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

E080445ccFields &E080445ccFields::operator=(const E080445ccFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_11 = o.m_11;
        m_12 = o.m_12;
        m_13 = o.m_13;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
    }
    return *this;
}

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
    E08044d6cFields &operator=(const E08044d6cFields &o) __asm__("FUN_080638b8");
    char m_pad12[8];
    int m_12;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    unsigned char m_23;
};

E08044d6cFields &E08044d6cFields::operator=(const E08044d6cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_21 = o.m_21;
        m_22 = o.m_22;
        m_23 = o.m_23;
    }
    return *this;
}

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
    E08044da4Fields &operator=(const E08044da4Fields &o) __asm__("FUN_080639c8");
    char m_pad12[8];
    int m_12;
    unsigned char m_16;
    unsigned char m_17;
};

E08044da4Fields &E08044da4Fields::operator=(const E08044da4Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_17 = o.m_17;
    }
    return *this;
}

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
    E08046e1cFields &operator=(const E08046e1cFields &o) __asm__("FUN_08062d30");
    char m_pad12[8];
    CHBString m_12;
    CHBString m_16;
};

E08046e1cFields &E08046e1cFields::operator=(const E08046e1cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
    }
    return *this;
}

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
    E08046e78Fields &operator=(const E08046e78Fields &o) __asm__("FUN_08063cc0");
    char m_pad10[6];
    unsigned char m_10;
};

E08046e78Fields &E08046e78Fields::operator=(const E08046e78Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
    }
    return *this;
}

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
    E08046eb0Fields &operator=(const E08046eb0Fields &o) __asm__("FUN_08062640");
    char m_pad12[8];
    CHBString m_12;
    int m_16;
    int m_20;
    unsigned char m_24;
    char m_pad28[3];
    int m_28;
};

E08046eb0Fields &E08046eb0Fields::operator=(const E08046eb0Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
    }
    return *this;
}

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
    E080481d4Fields &operator=(const E080481d4Fields &o) __asm__("FUN_080629e8");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    char m_pad16[2];
    long long m_16;
};

E080481d4Fields &E080481d4Fields::operator=(const E080481d4Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_11 = o.m_11;
        m_12 = o.m_12;
        m_13 = o.m_13;
        m_16 = o.m_16;
    }
    return *this;
}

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
    E0804823cFields &operator=(const E0804823cFields &o) __asm__("FUN_08062abc");
    char m_pad10[6];
    unsigned short m_10;
};

E0804823cFields &E0804823cFields::operator=(const E0804823cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
    }
    return *this;
}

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
    E08048274Fields &operator=(const E08048274Fields &o) __asm__("FUN_08062b68");
    char m_pad12[8];
    int m_12;
};

E08048274Fields &E08048274Fields::operator=(const E08048274Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
    }
    return *this;
}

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
    E080482ccFields &operator=(const E080482ccFields &o) __asm__("FUN_08062c4c");
    char m_pad12[8];
    CHBString m_12;
    unsigned char m_16;
    char m_pad20[3];
    CHBString m_20;
};

E080482ccFields &E080482ccFields::operator=(const E080482ccFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
    }
    return *this;
}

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
    E080483d4Fields &operator=(const E080483d4Fields &o) __asm__("FUN_08062e10");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
};

E080483d4Fields &E080483d4Fields::operator=(const E080483d4Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_11 = o.m_11;
    }
    return *this;
}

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
    E0804840cFields &operator=(const E0804840cFields &o) __asm__("FUN_08063138");
    char m_pad12[8];
    int m_12;
    int m_16;
    int m_20;
};

E0804840cFields &E0804840cFields::operator=(const E0804840cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
    }
    return *this;
}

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
    E08048444Fields &operator=(const E08048444Fields &o) __asm__("FUN_08063234");
    char m_pad12[8];
    int m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
};

E08048444Fields &E08048444Fields::operator=(const E08048444Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
    }
    return *this;
}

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
    E080484a8Fields &operator=(const E080484a8Fields &o) __asm__("FUN_08063418");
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

E080484a8Fields &E080484a8Fields::operator=(const E080484a8Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44 = o.m_44;
        m_48 = o.m_48;
        m_52 = o.m_52;
        m_56 = o.m_56;
        m_60 = o.m_60;
        m_64 = o.m_64;
        m_68 = o.m_68;
        m_72 = o.m_72;
    }
    return *this;
}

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
    E080484e0Fields &operator=(const E080484e0Fields &o) __asm__("FUN_08063528");
    char m_pad10[6];
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

E080484e0Fields &E080484e0Fields::operator=(const E080484e0Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_12 = o.m_12;
    }
    return *this;
}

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
    E08048530Fields &operator=(const E08048530Fields &o) __asm__("FUN_0806360c");
    char m_pad10[6];
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

E08048530Fields &E08048530Fields::operator=(const E08048530Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_12 = o.m_12;
    }
    return *this;
}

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
    E080486bcFields &operator=(const E080486bcFields &o) __asm__("FUN_08063c08");
    char m_pad10[6];
    unsigned char m_10;
    unsigned char m_11;
};

E080486bcFields &E080486bcFields::operator=(const E080486bcFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_11 = o.m_11;
    }
    return *this;
}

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
    E080486f4Fields &operator=(const E080486f4Fields &o) __asm__("FUN_08063e90");
    char m_pad10[6];
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

E080486f4Fields &E080486f4Fields::operator=(const E080486f4Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_12 = o.m_12;
    }
    return *this;
}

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
    E08048744Fields &operator=(const E08048744Fields &o) __asm__("FUN_08063da0");
    char m_pad12[8];
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
};

E08048744Fields &E08048744Fields::operator=(const E08048744Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
    }
    return *this;
}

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
    E08048910Fields &operator=(const E08048910Fields &o) __asm__("FUN_08064830");
    char m_pad12[8];
    int m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
};

E08048910Fields &E08048910Fields::operator=(const E08048910Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
    }
    return *this;
}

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
    E080489f4Fields &operator=(const E080489f4Fields &o) __asm__("FUN_08064edc");
    char m_pad12[8];
    int m_12;
    int m_16;
};

E080489f4Fields &E080489f4Fields::operator=(const E080489f4Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
    }
    return *this;
}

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
