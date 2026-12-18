/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN13CGIrcLogEntry4readER11CGIrcStream=0x080620f4 _ZN13CGIrcLogEntry5writeER11CGIrcStream=0x080621bc _ZN13CGIrcLogEntryaSERKS_=0x08062260 */
extern const char ircSourceFile[] __asm__("s_08070534");

#include "GIrcLogEntryFields.h"

extern int ircFileVersion2 __asm__("d_080761e0");

int CGIrcLogEntryFields::read(IrcStream &s)
{
    int n = 0;
    unsigned char b[4] = { 0, 0, 0, 0 };
    if (ircFileVersion2) {
        int t = 0;
        n = s.read(t);
        m_source = t & 0xff;
        m_time = (unsigned int)t >> 8;
    } else {
        n = s.read(b[1]);
        n += s.read(b[2]);
        n += s.read(b[3]);
        unsigned int u;
        ircMemcpy(&u, b, 4);
        m_time = swap32(u);
        n += s.read(m_source);
    }
    return n;
}

int CGIrcLogEntryFields::write(IrcStream &s)
{
    int n = 0;
    unsigned char b[4] = { 0, 0, 0, 0 };
    unsigned int u = swap32(m_time);
    ircMemcpy(b, &u, 4);
    n = s.write(b[1]);
    n += s.write(b[2]);
    n += s.write(b[3]);
    n += s.write(m_source);
    return n;
}

CGIrcLogEntryFields &CGIrcLogEntryFields::operator=(const CGIrcLogEntryFields &o)
{
    if (this != &o)
        ircMemcpy(&m_time, &o.m_time, 6);
    return *this;
}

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

int E0804814cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    unsigned char t;
    n += s.read(t);
    m_12 = t;
    switch (m_12) {
    case 11:
    case 12:
        n += s.read(m_20);
        break;
    case 8:
        n += s.read(m_16);
        n += s.read(m_20);
        break;
    default:
        n += s.read(m_16);
        break;
    }
    return n;
}

int E0804814cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write((unsigned char)m_12);
    switch (m_12) {
    case 11:
    case 12:
        n += s.write(m_20);
        break;
    case 8:
        n += s.write(m_16);
        n += s.write(m_20);
        break;
    default:
        n += s.write(m_16);
        break;
    }
    return n;
}

E0804814cFields &E0804814cFields::operator=(const E0804814cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
    }
    return *this;
}

int E08048184Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_16);
    if (m_16 != 4)
        n += s.read(m_17);
    else
        n += s.read(m_12);
    return n;
}

int E08048184Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_16);
    if (m_16 != 4)
        n += s.write(m_17);
    else
        n += s.write(m_12);
    return n;
}

E08048184Fields &E08048184Fields::operator=(const E08048184Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_16 = o.m_16;
        m_17 = o.m_17;
        m_12 = o.m_12;
    }
    return *this;
}

int E08048580Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    for (int i = 0; i < 20; i++) {
        n += s.read(m_12[i]);
        n += s.read(m_92[i]);
        n += s.read(m_172[i]);
    }
    return n;
}

int E08048580Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    for (int i = 0; i < 20; i++) {
        n += s.write(m_12[i]);
        n += s.write(m_92[i]);
        n += s.write(m_172[i]);
    }
    return n;
}

E08048580Fields &E08048580Fields::operator=(const E08048580Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        for (int i = 0; i < 20; i++) {
            m_12[i] = o.m_12[i];
            m_92[i] = o.m_92[i];
            m_172[i] = o.m_172[i];
        }
    }
    return *this;
}

int E08048660Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_16);
    n += s.read(m_20);
    n += s.read(m_24);
    unsigned char t;
    n += s.read(t);
    if (t == 1)
        m_32 = 1;
    else
        m_32 = 0;
    n += s.read(m_12);
    n += s.read(m_28);
    return n;
}

int E08048660Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_16);
    n += s.write(m_20);
    n += s.write(m_24);
    unsigned char t;
    if (m_32)
        t = 1;
    else
        t = 2;
    n += s.write(t);
    n += s.write(m_12);
    n += s.write(m_28);
    return n;
}

E08048660Fields &E08048660Fields::operator=(const E08048660Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_12 = o.m_12;
        m_28 = o.m_28;
        m_32 = o.m_32;
    }
    return *this;
}

