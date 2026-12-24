/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#pragma interface
#include "CNavTelegram.h"

struct SNavTelegramAddress {
    int m_values[7];
};

struct SDeadReckoningReport {
    unsigned short m_number;
    int m_time;
    short m_state;
    short m_quality;
    int m_distance;
    short m_heading;
    int m_values[13];
};

class CDeadReckoningWriter {
public:
    void begin(const SNavTelegramAddress *address, char *buffer, int size) __asm__("FUN_093878f0");
    int finish() __asm__("FUN_09387980");
    void put(int value, int bits) { m_stream.put(value, bits); }

private:
    enum { TextSize = 512 };

    char *m_buffer;
    int m_size;
    CNavBitStream m_stream;
    char m_last[TextSize];
    int m_lastLength;
    int m_number;
    int m_period;
    int m_headLength;
};

class CDeadReckoningTelegram {
public:
    virtual int encode(char *buffer, int size) __asm__("FUN_09374bc0");

private:
    SNavTelegramAddress m_address;
    CDeadReckoningWriter m_writer;
    const SDeadReckoningReport *m_report;
};

int CDeadReckoningTelegram::encode(char *buffer, int size)
{
    m_writer.begin(&m_address, buffer, size);
    m_writer.put(0, 7);
    m_writer.put(m_report->m_number, 14);
    m_writer.put(m_report->m_time, 14);
    m_writer.put(m_report->m_state, 14);
    m_writer.put(m_report->m_quality, 7);
    m_writer.put(m_report->m_distance, 28);
    m_writer.put(m_report->m_heading, 14);
    m_writer.put(m_report->m_values[0], 32);
    m_writer.put(m_report->m_values[9], 32);
    m_writer.put(m_report->m_values[10], 32);
    m_writer.put(m_report->m_values[1], 32);
    m_writer.put(m_report->m_values[2], 32);
    m_writer.put(m_report->m_values[3], 32);
    m_writer.put(m_report->m_values[4], 32);
    m_writer.put(m_report->m_values[5], 32);
    m_writer.put(m_report->m_values[6], 32);
    m_writer.put(m_report->m_values[7], 32);
    m_writer.put(m_report->m_values[8], 32);
    m_writer.put(m_report->m_values[11], 32);
    const int *last = &m_report->m_values[12];
    m_writer.put(*last, 32);
    return m_writer.finish();
}
