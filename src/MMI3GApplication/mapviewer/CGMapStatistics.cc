/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -DCHBSTRING_INLINE_COMPARE_ASSIGN */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 memcpy=0x08049910 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 __udivdi3=0x0804c428 __udivdi3_i4=0x0804c428 _ZN15CGMapZoomLevelsC1Ei=0x08d36164 _ZN19CHBThreadInfoVectorC1Ev=0x08082190 _ZN19CHBThreadInfoVectorC1ERKS_=0x08082240 _ZN19CHBThreadInfoVectorD1Ev=0x08082274 _ZN19CHBPerformanceCheckC1Ev=0x09244ae4 _ZN10CHBCpuLoadC1EPF19CHBThreadInfoVectorvEtt=0x08081314 _ZN15CGMapStatisticsC1Ev=0x0935c144 */
#include "CGMapStatistics.h"
#include "CHBTrace.h"

CHBThreadInfoVector hbThreadList() __asm__("FUN_0806b250");
CHBTimeSpan splitTime(unsigned long long nanoseconds) __asm__("FUN_09244a4c");

extern const CHBTraceInfo tracePrint __asm__("d_09d8bd20");
extern const char textZoomLevel[] __asm__("s_09a16288");
extern const char textIndex[] __asm__("s_09a162a0");
extern const char textProcess[] __asm__("s_09a162a8");
extern const char textSystemProcess[] __asm__("s_09a162b0");
extern const char textThread[] __asm__("s_09a162c0");
extern const char textSystemThread[] __asm__("s_09a162c8");
extern const char textThreadName[] __asm__("s_09a162d0");
extern const char textCpuTime[] __asm__("s_09a162f8");
extern const char textProcessName[] __asm__("s_09a16308");
extern const char textEmpty[] __asm__("s_09a16320");
extern const char formatIndex[] __asm__("s_09a16324");
extern const char formatThread[] __asm__("s_09a1632c");
extern const char formatProcess[] __asm__("s_09a16334");
extern const char formatThreadName[] __asm__("s_09a1633c");
extern const char formatCpuTime[] __asm__("s_09a16344");
extern const char formatProcessName[] __asm__("s_09a1634c");
extern const char textSpace[] __asm__("s_09a16354");
extern const char emphasisEnd[] __asm__("s_09a16358");
extern const char emphasisBegin[] __asm__("s_09a16364");
extern const char formatIdlePercent[] __asm__("s_09a1637c");
extern const char formatIdleTime[] __asm__("s_09a1639c");
extern const char formatTotalTime[] __asm__("s_09a163b8");
extern const char formatExecutionTime[] __asm__("s_09a163d8");
extern const char textSeparator[] __asm__("s_09a163f8");
extern const char textColumns[] __asm__("s_09a16480");
extern const char msgIdleTime[] __asm__("s_09a16508");
extern const char formatRow[] __asm__("s_09a16520");
extern const char msgText[] __asm__("s_09a16558");
extern const char formatRunWithTotal[] __asm__("s_09a1655c");
extern const char formatRun[] __asm__("s_09a165bc");
extern const char textLine[] __asm__("s_09a165fc");

CGMapStatistics::CGMapStatistics()
    : m_zoomLevels(15), m_zoomLevel(-1), m_24(-1), m_28(1), m_cpuLoad(0, 256, 0), m_352(0), m_elapsed(0),
      m_printedElapsed(0), m_cpuPercent(0.0f), m_startTime(0), m_stopTime(0), m_isActive(0), m_view(0)
{
    m_cpuLoad.restartTotal();
    m_idleTime.m_seconds = m_idleTime.m_nanoseconds = m_idleTime.m_milliseconds = m_idleTime.m_microseconds = 0;
    m_totalTime.m_seconds = m_totalTime.m_nanoseconds = m_totalTime.m_milliseconds = m_totalTime.m_microseconds = 0;
}

void CGMapStatistics::clear()
{
    m_threads = hbThreadList();
}

inline int isShown(int all, unsigned milliseconds)
{
    if (all)
        return 1;
    return milliseconds;
}

