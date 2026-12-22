/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */

struct CHBTraceInfo;

struct CHBTraceRecord {
    unsigned char m_level;
    const char *m_text;
    unsigned m_time;
    int m_process;
    int m_thread;
    const CHBTraceInfo *m_info;
};

void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08082e60");
const char *hbTraceLevelName(int level) __asm__("FUN_0807ac04");
void hbTraceToSystemLog(CHBTraceRecord *record) __asm__("FUN_0807acbc");

extern const char sRecord[] __asm__("s_093d5640");

void hbTraceToSystemLog(CHBTraceRecord *record)
{
    int severity = 5;
    switch (record->m_level) {
    case 4:
    case 8:
    case 64:
        severity = 5;
        break;
    case 32:
        severity = 4;
        break;
    case 2:
        severity = 3;
        break;
    default:
        break;
    }
    hbLog(0, severity, sRecord, hbTraceLevelName(record->m_level), record->m_time, record->m_process, record->m_thread,
          record->m_text);
}
