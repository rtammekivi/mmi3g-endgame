/* cflags: -gcc=3.4 -Os -fcheck-new -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 memcpy=0x08049910 _ZN15CSinkNumberListC1Ev=0x0835cd10 _ZN11CAudioTableC1Ev=0x0837d89c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioTable __asm__("d_09cd9514");
extern const unsigned audioChannelCount __asm__("d_094990e4");
extern const char fileAudioTable[] __asm__("s_094dfd6c");
extern const char msgSourceCount[] __asm__("s_094e0480");
extern const char msgRowMismatch[] __asm__("s_094e04cc");
extern const char msgNoCrossAction[] __asm__("s_094e0534");
extern const char msgNoSinkNumbers[] __asm__("s_094e0568");
extern const char msgInvalidSource[] __asm__("s_094dfd7c");
extern const char msgNoForeground[] __asm__("s_094dfdb8");
extern const char msgNoBackground[] __asm__("s_094dfe00");
extern const char msgGetCrossAction[] __asm__("s_094dfe48");
extern const char msgForegroundIndex[] __asm__("s_094dfe88");
extern const char msgBackgroundIndex[] __asm__("s_094dfec0");
extern const char msgHigherPriority[] __asm__("s_094dfef8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
const char *connectionName(const int &connection) __asm__("FUN_0837627c");

void *memcpy(void *, const void *, unsigned) __asm__("FUN_08049910");

enum { NO_MORE_SINKS = -1, INVALID_CROSS_ACTION = 2, TRACE_DEBUG = 64 };

struct SAudioTableRow {
    int m_id;
    int m_4;
    signed char m_priority;
    int m_12;
    unsigned m_sinks;
    int m_20[6];
    int m_crossSource;
    int m_48;
    int m_crossIndex;
};

struct SCrossActionRow {
    int m_source;
    const int *m_actions;
};

extern SAudioTableRow audioTable[] __asm__("d_09a336f4");
extern const SCrossActionRow crossActions[] __asm__("d_094a71ec");

class CSinkNumberList {
public:
    CSinkNumberList();
    ~CSinkNumberList();
    void append(const char &sink) __asm__("FUN_0832bf24");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CAudioTable {
public:
    CAudioTable();
    int getCrossAction(int foreground, int background) __asm__("FUN_0837d044");

private:
    char nextSink(unsigned sinks, int restart) __asm__("FUN_0837cf24");

    SAudioTableRow *m_rows;
    CSinkNumberList *m_sinks;
};

int CAudioTable::getCrossAction(int foreground, int background)
{
    int action = 0;
    CHBTrace trace(&traceAudioTable);
    if (audioChannelCount <= (unsigned)foreground || audioChannelCount <= (unsigned)background) {
        trace.error(msgInvalidSource);
    } else if (m_rows[foreground].m_id == -1) {
        trace.error(msgNoForeground);
        action = INVALID_CROSS_ACTION;
    } else if (m_rows[background].m_id == -1) {
        trace.error(msgNoBackground);
        action = INVALID_CROSS_ACTION;
    } else if (audioTable[foreground].m_priority <= audioTable[background].m_priority) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgGetCrossAction, connectionName(foreground), connectionName(background));
        int row = m_rows[foreground].m_crossIndex;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgForegroundIndex, row, connectionName(m_rows[foreground].m_crossSource));
        int column = m_rows[background].m_crossIndex;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgBackgroundIndex, column, connectionName(m_rows[background].m_crossSource));
        action = crossActions[row].m_actions[column];
    } else {
        trace.warning(msgHigherPriority);
        action = INVALID_CROSS_ACTION;
    }
    return action;
}

CAudioTable::CAudioTable()
{
    int sourceCount = 240;
    int source;
    unsigned char i;
    CHBTrace trace(&traceAudioTable);
    m_rows = new SAudioTableRow[audioChannelCount];
    i = 0;
    if (audioChannelCount != sourceCount)
        hbAssertFailed(80, fileAudioTable);
    if (audioChannelCount != sourceCount)
        trace.error(msgSourceCount, sourceCount, audioChannelCount);
    for (; i < (unsigned)sourceCount; i++) {
        if (audioTable[i].m_id != i)
            trace.error(msgRowMismatch, i);
        source = audioTable[i].m_id;
        int crossSource = audioTable[i].m_crossSource;
        SAudioTableRow &row = m_rows[source];
        row = audioTable[i];
        int index = 0;
        for (; index < sourceCount; index++) {
            if (crossSource == crossActions[index].m_source)
                break;
        }
        if (index < sourceCount)
            m_rows[source].m_crossIndex = index;
        else
            trace.error(msgNoCrossAction);
    }
    m_sinks = new CSinkNumberList[audioChannelCount];
    for (i = 0; i < (unsigned)sourceCount; i++) {
        char sink = nextSink(audioTable[i].m_sinks, 0);
        source = audioTable[i].m_id;
        while (sink != NO_MORE_SINKS) {
            m_sinks[source].append(sink);
            sink = nextSink(audioTable[i].m_sinks, 1);
        }
        if (m_sinks[source].count() == 0)
            trace.warning(msgNoSinkNumbers, i);
    }
}