void CGMapStatistics::exportThreads(CHBThreadInfoVector &threads, int all, const char *title)
{
    CHBString text;
    int zoomLevel = (int)mapStatistics.zoom();
    mapTestReport.begin(title);
    text.format(textZoomLevel, zoomLevel);
    mapTestReport.beginTable(8, text.c_str());
    mapTestReport.addCell(textIndex);
    mapTestReport.addCell(textProcess);
    mapTestReport.addCell(textSystemProcess);
    mapTestReport.addCell(textThread);
    mapTestReport.addCell(textSystemThread);
    mapTestReport.addCell(textThreadName);
    mapTestReport.addCell(textCpuTime);
    mapTestReport.addCell(textProcessName);
    mapTestReport.endHeader();
    CHBThreadInfoVector list(threads);
    unsigned milliseconds;
    unsigned total = 0;
    int row = 1;
    for (int i = 0; i < list.count(); ++i) {
        CHBString cell;
        CHBThreadInfo &thread = list.at(i);
        if (m_threads.count() != 0)
            milliseconds = (thread.m_cpuTime - m_threads.at(i).m_cpuTime + 999999) / 1000000;
        else
            milliseconds = thread.m_cpuTime / 1000000;
        total += milliseconds;
        if (isShown(all, milliseconds)) {
            mapTestReport.beginRow();
            cell = CHBString(textEmpty);
            cell.format(formatIndex, row++);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatThread, thread.m_nodeId);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatProcess, thread.m_processId);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatThread, thread.m_id);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatThread, thread.m_threadId);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatThreadName, thread.m_name);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatCpuTime, milliseconds);
            mapTestReport.addCell(cell.c_str());
            cell = CHBString(textEmpty);
            cell.format(formatProcessName, thread.m_processName);
            mapTestReport.addCell(cell.c_str());
            mapTestReport.endRow();
        }
    }
    mapTestReport.beginRow();
    mapTestReport.endThreads();
    mapTestReport.addCell(textSpace);
    mapTestReport.addCell(textSpace);
    text.format(formatIdlePercent, emphasisBegin, m_cpuPercent, emphasisEnd);
    mapTestReport.addCell(text.c_str());
    text.format(formatIdleTime, emphasisBegin, m_idleTime.m_seconds, m_idleTime.m_milliseconds,
                m_idleTime.m_microseconds, emphasisEnd);
    mapTestReport.addCell(text.c_str());
    mapTestReport.addCell(textSpace);
    text.format(formatTotalTime, emphasisBegin, m_totalTime.m_seconds, m_totalTime.m_milliseconds,
                m_totalTime.m_microseconds, emphasisEnd);
    mapTestReport.addCell(text.c_str());
    text.format(formatExecutionTime, emphasisBegin, total, emphasisEnd);
    mapTestReport.addCell(text.c_str());
    mapTestReport.addCell(textSpace);
    mapTestReport.endRow();
    mapTestReport.endTable();
    mapTestReport.end(0);
}

inline void append(CHBString &text, const char *other)
{
    if (*other)
        text += other;
}

void CGMapStatistics::print(int all, int isExported, int isTotal, const char *title)
{
    CHBTrace trace(&tracePrint);
    trace.info(textSeparator);
    trace.info(textColumns);
    trace.info(textSeparator);
    int zoomLevel = (int)zoom();
    if (isTotal == 1) {
        m_printedElapsed = m_elapsed;
        m_totalTime = splitTime(m_elapsed);
        m_idleTime = splitTime(m_stopTime - m_startTime);
        trace.info(msgIdleTime, m_idleTime.m_seconds, m_idleTime.m_milliseconds, m_idleTime.m_microseconds);
    }
    CHBThreadInfoVector threads(hbThreadList());
    unsigned total = 0;
    for (int i = 0; i < threads.count(); ++i) {
        CHBString row;
        CHBThreadInfo &thread = threads.at(i);
        unsigned milliseconds;
        if (m_threads.count() != 0)
            milliseconds = (thread.m_cpuTime - m_threads.at(i).m_cpuTime + 999999) / 1000000;
        else
            milliseconds = thread.m_cpuTime / 1000000;
        total += milliseconds;
        unsigned nodeId = thread.m_nodeId;
        unsigned processId = thread.m_processId;
        unsigned id = thread.m_id;
        unsigned threadId = thread.m_threadId;
        const char *name = thread.m_name;
        const char *processName = thread.m_processName;
        row.format(formatRow, zoomLevel, nodeId, processId, id, threadId, name, milliseconds, processName);
        if (all)
            trace.info(msgText, row.c_str());
        else if (milliseconds)
            trace.info(msgText, row.c_str());
    }
    trace.info(textSeparator);
    CHBString text;
    if (isTotal == 1)
        text.format(formatRunWithTotal, total, m_cpuPercent, m_totalTime.m_seconds, m_totalTime.m_milliseconds,
                    m_totalTime.m_microseconds);
    else
        text.format(formatRun, total, m_cpuPercent);
    append(text, textLine);
    trace.info(msgText, text.c_str());
    if (isExported == 1)
        exportThreads(threads, all, title);
    m_threads = threads;
}