int E080487a8Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    unsigned char t;
    n += s.read(t);
    m_48 = t;
    switch (m_48) {
    case 0:
        n += s.read(m_12);
        n += s.read(m_40);
        n += s.read(m_44);
        break;
    case 1:
        n += s.read(m_16);
        n += s.read(m_20);
        n += s.read(m_24);
        n += s.read(m_28);
        n += s.read(m_32);
        n += s.read(m_36);
        break;
    default:
        if (ircTraceLevel > 0)
            ircTrace("CGIrcBTTelLogEntry::readFromStream: Could not identify event type\n");
        break;
    }
    return n;
}

int E080487a8Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write((unsigned char)m_48);
    switch (m_48) {
    case 0:
        n += s.write(m_12);
        n += s.write(m_40);
        n += s.write(m_44);
        break;
    case 1:
        n += s.write(m_16);
        n += s.write(m_20);
        n += s.write(m_24);
        n += s.write(m_28);
        n += s.write(m_32);
        n += s.write(m_36);
        break;
    default:
        if (ircTraceLevel > 0)
            ircTrace("CGIrcBTTelLogEntry::writeToStream: Could not identify event type\n");
        break;
    }
    return n;
}

E080487a8Fields &E080487a8Fields::operator=(const E080487a8Fields &o)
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
    }
    return *this;
}

int E0804883cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    n += s.read(m_16);
    n += s.read(m_17);
    n += s.read(m_18);
    n += s.read(m_19);
    n += s.read(m_20);
    n += s.read(m_24);
    n += s.read(m_28, 5);
    n += s.read(m_32);
    n += s.read(m_36, m_32);
    return n;
}

int E0804883cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    n += s.write(m_16);
    n += s.write(m_17);
    n += s.write(m_18);
    n += s.write(m_19);
    n += s.write(m_20);
    n += s.write(m_24);
    n += s.write(m_28, 5);
    n += s.write(m_32);
    n += s.write(m_36, m_32);
    return n;
}

E0804883cFields &E0804883cFields::operator=(const E0804883cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_17 = o.m_17;
        m_18 = o.m_18;
        m_19 = o.m_19;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
    }
    return *this;
}

int E080488d8Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    unsigned char b;
    int t;
    if (ircFileVersion4 == 0) {
        n += s.read(t);
        m_80 = t;
    } else {
        m_80 = 0;
    }
    switch (m_80) {
    case 0:
        n += s.read(m_12);
        n += s.read(m_16);
        n += s.read(t);
        m_20 = t;
        n += s.read(t);
        m_24 = t;
        n += s.read(t);
        m_28 = t;
        break;
    case 1:
        n += s.read(m_32);
        n += s.read(m_36);
        n += s.read(m_37);
        n += s.read(m_38);
        n += s.read(m_39);
        n += s.read(b);
        if (b == 1)
            m_40 = 1;
        else
            m_40 = 0;
        n += s.read(b);
        if (b == 1)
            m_44 = 1;
        else
            m_44 = 0;
        n += s.read(b);
        if (b == 1)
            m_48 = 1;
        else
            m_48 = 0;
        n += s.read(b);
        if (b == 1)
            m_52 = 1;
        else
            m_52 = 0;
        n += s.read(m_56);
        n += s.read(m_57);
        n += s.read(b);
        if (b == 1)
            m_60 = 1;
        else
            m_60 = 0;
        n += s.read(b);
        if (b == 1)
            m_64 = 1;
        else
            m_64 = 0;
        n += s.read(b);
        if (b == 1)
            m_68 = 1;
        else
            m_68 = 0;
        n += s.read(m_72);
        n += s.read(b);
        if (b == 1)
            m_76 = 1;
        else
            m_76 = 0;
        break;
    default:
        if (ircTraceLevel > 0)
            ircTrace("CGIrcMapInfoLogEntry::readFromStream: Could not identify event type\n");
        break;
    }
    return n;
}

int E080488d8Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    unsigned char b;
    n += s.write(m_80);
    switch (m_80) {
    case 0:
        n += s.write(m_12);
        n += s.write(m_16);
        n += s.write(m_20);
        n += s.write(m_24);
        n += s.write(m_28);
        break;
    case 1:
        n += s.write(m_32);
        n += s.write(m_36);
        n += s.write(m_37);
        n += s.write(m_38);
        n += s.write(m_39);
        if (m_40)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        if (m_44)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        if (m_48)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        if (m_52)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        n += s.write(m_56);
        n += s.write(m_57);
        if (m_60)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        if (m_64)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        if (m_68)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        n += s.write(m_72);
        if (m_76)
            b = 1;
        else
            b = 0;
        n += s.write(b);
        break;
    default:
        if (ircTraceLevel > 0)
            ircTrace("CGIrcMapInfoLogEntry::WriteToStream: Could not identify event type\n");
        break;
    }
    return n;
}

