/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBTraceStreamC1Ev=0x08079f10 _ZN14CHBTraceStreamD1Ev=0x08079f44 _ZN15CHBTraceMessageC1Eiij=0x08079f84 _ZN15CHBTraceMessageD1Ev=0x08079f68 memset=0x0804b7cc */
#include "CHBTraceStream.h"

extern "C" void *memset(void *dst, int c, unsigned n);

struct CHBTraceInfo {
    const char *m_name;
    char m_4;
    unsigned char m_sinks;
    char m_6;
    short m_id;
};

struct CHBTraceRecord {
    char m_level;
    const char *m_text;
    unsigned m_time;
    int m_process;
    int m_thread;
    const CHBTraceInfo *m_info;
};

struct CHBTraceSink {
    void (*m_write)(CHBTraceRecord *record);
    int m_4;
};

struct CHBTraceLink {
    virtual void vf0();
    virtual void vf1();
    virtual void send(CHBTraceMessage *msg);

    int m_connected;
};

int hbThreadId() __asm__("FUN_08083014");

class CHBTracer {
public:
    void write(int level, const char *text, const CHBTraceInfo *info) __asm__("FUN_0807a238");
    void print(int level, unsigned short flags, const char *text) __asm__("FUN_0807a65c");
    void send(CHBTraceMessage *msg) __asm__("FUN_0807a1b0");

private:
    int m_0;
    int m_process;
    CHBTraceLink *m_link;
    int m_12;
    int m_16;
    CHBTraceSink m_sinks[4];
};

void CHBTracer::write(int level, const char *text, const CHBTraceInfo *info)
{
    CHBTraceRecord record;
    memset(&record, 0, sizeof(record));
    record.m_level = level;
    record.m_text = text;
    record.m_time = hbTraceTime();
    record.m_process = m_process;
    record.m_thread = hbThreadId();
    record.m_info = info;
    unsigned char sinks = info->m_sinks;
    int i = 0;
    for (unsigned char bit = 1; bit <= 8; bit <<= 1) {
        if (sinks & bit)
            m_sinks[i].m_write(&record);
        i++;
    }
}

void CHBTracer::print(int level, unsigned short flags, const char *text)
{
    if (m_link && m_link->m_connected) {
        CHBTraceMessage msg(38, level, 0);
        msg.m_stream.writeLong(hbTraceTime());
        msg.m_stream.writeLong(m_process);
        msg.m_stream.writeShort(flags);
        msg.m_stream.writeByte(1);
        msg.m_stream.writeByte(0);
        if (text)
            msg.m_stream.writeString(text, 40, 0);
        unsigned short length = msg.m_stream.m_size;
        msg.m_header[2] = length;
        msg.m_header[3] = length >> 8;
        send(&msg);
    }
}
