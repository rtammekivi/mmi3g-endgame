#ifndef GIRCLOGENTRYFIELDS_H
#define GIRCLOGENTRYFIELDS_H

#include "GIrcLogs.h"

void *ircMemcpy(void *d, const void *s, int n) __asm__("FUN_080424cc");

static inline unsigned int swap32(unsigned int x)
{
    return (x & 0xff) << 24 | (x & 0xff00) << 8 | (x & 0xff0000) >> 8 | x >> 24;
}

struct IrcBuffer {
    IrcBuffer &operator=(const IrcBuffer &o) __asm__("FUN_08068824");
    int write(const void *data, int size, int offset) __asm__("FUN_08068788");
    void *m_p;
};

class IrcStream {
public:
    int read(IrcBuffer &v, unsigned int n) __asm__("FUN_08046510");
    int write(const IrcBuffer &v, unsigned int n) __asm__("FUN_0804634c");
    int read(unsigned char &v) __asm__("FUN_080463cc");
    int read(char &v) __asm__("FUN_080463e2");
    int read(unsigned short &v) __asm__("FUN_080463f8");
    int read(int &v) __asm__("FUN_08046428");
    int read(unsigned int &v) __asm__("FUN_08046470");
    int read(long long &v) __asm__("FUN_080464b8");
    int read(CHBString &v) __asm__("FUN_08045fe0");
    int write(unsigned char v) __asm__("FUN_08046228");
    int write(char v) __asm__("FUN_08046246");
    int write(unsigned short v) __asm__("FUN_08046264");
    int write(int v) __asm__("FUN_0804628c");
    int write(unsigned int v) __asm__("FUN_080462cc");
    int write(long long v) __asm__("FUN_0804630c");
    int write(const CHBString &v) __asm__("FUN_08045f24");
};

struct CGIrcLogEntryHeader {
    unsigned int time;
    unsigned short source;
} __attribute__((packed, aligned(2)));

struct CGIrcLogEntryFields : CGIrcLogEntry {
    int read(IrcStream &s) __asm__("FUN_080620f4");
    int write(IrcStream &s) __asm__("FUN_080621bc");
    CGIrcLogEntryFields &operator=(const CGIrcLogEntryFields &o) __asm__("FUN_08062260");
    void set(const unsigned char *p) __asm__("FUN_08047f38");
    CGIrcLogEntryHeader &header() { return *(CGIrcLogEntryHeader *)&m_time; }
    unsigned int m_time;
    unsigned short m_source;
};

struct E08043d44Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08062484");
    int write(IrcStream &s) __asm__("FUN_080624cc");
    E08043d44Fields &operator=(const E08043d44Fields &o) __asm__("FUN_0806251c");
    unsigned short m_10;
    unsigned short m_12;
};

struct E080445ccFields : CGIrcLogEntryFields {
    E080445ccFields();
    ~E080445ccFields();
    int read(IrcStream &s) __asm__("FUN_080650c4");
    int write(IrcStream &s) __asm__("FUN_08065150");
    E080445ccFields &operator=(const E080445ccFields &o) __asm__("FUN_080651e4");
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

struct E08044d6cFields : CGIrcLogEntryFields {
    E08044d6cFields();
    ~E08044d6cFields();
    int read(IrcStream &s) __asm__("FUN_080637c0");
    int write(IrcStream &s) __asm__("FUN_08063838");
    E08044d6cFields &operator=(const E08044d6cFields &o) __asm__("FUN_080638b8");
    int m_12;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    unsigned char m_23;
};

struct E08044da4Fields : CGIrcLogEntryFields {
    E08044da4Fields();
    ~E08044da4Fields();
    int read(IrcStream &s) __asm__("FUN_08063914");
    int write(IrcStream &s) __asm__("FUN_0806396c");
    E08044da4Fields &operator=(const E08044da4Fields &o) __asm__("FUN_080639c8");
    int m_12;
    unsigned char m_16;
    unsigned char m_17;
};

struct E08046e1cFields : CGIrcLogEntryFields {
    E08046e1cFields();
    ~E08046e1cFields();
    int read(IrcStream &s) __asm__("FUN_08062ca0");
    int write(IrcStream &s) __asm__("FUN_08062ce8");
    E08046e1cFields &operator=(const E08046e1cFields &o) __asm__("FUN_08062d30");
    CHBString m_12;
    CHBString m_16;
};

struct E08046e78Fields : CGIrcLogEntryFields {
    E08046e78Fields();
    ~E08046e78Fields();
    int read(IrcStream &s) __asm__("FUN_08063c48");
    int write(IrcStream &s) __asm__("FUN_08063c84");
    E08046e78Fields &operator=(const E08046e78Fields &o) __asm__("FUN_08063cc0");
    unsigned char m_10;
};

struct E08046eb0Fields : CGIrcLogEntryFields {
    E08046eb0Fields();
    ~E08046eb0Fields();
    int read(IrcStream &s) __asm__("FUN_0806255c");
    int write(IrcStream &s) __asm__("FUN_080625d0");
    E08046eb0Fields &operator=(const E08046eb0Fields &o) __asm__("FUN_08062640");
    CHBString m_12;
    int m_16;
    int m_20;
    unsigned char m_24;
    char m_pad28[3];
    int m_28;
};

struct E080481d4Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08062900");
    int write(IrcStream &s) __asm__("FUN_0806296c");
    E080481d4Fields &operator=(const E080481d4Fields &o) __asm__("FUN_080629e8");
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    char m_pad16[2];
    long long m_16;
};

