/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN14CHBTraceStreamC1Ev=0x0806ccf8 _ZN14CHBTraceStreamD1Ev=0x0806cd2c _ZN15CHBTraceMessageC1Eiij=0x0806cd6c _ZN15CHBTraceMessageD1Ev=0x0806cd50 */
#include <stdio.h>

#include "CHBTraceStream.h"

struct CHBTraceInfo {
    const char *m_name;
    char m_4;
    unsigned char m_sinks;
    char m_6;
    unsigned short m_id;
};

struct CHBTraceRecord {
    unsigned char m_level;
    const char *m_text;
    unsigned m_time;
    int m_process;
    int m_thread;
    const CHBTraceInfo *m_info;
};

struct CHBTraceLink {
    virtual void vf0();

    int m_connected;
};

class CHBTracer {
public:
    void send(CHBTraceMessage *msg) __asm__("FUN_08068c04");

    int m_0;
    int m_process;
    CHBTraceLink *m_link;
};

CHBTracer *hbTracer() __asm__("FUN_08068e64");
const char *hbTraceLevelName(unsigned char level) __asm__("FUN_08069134");
void hbSlogf(int code, int severity, const char *fmt, ...) __asm__("FUN_0806b1dc");
void hbTraceToLink(CHBTraceRecord *record) __asm__("FUN_0806907c");
void hbTraceToConsole(CHBTraceRecord *record) __asm__("FUN_08069188");
void hbTraceToSlog(CHBTraceRecord *record) __asm__("FUN_080691ec");

enum { TRACE_ERROR = 2, TRACE_SCOPE_ENTER = 4, TRACE_SCOPE_LEAVE = 8, TRACE_WARNING = 32, TRACE_INFO = 64 };

void hbTraceToLink(CHBTraceRecord *record)
{
    CHBTraceLink *link = hbTracer()->m_link;
    if (link && link->m_connected) {
        CHBTraceMessage msg(17, record->m_level, 0);
        msg.m_stream.writeLong(record->m_time);
        msg.m_stream.writeLong(record->m_process);
        msg.m_stream.writeLong(record->m_thread);
        msg.m_stream.writeShort(0);
        msg.m_stream.writeShort(record->m_info->m_id);
        msg.m_stream.writeString(record->m_text, 400, 0);
        unsigned short length = msg.m_stream.m_size;
        msg.m_header[2] = length;
        msg.m_header[3] = length >> 8;
        hbTracer()->send(&msg);
    }
}

void hbTraceToConsole(CHBTraceRecord *record)
{
    FILE *file = stdout;
    if ((record->m_level == TRACE_WARNING || record->m_level == TRACE_ERROR) != 0)
        file = stderr;
    fprintf(file, "[%s]@%d (%d.%d): %s\n", hbTraceLevelName(record->m_level), record->m_time, record->m_process,
            record->m_thread, record->m_text);
}

void hbTraceToSlog(CHBTraceRecord *record)
{
    int severity = 5;
    switch (record->m_level) {
    case TRACE_SCOPE_ENTER:
    case TRACE_SCOPE_LEAVE:
        severity = 5;
    case TRACE_INFO:
        severity = 5;
        break;
    case TRACE_WARNING:
        severity = 4;
        break;
    case TRACE_ERROR:
        severity = 3;
        break;
    }
    hbSlogf(0, severity, "[%s]@%d (%d.%d): %s", hbTraceLevelName(record->m_level), record->m_time, record->m_process,
            record->m_thread, record->m_text);
}
