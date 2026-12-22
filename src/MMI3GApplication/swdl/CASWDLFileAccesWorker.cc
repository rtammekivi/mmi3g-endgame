/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_readTrace __asm__("d_09ce5460");
extern const CHBTraceInfo s_openTrace __asm__("d_09ce546c");
extern CHBString s_failedName __asm__("d_09ce545c");
extern int s_hasReadFailed __asm__("d_09a394e8");
extern int s_isReadBroken __asm__("d_09a394ec");
extern const char s_reading[] __asm__("s_095c9644");
extern const char s_simulateRead[] __asm__("s_095c9660");
extern const char s_simulateReadOnce[] __asm__("s_095c9674");
extern const char s_readInterrupted[] __asm__("s_095c9690");
extern const char s_readAgain[] __asm__("s_095c96b0");
extern const char s_read[] __asm__("s_095c96d4");
extern const char s_readError[] __asm__("s_095c96ec");
extern const char s_workerFile[] __asm__("s_095c96fc");
extern const char s_readFailed[] __asm__("s_095c9718");
extern const char s_opening[] __asm__("s_095c9728");
extern const char s_simulateOpen[] __asm__("s_095c9738");
extern const char s_simulateOpenOnce[] __asm__("s_095c9754");
extern const char s_noName[] __asm__("d_095c9774");
extern const char s_openInterrupted[] __asm__("s_095c9778");
extern const char s_openAgain[] __asm__("s_095c978c");
extern const char s_openFailed[] __asm__("s_095c97a0");
extern const char s_opened[] __asm__("s_095c97b0");

int *errorNumber() __asm__("FUN_0804acc0");
int readFile(int file, void *data, unsigned size) __asm__("FUN_0804af98");
int openFile(const char *name, int mode, ...) __asm__("FUN_0804cc5c");
int accessFile(const char *name, int mode, int isTraced) __asm__("FUN_086e8cf8");
int fileSize(int file) __asm__("FUN_0869aebc");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

struct CASWDLFileEventData {
    int m_0;
    unsigned m_position;
    int m_file;
    int m_state;
    int m_type;
    int m_job;
    int m_error;
    CASWDLString m_name;
};

class CASWDLFileEvent {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();
    void setName(const CASWDLString &name) { assignText(m_data.m_name, name); }
    int m_4[4];
    CASWDLFileEventData m_data;
};

CASWDLFileEvent *createEvent() __asm__("FUN_086d05b4");

struct CASWDLFileBlock {
    int m_file;
    char *m_data;
    unsigned m_size;
    int m_c[7];
    unsigned m_position;
};

struct CASWDLFileAccesWorker {
    int check(const CASWDLString *name) __asm__("FUN_086d050c");
    int read() __asm__("FUN_086d07fc");
    int write() __asm__("FUN_086d05e4");
    int m_0[13];
    int m_job;
    CHBString m_name;
    int *m_file;
    CASWDLFileBlock m_block;
};

int CASWDLFileAccesWorker::write()
{
    CHBTrace trace(&s_readTrace);
    unsigned size = m_block.m_size - m_block.m_position;
    if (size > 0x80000)
        size = 0x80000;
    trace.info(s_reading, m_block.m_position, size);
    int count = -1;
    if (check((CASWDLString *)((int *)this + 22))) {
        trace.warning(s_simulateRead);
        *errorNumber() = 0;
    } else if (check((CASWDLString *)((int *)this + 23)) && !s_hasReadFailed) {
        s_hasReadFailed = 1;
        trace.warning(s_simulateReadOnce);
        *errorNumber() = 0;
    } else {
        count = readFile(m_block.m_file, m_block.m_data + m_block.m_position, size);
    }
    int error = *errorNumber();
    if (count == -1 && error == 4) {
        trace.info(s_readInterrupted, count, size);
        return 1;
    }
    if (count == -1 && error == 11) {
        trace.info(s_readAgain, count, size);
        return 1;
    }
    trace.info(s_read, count, size);
    bool hasFailed = false;
    if (count == -1) {
        trace.error(s_readError, count, error);
        hasFailed = true;
    } else {
        if (count < 0)
            hbAssertFailed(294, s_workerFile);
        m_block.m_position += count;
    }
    CASWDLFileEvent *event = 0;
    if (m_block.m_position >= m_block.m_size) {
        event = createEvent();
        CASWDLFileEventData &data = event->m_data;
        data.m_type = 8;
        data.m_position = m_block.m_position;
        data.m_file = m_block.m_file;
        data.m_job = m_job;
    }
    if (hasFailed || s_isReadBroken) {
        if (!event)
            event = createEvent();
        trace.warning(s_readFailed, m_name.c_str());
        CASWDLFileEventData &data = event->m_data;
        data.m_error = error;
        data.m_state = 3;
        data.m_job = m_job;
    } else if (event) {
        event->m_data.m_state = 1;
    }
    if (event)
        event->send();
    return !hasFailed && !event;
}



int CASWDLFileAccesWorker::read()
{
    CHBTrace trace(&s_openTrace);
    if (trace.isEnabled(64))
        trace.debug(s_opening, m_name.c_str());
    if (check((CASWDLString *)((int *)this + 24))) {
        trace.warning(s_simulateOpen, m_name.c_str());
        *m_file = -1;
    } else if (check((CASWDLString *)((int *)this + 25)) && (s_failedName.isEmpty() || s_failedName != m_name)) {
        s_failedName = m_name;
        trace.warning(s_simulateOpenOnce, s_failedName.c_str());
        *m_file = -1;
    } else {
        s_failedName = s_noName;
        *m_file = openFile(m_name.c_str(), 128);
    }
    int error = *errorNumber();
    if (*m_file == -1 && error == 4) {
        if (trace.isEnabled(64))
            trace.debug(s_openInterrupted, m_name.c_str());
        return 1;
    }
    if (*m_file == -1 && error == 11) {
        if (trace.isEnabled(64))
            trace.debug(s_openAgain, m_name.c_str());
        return 1;
    }
    CASWDLFileEvent *event = createEvent();
    CASWDLFileEventData &data = event->m_data;
    data.m_job = m_job;
    data.m_type = 8;
    if (*m_file == -1) {
        trace.warning(s_openFailed, m_name.c_str());
        if (accessFile(m_name.c_str(), 0, 0))
            data.m_state = 2;
        else
            data.m_state = 3;
        data.m_error = error;
        event->setName(CASWDLString(m_name));
    } else {
        int size = fileSize(*m_file);
        if (trace.isEnabled(64)) {
            do {
                trace.debug(s_opened, m_name.c_str(), size, *m_file);
            } while (0);
        }
        data.m_state = 6;
        data.m_position = size;
        data.m_file = *m_file;
    }
    event->send();
    return 0;
}