struct E0804823cFields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08062a44");
    int write(IrcStream &s) __asm__("FUN_08062a80");
    E0804823cFields &operator=(const E0804823cFields &o) __asm__("FUN_08062abc");
    unsigned short m_10;
};

struct E08048274Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08062af4");
    int write(IrcStream &s) __asm__("FUN_08062b30");
    E08048274Fields &operator=(const E08048274Fields &o) __asm__("FUN_08062b68");
    int m_12;
};

struct E080482ccFields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08062b98");
    int write(IrcStream &s) __asm__("FUN_08062bf0");
    E080482ccFields &operator=(const E080482ccFields &o) __asm__("FUN_08062c4c");
    CHBString m_12;
    unsigned char m_16;
    char m_pad20[3];
    CHBString m_20;
};

struct E08048364Fields : CGIrcLogEntryFields {
    CHBString m_12;
    unsigned char m_16;
    char m_pad20[3];
    CHBString m_20;
};

struct E080483d4Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08062d78");
    int write(IrcStream &s) __asm__("FUN_08062dc0");
    E080483d4Fields &operator=(const E080483d4Fields &o) __asm__("FUN_08062e10");
    unsigned char m_10;
    unsigned char m_11;
};

struct E0804840cFields : CGIrcLogEntryFields {
    E0804840cFields();
    ~E0804840cFields();
    int read(IrcStream &s) __asm__("FUN_08063098");
    int write(IrcStream &s) __asm__("FUN_080630ec");
    E0804840cFields &operator=(const E0804840cFields &o) __asm__("FUN_08063138");
    int m_12;
    int m_16;
    int m_20;
};

struct E08048444Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08063170");
    int write(IrcStream &s) __asm__("FUN_080631d4");
    E08048444Fields &operator=(const E08048444Fields &o) __asm__("FUN_08063234");
    int m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
};

struct E080484a8Fields : CGIrcLogEntryFields {
    E080484a8Fields();
    ~E080484a8Fields();
    int read(IrcStream &s) __asm__("FUN_0806328c");
    int write(IrcStream &s) __asm__("FUN_08063360");
    E080484a8Fields &operator=(const E080484a8Fields &o) __asm__("FUN_08063418");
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

struct E080484e0Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_0806348c");
    int write(IrcStream &s) __asm__("FUN_080634d8");
    E080484e0Fields &operator=(const E080484e0Fields &o) __asm__("FUN_08063528");
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

struct E08048530Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08063570");
    int write(IrcStream &s) __asm__("FUN_080635bc");
    E08048530Fields &operator=(const E08048530Fields &o) __asm__("FUN_0806360c");
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

struct E080486bcFields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08063b70");
    int write(IrcStream &s) __asm__("FUN_08063bb8");
    E080486bcFields &operator=(const E080486bcFields &o) __asm__("FUN_08063c08");
    unsigned char m_10;
    unsigned char m_11;
};

