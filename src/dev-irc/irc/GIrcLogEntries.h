#ifndef GIRCLOGENTRIES_H
#define GIRCLOGENTRIES_H

#include "GIrcLogs.h"
#include "CHBBuffer.h"
#include "CHBString.h"

struct E08047e74 : CGIrcLogEntry {
    E08047e74();
    virtual int read(CGIrcStream &s);
    ~E08047e74();
    E08047e74 &operator=(const E08047e74 &e);
    static const int s_logId;
    char m_pad0[16];
    CHBString m_s20;
    char m_data[16];
};

struct E08043d44 : CGIrcLogEntry {
    E08043d44();
    virtual int read(CGIrcStream &s);
    ~E08043d44();
    E08043d44 &operator=(const E08043d44 &e);
    static const int s_logId;
    char m_data[12];
};

struct E08046eb0 : CGIrcLogEntry {
    E08046eb0();
    virtual int read(CGIrcStream &s);
    ~E08046eb0();
    E08046eb0 &operator=(const E08046eb0 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    char m_data[16];
};

struct E0804814c : CGIrcLogEntry {
    E0804814c();
    virtual int read(CGIrcStream &s);
    ~E0804814c();
    E0804814c &operator=(const E0804814c &e);
    static const int s_logId;
    char m_data[20];
};

struct E08048184 : CGIrcLogEntry {
    E08048184();
    virtual int read(CGIrcStream &s);
    ~E08048184();
    E08048184 &operator=(const E08048184 &e);
    static const int s_logId;
    char m_data[16];
};

struct E080481d4 : CGIrcLogEntry {
    E080481d4();
    virtual int read(CGIrcStream &s);
    ~E080481d4();
    E080481d4 &operator=(const E080481d4 &e);
    static const int s_logId;
    char m_data[20];
};

struct E0804823c : CGIrcLogEntry {
    E0804823c();
    virtual int read(CGIrcStream &s);
    ~E0804823c();
    E0804823c &operator=(const E0804823c &e);
    static const int s_logId;
    char m_data[8];
};

struct E08048274 : CGIrcLogEntry {
    E08048274();
    virtual int read(CGIrcStream &s);
    ~E08048274();
    E08048274 &operator=(const E08048274 &e);
    static const int s_logId;
    char m_data[12];
};

struct E080482cc : CGIrcLogEntry {
    E080482cc();
    virtual int read(CGIrcStream &s);
    ~E080482cc();
    E080482cc &operator=(const E080482cc &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    char m_pad1[4];
    CHBString m_s20;
};

struct E08046e1c : CGIrcLogEntry {
    E08046e1c();
    virtual int read(CGIrcStream &s);
    ~E08046e1c();
    E08046e1c &operator=(const E08046e1c &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    CHBString m_s16;
};

struct E080483d4 : CGIrcLogEntry {
    E080483d4();
    virtual int read(CGIrcStream &s);
    ~E080483d4();
    E080483d4 &operator=(const E080483d4 &e);
    static const int s_logId;
    char m_data[8];
};

struct E0804840c : CGIrcLogEntry {
    E0804840c();
    virtual int read(CGIrcStream &s);
    ~E0804840c();
    E0804840c &operator=(const E0804840c &e);
    static const int s_logId;
    char m_data[20];
};

struct E08048444 : CGIrcLogEntry {
    E08048444();
    virtual int read(CGIrcStream &s);
    ~E08048444();
    E08048444 &operator=(const E08048444 &e);
    static const int s_logId;
    char m_pad0[12];
    CHBString m_s16;
    CHBString m_s20;
    CHBString m_s24;
};

struct E080484a8 : CGIrcLogEntry {
    E080484a8();
    virtual int read(CGIrcStream &s);
    ~E080484a8();
    E080484a8 &operator=(const E080484a8 &e);
    static const int s_logId;
    char m_data[72];
};

struct E080484e0 : CGIrcLogEntry {
    E080484e0();
    virtual int read(CGIrcStream &s);
    ~E080484e0();
    E080484e0 &operator=(const E080484e0 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
};

struct E08048530 : CGIrcLogEntry {
    E08048530();
    virtual int read(CGIrcStream &s);
    ~E08048530();
    E08048530 &operator=(const E08048530 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
};

struct E08048580 : CGIrcLogEntry {
    E08048580();
    virtual int read(CGIrcStream &s);
    ~E08048580();
    E08048580 &operator=(const E08048580 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12[20];
    CHBString m_s92[20];
    CHBString m_s172[20];
};

struct E08044d6c : CGIrcLogEntry {
    E08044d6c();
    virtual int read(CGIrcStream &s);
    ~E08044d6c();
    E08044d6c &operator=(const E08044d6c &e);
    static const int s_logId;
    char m_data[20];
};

struct E08044da4 : CGIrcLogEntry {
    E08044da4();
    virtual int read(CGIrcStream &s);
    ~E08044da4();
    E08044da4 &operator=(const E08044da4 &e);
    static const int s_logId;
    char m_data[16];
};

struct E08048660 : CGIrcLogEntry {
    E08048660();
    virtual int read(CGIrcStream &s);
    ~E08048660();
    E08048660 &operator=(const E08048660 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    char m_pad1[12];
    CHBString m_s28;
    char m_data[4];
};

struct E080486bc : CGIrcLogEntry {
    E080486bc();
    virtual int read(CGIrcStream &s);
    ~E080486bc();
    E080486bc &operator=(const E080486bc &e);
    static const int s_logId;
    char m_data[8];
};

struct E08046e78 : CGIrcLogEntry {
    E08046e78();
    virtual int read(CGIrcStream &s);
    ~E08046e78();
    E08046e78 &operator=(const E08046e78 &e);
    static const int s_logId;
    char m_data[8];
};

struct E08048744 : CGIrcLogEntry {
    E08048744();
    virtual int read(CGIrcStream &s);
    ~E08048744();
    E08048744 &operator=(const E08048744 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    CHBString m_s16;
    CHBString m_s20;
};

struct E080486f4 : CGIrcLogEntry {
    E080486f4();
    virtual int read(CGIrcStream &s);
    ~E080486f4();
    E080486f4 &operator=(const E080486f4 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
};

struct E080487a8 : CGIrcLogEntry {
    E080487a8();
    virtual int read(CGIrcStream &s);
    ~E080487a8();
    E080487a8 &operator=(const E080487a8 &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    CHBString m_s16;
    CHBString m_s20;
    CHBString m_s24;
    CHBString m_s28;
    CHBString m_s32;
    CHBString m_s36;
    CHBString m_s40;
    CHBString m_s44;
    char m_data[4];
};

struct E0804883c : CGIrcLogEntry {
    E0804883c();
    virtual int read(CGIrcStream &s);
    ~E0804883c();
    E0804883c &operator=(const E0804883c &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    char m_pad16[12];
    CHBBuffer m_b28;
    char m_pad32[4];
    CHBBuffer m_b36;
};

struct E08048bb0 : CGIrcLogEntry {
    E08048bb0();
    virtual int read(CGIrcStream &s);
    ~E08048bb0();
    E08048bb0 &operator=(const E08048bb0 &e);
    static const int s_logId;
    char m_data[28];
};

struct E080488d8 : CGIrcLogEntry {
    E080488d8();
    virtual int read(CGIrcStream &s);
    ~E080488d8();
    E080488d8 &operator=(const E080488d8 &e);
    static const int s_logId;
    char m_data[80];
};

struct E08048910 : CGIrcLogEntry {
    E08048910();
    virtual int read(CGIrcStream &s);
    ~E08048910();
    E08048910 &operator=(const E08048910 &e);
    static const int s_logId;
    char m_pad0[16];
    CHBString m_s20;
    CHBString m_s24;
};

struct E0804896c : CGIrcLogEntry {
    E0804896c();
    virtual int read(CGIrcStream &s);
    ~E0804896c();
    E0804896c &operator=(const E0804896c &e);
    static const int s_logId;
    char m_pad0[8];
    CHBString m_s12;
    CHBString m_s16;
    CHBString m_s20;
    CHBString m_s24;
    char m_pad1[20];
    CHBString m_s48;
    char m_pad2[12];
    CHBString m_s64;
    char m_pad3[52];
    CHBString m_s120;
    char m_data[16];
};

struct E080489f4 : CGIrcLogEntry {
    E080489f4();
    virtual int read(CGIrcStream &s);
    ~E080489f4();
    E080489f4 &operator=(const E080489f4 &e);
    static const int s_logId;
    char m_data[16];
};

struct E08048a2c : CGIrcLogEntry {
    E08048a2c();
    virtual int read(CGIrcStream &s);
    ~E08048a2c();
    E08048a2c &operator=(const E08048a2c &e);
    static const int s_logId;
    char m_data[36];
};

struct E080445cc : CGIrcLogEntry {
    E080445cc();
    virtual int read(CGIrcStream &s);
    ~E080445cc();
    E080445cc &operator=(const E080445cc &e);
    static const int s_logId;
    char m_data[28];
};

struct E08051b08 : E080481d4 {
    E08051b08();
    virtual int read(CGIrcStream &s);
    ~E08051b08();
    E08051b08 &operator=(const E08051b08 &e);
    static const int s_logId;

};

struct E08048364 : E080482cc {
    E08048364();
    virtual int read(CGIrcStream &s);
    ~E08048364();
    E08048364 &operator=(const E08048364 &e);
    static const int s_logId;

};

struct E0804801c : E08043d44 {
    E0804801c();
    virtual int read(CGIrcStream &s);
    ~E0804801c();
    E0804801c &operator=(const E0804801c &e);
    static const int s_logId;

};

struct E08051cbc : E08046eb0 {
    E08051cbc();
    virtual int read(CGIrcStream &s);
    ~E08051cbc();
    E08051cbc &operator=(const E08051cbc &e);
    static const int s_logId;

};

struct E08047ef4 : E08047e74 {
    E08047ef4();
    virtual int read(CGIrcStream &s);
    ~E08047ef4();
    E08047ef4 &operator=(const E08047ef4 &e);
    static const int s_logId;

};

#endif
