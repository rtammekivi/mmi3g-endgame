/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioTable __asm__("d_09cd9514");
extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const char msgInvalidSource[] __asm__("s_094e03cc");
extern const char msgSourceNotFound[] __asm__("s_094e0408");
extern const char msgNoSink[] __asm__("s_094e0444");

enum { ALL_SINKS = 31, NO_SINK = 32 };

struct SAudioTableRow {
    int m_id;
    int m_4[13];
};

class CSinkNumberList {
public:
    unsigned char &operator[](int index) __asm__("FUN_0835cd80");
    void append(const unsigned char &sink) __asm__("FUN_0832bf24");
    void resize(int count, const unsigned char &fill) __asm__("FUN_0837d72c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CAudioTable {
public:
    void getSinkNumbers(unsigned source, CSinkNumberList &sinks) __asm__("FUN_0837d794");

private:
    SAudioTableRow *m_rows;
    CSinkNumberList *m_sinks;
};

void CAudioTable::getSinkNumbers(unsigned source, CSinkNumberList &sinks)
{
    CHBTrace trace(&traceAudioTable);
    sinks.resize(0, 0);
    if (audioChannelCount <= source) {
        trace.warning(msgInvalidSource);
    } else if (m_rows[source].m_id == -1) {
        trace.error(msgSourceNotFound);
    } else if (m_sinks[source].count() <= 0) {
        trace.warning(msgNoSink);
    } else if (m_sinks[source][0] != ALL_SINKS && m_sinks[source][0] != NO_SINK) {
        for (unsigned char i = 0; i < m_sinks[source].count(); i++)
            sinks.append(m_sinks[source][i]);
    }
}
