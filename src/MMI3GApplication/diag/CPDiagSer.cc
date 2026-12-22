/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPDiagSerTimerC1EPv=0x08094968 _ZN14CPDiagSerTimerD1Ev=0x08094ab4 _ZN14CPDiagSerTimernwEj=0x0807e738 _ZN17CWorkerThreadInfoC1Ev=0x085e4fac _ZN17CWorkerThreadInfoD1Ev=0x085e4fc4 _ZdlPv=0x0807e414 _Znaj=0x0807e760 sscanf=0x0804b4d8 */
#include "CPDiagSer.h"

enum { RESULT_STOPPED = 2, OPEN_FLAGS = 2178, LINE_SIZE = 513, TIMER_PERIOD = 100 };

extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0") __attribute__((const));
extern "C" int openFile(const char *name, int flags, ...) __asm__("FUN_0804cc5c");
extern "C" int closeFile(int file) __asm__("FUN_0804d12c");
extern "C" int runCommand(const char *command) __asm__("FUN_085d08d4");
extern "C" const char *errorText(int error) __asm__("FUN_080491bc");
extern "C" void *openPipe(const char *command, const char *mode) __asm__("FUN_093cac20");
extern "C" int closePipe(void *pipe) __asm__("FUN_093caea0");
extern "C" char *readLine(char *text, int size, void *file) __asm__("FUN_080497a4");
extern "C" char *findText(const char *text, const char *part) __asm__("FUN_0804ae2c");
extern "C" char *findChar(const char *text, int c) __asm__("FUN_0804a550");
extern "C" char *copyText(char *to, const char *from) __asm__("FUN_08048cd0");
extern "C" int sscanf(const char *text, const char *format, ...);
void joinThread(unsigned short thread) __asm__("FUN_080836a4");
unsigned short startReadThread(const CWorkerThreadInfo &info, const char *name) __asm__("FUN_085e5998");
unsigned short startWriteThread(const CWorkerThreadInfo &info, const char *name) __asm__("FUN_085e59c0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceStopTest __asm__("d_09ce1f54");
extern const CHBTraceInfo traceGetIpodPid __asm__("d_09ce1f30");
extern const CHBTraceInfo traceStartTest __asm__("d_09ce1f60");
extern const char sRestarting[] __asm__("s_09594a20");
extern const char sRestarted[] __asm__("s_09594a3c");
extern const char sCheckIpod[] __asm__("s_09594ad8");
extern const char sPidinArg[] __asm__("s_09594afc");
extern const char sReadText[] __asm__("s_09594b08");
extern const char sNoPidin[] __asm__("s_09594b0c");
extern const char sIoFsMedia[] __asm__("s_09594b28");
extern const char sIpod[] __asm__("s_09594b34");
extern const char sPidFormat[] __asm__("s_09594b3c");
extern const char sIoFsMediaPath[] __asm__("s_09594b40");
extern const char sRememberCommand[] __asm__("s_09594b54");
extern const char sSourceFile[] __asm__("s_09594d24");
extern const char sOpening[] __asm__("s_09594d34");
extern const char sFileHandle[] __asm__("s_09594d54");
extern const char sStartingRead[] __asm__("s_09594d8c");
extern const char sReadThread[] __asm__("s_09594da4");
extern const char sStartingWrite[] __asm__("s_09594db0");
extern const char sWriteThread[] __asm__("s_09594dc8");
extern const char sStartingTimer[] __asm__("s_09594dd8");

void CPDiagSer::requestStopTest()
{
    int result = 0;
    CHBTrace trace(&traceStopTest);
    if (m_timer == 0)
        return;
    m_timer->stop();
    delete m_timer;
    m_timer = 0;
    m_listener.disconnect();
    joinThread(m_readThread);
    joinThread(m_writeThread);
    if (m_file > 0)
        closeFile(m_file);
    m_file = 0;
    responseResult(RESULT_STOPPED);
    if (m_command) {
        trace.info(sRestarting, m_command);
        result = runCommand(m_command);
        trace.info(sRestarted, result, *__get_errno_ptr(), errorText(*__get_errno_ptr()));
        delete m_command;
        m_command = 0;
    }
}

int CPDiagSer::getIpodPid()
{
    CHBTrace trace(&traceGetIpodPid);
    trace.info(sCheckIpod);
    int pid = -1;
    void *pipe = openPipe(sPidinArg, sReadText);
    if (!pipe) {
        trace.info(sNoPidin);
        pid = -2;
    } else {
        char line[LINE_SIZE];
        while (readLine(line, LINE_SIZE, pipe)) {
            if (findText(line, sIoFsMedia) && findText(line, sIpod)) {
                m_command = new char[LINE_SIZE];
                sscanf(line, sPidFormat, &pid);
                const char *path = findText(line, sIoFsMediaPath);
                copyText(m_command, path);
                *findChar(m_command, '\n') = 0;
                trace.info(sRememberCommand, m_command);
            }
        }
    }
    closePipe(pipe);
    return pid;
}

void CPDiagSer::requestStartTest()
{
    CHBTrace trace(&traceStartTest);
    if (m_timer)
        return;
    m_listener.connect();
    m_receivedCount = 0;
    m_missedCount = 0;
    m_answered = 0;
    if (trace.isEnabled(64))
        trace.debug(sOpening, m_device.c_str());
    m_file = openFile(m_device.c_str(), OPEN_FLAGS);
    if (trace.isEnabled(64))
        trace.debug(sFileHandle, m_file);
    CWorkerThreadInfo info;
    info.m_file = m_file;
    info.m_text = m_text;
    info.m_device = m_device;
    trace.info(sStartingRead);
    m_readThread = startReadThread(info, sReadThread);
    trace.info(sStartingWrite);
    m_writeThread = startWriteThread(info, sWriteThread);
    trace.info(sStartingTimer);
    if (m_timer) {
        hbAssertFailed(181, sSourceFile);
    } else {
        m_timer = new CPDiagSerTimer(&m_timerListener);
        m_timer->start(TIMER_PERIOD, -1);
    }
}