struct E080486f4Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08063df4");
    int write(IrcStream &s) __asm__("FUN_08063e40");
    E080486f4Fields &operator=(const E080486f4Fields &o) __asm__("FUN_08063e90");
    unsigned char m_10;
    char m_pad12[1];
    CHBString m_12;
};

struct E08048744Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_08063cf8");
    int write(IrcStream &s) __asm__("FUN_08063d4c");
    E08048744Fields &operator=(const E08048744Fields &o) __asm__("FUN_08063da0");
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
};

struct E08048910Fields : CGIrcLogEntryFields {
    int read(IrcStream &s) __asm__("FUN_0806476c");
    int write(IrcStream &s) __asm__("FUN_080647d0");
    E08048910Fields &operator=(const E08048910Fields &o) __asm__("FUN_08064830");
    int m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
};

struct E080489f4Fields : CGIrcLogEntryFields {
    E080489f4Fields();
    ~E080489f4Fields();
    int read(IrcStream &s) __asm__("FUN_08064e40");
    int write(IrcStream &s) __asm__("FUN_08064e94");
    E080489f4Fields &operator=(const E080489f4Fields &o) __asm__("FUN_08064edc");
    int m_12;
    int m_16;
};

struct E0804814cFields : CGIrcLogEntryFields {
    E0804814cFields();
    ~E0804814cFields();
    int read(IrcStream &s) __asm__("FUN_08062694");
    int write(IrcStream &s) __asm__("FUN_08062720");
    E0804814cFields &operator=(const E0804814cFields &o) __asm__("FUN_080627ac");
    int m_12;
    unsigned char m_16;
    int m_20;
};

struct E08048184Fields : CGIrcLogEntryFields {
    E08048184Fields();
    ~E08048184Fields();
    int read(IrcStream &s) __asm__("FUN_080627ec");
    int write(IrcStream &s) __asm__("FUN_08062850");
    E08048184Fields &operator=(const E08048184Fields &o) __asm__("FUN_080628bc");
    int m_12;
    unsigned char m_16;
    unsigned char m_17;
};

struct E08048580Fields : CGIrcLogEntryFields {
    E08048580Fields();
    ~E08048580Fields();
    int read(IrcStream &s) __asm__("FUN_08063654");
    int write(IrcStream &s) __asm__("FUN_080636c4");
    E08048580Fields &operator=(const E08048580Fields &o) __asm__("FUN_08063734");
    CHBString m_12[20];
    CHBString m_92[20];
    CHBString m_172[20];
};

struct E08048660Fields : CGIrcLogEntryFields {
    E08048660Fields();
    ~E08048660Fields();
    int read(IrcStream &s) __asm__("FUN_08063a0c");
    int write(IrcStream &s) __asm__("FUN_08063a9c");
    E08048660Fields &operator=(const E08048660Fields &o) __asm__("FUN_08063b18");
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
    CHBString m_28;
    int m_32;
};

struct E080487a8Fields : CGIrcLogEntryFields {
    E080487a8Fields();
    ~E080487a8Fields();
    int read(IrcStream &s) __asm__("FUN_08063ed8");
    int write(IrcStream &s) __asm__("FUN_08063fac");
    E080487a8Fields &operator=(const E080487a8Fields &o) __asm__("FUN_0806407c");
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    int m_48;
};

struct E0804883cFields : CGIrcLogEntryFields {
    E0804883cFields();
    ~E0804883cFields();
    int read(IrcStream &s) __asm__("FUN_08064110");
    int write(IrcStream &s) __asm__("FUN_080641cc");
    E0804883cFields &operator=(const E0804883cFields &o) __asm__("FUN_0806429c");
    CHBString m_12;
    unsigned char m_16;
    unsigned char m_17;
    unsigned char m_18;
    unsigned char m_19;
    int m_20;
    unsigned char m_24;
    IrcBuffer m_28;
    unsigned char m_32;
    IrcBuffer m_36;
};

