/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CDVDTestResultC1Etiiitt=0x085e1910 _ZN26CDVDTestResultNotificationC1ERK14CDVDTestResult=0x085e1aac _ZN26CDVDTestResultNotificationD1Ev=0x085e1ac4 _ZN15CDVDTestTimeoutC1Ei=0x085e193e _ZN27CDVDTestTimeoutNotificationC1ERK15CDVDTestTimeout=0x085e1a4c _ZN27CDVDTestTimeoutNotificationD1Ev=0x085e1a5e __udivsi3_i4=0x0804a33c __fpscr_values=0x09a61230 _ZN13CDVDTestBlockC1Ev=0x085e18cc _ZN13CDVDTestBlockC1Efhi=0x085e18b4 */
#include "CDiagDVDTestExecuteJob.h"

enum { STATUS_FINISHED = 1 };

extern const CHBTraceInfo traceReportResult __asm__("d_09ce1df8");
extern const CHBTraceInfo traceAbort __asm__("d_09ce1e04");
extern const CHBTraceInfo traceFinish __asm__("d_09ce1e10");
extern const CHBTraceInfo traceStartTest __asm__("d_09ce1e28");
extern const CHBTraceInfo traceExecute __asm__("d_09ce1e40");
extern const char sFile[] __asm__("s_09593970");
extern const char sStatus[] __asm__("s_095939d4");
extern const char sMinRate[] __asm__("s_095939f4");
extern const char sMaxRate[] __asm__("s_09593a14");
extern const char sAverageRate[] __asm__("s_09593a34");
extern const char sDefectBlocks[] __asm__("s_09593a58");
extern const char sCountBlocks[] __asm__("s_09593a7c");
extern const char sError[] __asm__("s_09593aa0");
extern const char sFinished[] __asm__("s_09593aa8");
extern const char sExtended[] __asm__("s_09593b44");
extern const char sShort[] __asm__("s_09593b60");
extern const char sDevice[] __asm__("s_09593b78");
extern const char sCantOpen[] __asm__("s_09593b84");
extern const char sStatError[] __asm__("s_09593b98");
extern const char sBlockSize[] __asm__("s_09593bac");
extern const char sCapacity[] __asm__("s_09593bc8");
extern const char sNoMedia[] __asm__("s_09593be4");
extern const char sExecute[] __asm__("s_09593c10");

struct CDVDTestTimeout {
    CDVDTestTimeout(int ms);
    int m_ms;
};

class CDVDTestTimeoutNotification {
public:
    CDVDTestTimeoutNotification(const CDVDTestTimeout &timeout);
    ~CDVDTestTimeoutNotification();
    void send() __asm__("FUN_085e2b60");

private:
    int m_0;
};

struct QnxStat {
    int m_0[13];
    unsigned st_blocksize;
    int st_nblocks;
    int m_60[3];
};

struct QnxQtime {
    unsigned long long cycles_per_sec;
};

struct QnxSyspage {
    int m_0[8];
    unsigned short qtime_off;
};

extern QnxSyspage *syspage_ptr __asm__("d_09a610f4");
extern "C" int *errnoLocation() __asm__("FUN_0804acc0");
extern "C" int statFile(const char *path, QnxStat *st) __asm__("FUN_08049264");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CDVDTestResult::CDVDTestResult(unsigned short status, int minRate, int maxRate, int averageRate, unsigned short defectBlocks, unsigned short countBlocks)
    : m_status(status),
      m_minRate(minRate),
      m_maxRate(maxRate),
      m_averageRate(averageRate),
      m_defectBlocks(defectBlocks),
      m_countBlocks(countBlocks)
{
}

CDVDTestBlock::CDVDTestBlock(float time, unsigned char flags, int value) : m_time(time), m_flags(flags), m_8(value)
{
}

CDVDTestBlock::CDVDTestBlock() : m_time(0.0f)
{
    m_flags = 0;
    m_8 = 0;
}