E080488d8Fields &E080488d8Fields::operator=(const E080488d8Fields &o)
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
        m_37 = o.m_37;
        m_38 = o.m_38;
        m_39 = o.m_39;
        m_40 = o.m_40;
        m_44 = o.m_44;
        m_48 = o.m_48;
        m_52 = o.m_52;
        m_56 = o.m_56;
        m_57 = o.m_57;
        m_60 = o.m_60;
        m_64 = o.m_64;
        m_68 = o.m_68;
        m_72 = o.m_72;
        m_76 = o.m_76;
        m_80 = o.m_80;
    }
    return *this;
}

int E0804896cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    unsigned char t;
    n += s.read(t);
    m_136 = t;
    switch (m_136) {
    case 0:
        n += s.read(m_10);
        n += s.read(m_11);
        break;
    case 1:
        n += s.read(m_12);
        n += s.read(m_16);
        break;
    case 2:
        n += s.read(m_20);
        break;
    case 3:
        n += s.read(m_24);
        break;
    case 4:
        n += s.read(m_28);
        n += s.read(m_32);
        n += s.read(m_36);
        n += s.read(m_40);
        n += s.read(m_44);
        n += s.read(m_48);
        break;
    case 5:
        n += s.read(m_52);
        n += s.read(m_56);
        n += s.read(t);
        m_60 = t;
        break;
    case 6:
        n += s.read(m_64);
        break;
    case 7:
        n += s.read(m_68.m_0);
        n += s.read(m_68.m_4);
        n += s.read(m_68.m_5);
        break;
    case 8:
        n += s.read(m_76);
        break;
    case 9:
        n += s.read(m_80);
        n += s.read(m_84);
        n += s.read(m_88);
        n += s.read(m_92);
        n += s.read(m_96);
        n += s.read(m_100);
        n += s.read(m_104);
        break;
    case 10:
        n += s.read(m_108);
        n += s.read(m_112);
        n += s.read(m_116);
        break;
    case 11:
        n += s.read(m_120);
        break;
    case 12:
        n += s.read(m_124);
        n += s.read(m_125);
        n += s.read(m_128);
        n += s.read(m_132);
        break;
    default:
        if (ircTraceLevel > 0)
            ircTrace("CGIrcNavLogEntry::readFromStream: Could not identify event type\n");
        break;
    }
    return n;
}

int E0804896cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write((unsigned char)m_136);
    switch (m_136) {
    case 0:
        n += s.write(m_10);
        n += s.write(m_11);
        break;
    case 1:
        n += s.write(m_12);
        n += s.write(m_16);
        break;
    case 2:
        n += s.write(m_20);
        break;
    case 3:
        n += s.write(m_24);
        break;
    case 4:
        n += s.write(m_28);
        n += s.write(m_32);
        n += s.write(m_36);
        n += s.write(m_40);
        n += s.write(m_44);
        n += s.write(m_48);
        break;
    case 5:
        n += s.write(m_52);
        n += s.write(m_56);
        n += s.write((unsigned char)m_60);
        break;
    case 6:
        n += s.write(m_64);
        break;
    case 7:
        n += s.write(m_68.m_0);
        n += s.write(m_68.m_4);
        n += s.write(m_68.m_5);
        break;
    case 8:
        n += s.write(m_76);
        break;
    case 9:
        n += s.write(m_80);
        n += s.write(m_84);
        n += s.write(m_88);
        n += s.write(m_92);
        n += s.write(m_96);
        n += s.write(m_100);
        n += s.write(m_104);
        break;
    case 10:
        n += s.write(m_108);
        n += s.write(m_112);
        n += s.write(m_116);
        break;
    case 11:
        n += s.write(m_120);
        break;
    case 12:
        n += s.write(m_124);
        n += s.write(m_125);
        n += s.write(m_128);
        n += s.write(m_132);
        break;
    default:
        if (ircTraceLevel > 0)
            ircTrace("CGIrcNavLogEntry::WriteToStream: Could not identify event type\n");
        break;
    }
    return n;
}