struct E080488d8Fields : CGIrcLogEntryFields {
    E080488d8Fields();
    ~E080488d8Fields();
    int read(IrcStream &s) __asm__("FUN_08064338");
    int write(IrcStream &s) __asm__("FUN_08064530");
    E080488d8Fields &operator=(const E080488d8Fields &o) __asm__("FUN_080646b4");
    unsigned int m_12;
    unsigned int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    unsigned char m_36;
    unsigned char m_37;
    unsigned char m_38;
    unsigned char m_39;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    unsigned char m_56;
    unsigned char m_57;
    int m_60;
    int m_64;
    int m_68;
    unsigned char m_72;
    int m_76;
    int m_80;
};

struct E0804896cPart {
    unsigned int m_0;
    unsigned char m_4;
    unsigned char m_5;
};

struct E0804896cFields : CGIrcLogEntryFields {
    E0804896cFields();
    ~E0804896cFields();
    int read(IrcStream &s) __asm__("FUN_08064880");
    int write(IrcStream &s) __asm__("FUN_08064acc");
    E0804896cFields &operator=(const E0804896cFields &o) __asm__("FUN_08064d14");
    char m_10;
    char m_11;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    unsigned int m_28;
    unsigned int m_32;
    unsigned int m_36;
    unsigned int m_40;
    char m_44;
    CHBString m_48;
    int m_52;
    int m_56;
    int m_60;
    CHBString m_64;
    E0804896cPart m_68;
    unsigned int m_76;
    char m_80;
    unsigned int m_84;
    unsigned int m_88;
    unsigned int m_92;
    unsigned int m_96;
    unsigned int m_100;
    unsigned int m_104;
    char m_108;
    unsigned int m_112;
    int m_116;
    CHBString m_120;
    unsigned char m_124;
    unsigned char m_125;
    int m_128;
    int m_132;
    int m_136;
};

struct E08048a2cPair {
    char m_0;
    char m_1;
};

struct E08048a2cFields : CGIrcLogEntryFields {
    E08048a2cFields();
    ~E08048a2cFields();
    int read(IrcStream &s) __asm__("FUN_08064f10");
    int write(IrcStream &s) __asm__("FUN_08064fc4");
    E08048a2cFields &operator=(const E08048a2cFields &o) __asm__("FUN_08065088");
    char m_10;
    char m_11;
    char m_12;
    char m_13;
    char m_14;
    char m_15;
    char m_16;
    char m_17;
    char m_18;
    E08048a2cPair m_19[10];
};

struct IrcUShortList {
    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
    int count() const { return m_count; }
    unsigned short &operator[](int i) __asm__("FUN_08065308");
    IrcUShortList &operator=(const IrcUShortList &o) __asm__("FUN_080653f8");
    void append(const unsigned short &v) __asm__("FUN_08052d68");
    void resize(int n, const unsigned short &fill) __asm__("FUN_0806529c");
    void reserve(int n) __asm__("FUN_08048c00");
    void clear() { resize(0, 0); }
};

struct E08048bb0Fields : CGIrcLogEntryFields {
    E08048bb0Fields();
    ~E08048bb0Fields();
    int read(IrcStream &s) __asm__("FUN_08065488");
    int write(IrcStream &s) __asm__("FUN_0806533c");
    E08048bb0Fields &operator=(const E08048bb0Fields &o) __asm__("FUN_08065438");
    unsigned char m_10;
    unsigned short m_12;
    IrcUShortList m_16;
};

struct E08047e74Fields : CGIrcLogEntryFields {
    E08047e74Fields();
    ~E08047e74Fields();
    int read(IrcStream &s) __asm__("FUN_08062288");
    int write(IrcStream &s) __asm__("FUN_08062338");
    E08047e74Fields &operator=(const E08047e74Fields &o) __asm__("FUN_080623f8");
    unsigned short m_10;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    CHBString m_20;
    char m_24[14];
};

struct E08047ef4Fields : E08047e74Fields {
    E08047ef4Fields();
    ~E08047ef4Fields();
    int read(IrcStream &s) __asm__("FUN_08062f04");
    int write(IrcStream &s) __asm__("FUN_08062fb4");
};

struct E08046f00Fields : CGIrcLogEntryFields {
    E08046f00Fields();
    ~E08046f00Fields();
    int read(IrcStream &s) __asm__("FUN_08062e50");
    int write(IrcStream &s) __asm__("FUN_08062e8c");
    E08046f00Fields &operator=(const E08046f00Fields &o) __asm__("FUN_08062ec8");
    CHBString m_12;
};
#endif