void CDiagDVDTestExecuteJob::reportResult()
{
    CHBTrace trace(&traceReportResult);
    trace.info(sStatus, m_status);
    trace.info(sMinRate, m_minRate);
    trace.info(sMaxRate, m_maxRate);
    trace.info(sAverageRate, m_averageRate);
    trace.info(sDefectBlocks, m_defectBlocks);
    trace.info(sCountBlocks, m_countBlocks);
    CDVDTestResultNotification notification(CDVDTestResult(m_status, m_minRate, m_maxRate, m_averageRate, m_defectBlocks, m_countBlocks));
    notification.send();
}

void CDiagDVDTestExecuteJob::abortTest(const CHBString &text, const int &error, unsigned short status)
{
    CHBTrace trace(&traceAbort);
    if (trace.isEnabled(2))
        trace.critical(sError, text.c_str(), error);
    m_status = status;
    m_defectBlocks = m_countBlocks = m_160 = 0;
    m_minRate = m_averageRate = m_maxRate = 0;
    reportResult();
    m_position = -1;
}

static inline int isBetween(unsigned rate, unsigned limit)
{
    return rate < limit && rate != 0;
}

int CDiagDVDTestExecuteJob::finishTest()
{
    CHBTrace trace(&traceFinish);
    unsigned total = 0;
    m_minRate = 65535;
    m_maxRate = 0;
    for (int i = 0; i < m_countBlocks; i++) {
        unsigned rate = (unsigned)(m_blocks.at(i).m_time * (1.0f / 1024.0f));
        total += rate;
        if (isBetween(rate, m_minRate))
            m_minRate = rate;
        if (rate > m_maxRate)
            m_maxRate = rate;
        if (m_blocks.at(i).m_flags >> 2 & 1)
            m_defectBlocks += 1;
    }
    m_averageRate = total / m_countBlocks;
    trace.info(sFinished);
    m_status = STATUS_FINISHED;
    m_160 = 0;
    reportResult();
    m_position = -1;
    return 1;
}

int CDiagDVDTestExecuteJob::startTest()
{
    CHBTrace trace(&traceStartTest);
    {
        CDVDTestTimeoutNotification notification(CDVDTestTimeout(40000));
        notification.send();
    }
    if (m_mode == 2) {
        trace.info(sExtended);
        m_range.m_skippedBlocks = 0;
    } else {
        trace.info(sShort);
        m_range.m_skippedBlocks = 400;
    }
    m_range.m_blocksPerStep = 5;
    m_range.m_start = 0;
    m_range.m_end = 0;
    int failed;
    if ((failed = m_file->open(CHBString(sDevice), 0x8080) ^ 1)) {
        m_error = *errnoLocation();
        abortTest(CHBString(sCantOpen) + CHBString(sDevice), m_error, 17);
        return 1;
    }
    QnxStat st;
    if (statFile(sDevice, &st) == -1) {
        m_error = *errnoLocation();
        abortTest(CHBString(sStatError), m_error, 17);
        return 1;
    }
    m_range.m_blockSize = st.st_blocksize;
    m_range.m_size = (long long)st.st_nblocks * (unsigned long long)st.st_blocksize;
    m_range.m_capacity = m_range.m_size / 524288;
    trace.info(sBlockSize, 512);
    trace.info(sCapacity, m_range.m_capacity);
    if (m_range.m_blocksPerStep > m_range.m_capacity) {
        abortTest(CHBString(sNoMedia), (int)(m_range.m_size / 1024), 16);
        return 1;
    }
    m_range.m_end = m_range.m_capacity;
    m_range.m_blocksPerRead = 524288 / m_range.m_blockSize;
    m_cyclesPerSecond = reinterpret_cast<QnxQtime *>((char *)syspage_ptr + syspage_ptr->qtime_off)->cycles_per_sec;
    m_position = m_range.m_start;
    if (m_countBlocks != 0)
        hbAssertFailed(221, sFile);
    return 0;
}

int CDiagDVDTestExecuteJob::execute()
{
    CHBTrace trace(&traceExecute);
    trace.info(sExecute);
    int result;
    if (m_position == (unsigned long long)-1)
        result = startTest();
    else if (m_position < m_range.m_end)
        result = readBlocks(m_position);
    else
        result = finishTest();
    return result;
}