E0804896cFields &E0804896cFields::operator=(const E0804896cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_11 = o.m_11;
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
        m_76 = o.m_76;
        m_80 = o.m_80;
        m_84 = o.m_84;
        m_88 = o.m_88;
        m_92 = o.m_92;
        m_96 = o.m_96;
        m_100 = o.m_100;
        m_104 = o.m_104;
        m_108 = o.m_108;
        m_112 = o.m_112;
        m_116 = o.m_116;
        m_120 = o.m_120;
        m_124 = o.m_124;
        m_125 = o.m_125;
        m_128 = o.m_128;
        m_132 = o.m_132;
        m_136 = o.m_136;
    }
    return *this;
}

int E08048a2cFields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_11);
    n += s.read(m_12);
    n += s.read(m_13);
    n += s.read(m_14);
    n += s.read(m_15);
    n += s.read(m_16);
    n += s.read(m_17);
    n += s.read(m_18);
    for (unsigned int i = 0; i < 10; i++) {
        n += s.read(m_19[i].m_0);
        n += s.read(m_19[i].m_1);
    }
    return n;
}

int E08048a2cFields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_11);
    n += s.write(m_12);
    n += s.write(m_13);
    n += s.write(m_14);
    n += s.write(m_15);
    n += s.write(m_16);
    n += s.write(m_17);
    n += s.write(m_18);
    for (unsigned int i = 0; i < 10; i++) {
        n += s.write(m_19[i].m_0);
        n += s.write(m_19[i].m_1);
    }
    return n;
}

E08048a2cFields &E08048a2cFields::operator=(const E08048a2cFields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        ircMemcpy(&m_10, &o.m_10, 29);
    }
    return *this;
}

E08048bb0Fields &E08048bb0Fields::operator=(const E08048bb0Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_12 = o.m_12;
        m_16 = o.m_16;
    }
    return *this;
}

int E08048bb0Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    m_16.clear();
    if (ircFileVersion3 == 0) {
        unsigned char c;
        n += s.read(c);
        m_16.reserve(c);
        for (int i = 0; i < c; i++) {
            unsigned short v;
            n += s.read(v);
            m_16.append(v);
        }
    }
    return n;
}

int E08048bb0Fields::write(IrcStream &s)
{
    unsigned char c = m_16.count();
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    n += s.write(c);
    for (int i = 0; i < c; i++)
        n += s.write(m_16[i]);
    return n;
}

int E08047e74Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    n += s.read(m_13);
    n += s.read(m_14);
    n += s.read(m_15);
    n += s.read(m_16);
    for (unsigned int i = 0; i < 14; i++) {
        unsigned char t;
        n += s.read(t);
        m_24[i] = t;
    }
    n += s.read(m_20);
    return n;
}

int E08047e74Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    n += s.write(m_13);
    n += s.write(m_14);
    n += s.write(m_15);
    n += s.write(m_16);
    for (unsigned int i = 0; i < 14; i++)
        n += s.write((unsigned char)m_24[i]);
    n += s.write(m_20);
    return n;
}

E08047e74Fields &E08047e74Fields::operator=(const E08047e74Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_10 = o.m_10;
        m_12 = o.m_12;
        m_13 = o.m_13;
        m_14 = o.m_14;
        m_15 = o.m_15;
        m_16 = o.m_16;
        m_20 = o.m_20;
        ircMemcpy(m_24, o.m_24, 14);
    }
    return *this;
}

int E08047ef4Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_10);
    n += s.read(m_12);
    n += s.read(m_13);
    n += s.read(m_14);
    n += s.read(m_15);
    n += s.read(m_16);
    for (unsigned int i = 0; i < 14; i++) {
        unsigned char t;
        n += s.read(t);
        m_24[i] = t;
    }
    n += s.read(m_20);
    return n;
}

int E08047ef4Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_10);
    n += s.write(m_12);
    n += s.write(m_13);
    n += s.write(m_14);
    n += s.write(m_15);
    n += s.write(m_16);
    for (unsigned int i = 0; i < 14; i++)
        n += s.write((unsigned char)m_24[i]);
    n += s.write(m_20);
    return n;
}

int E08046f00Fields::read(IrcStream &s)
{
    int n = CGIrcLogEntry::read(*(CGIrcStream *)&s);
    n += s.read(m_12);
    return n;
}

int E08046f00Fields::write(IrcStream &s)
{
    int n = CGIrcLogEntry::write(*(CGIrcStream *)&s);
    n += s.write(m_12);
    return n;
}

E08046f00Fields &E08046f00Fields::operator=(const E08046f00Fields &o)
{
    if (this != &o) {
        CGIrcLogEntry::operator=(o);
        m_12 = o.m_12;
    }
    return *this;
}
