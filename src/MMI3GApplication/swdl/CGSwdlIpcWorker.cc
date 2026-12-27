/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGSwdlIpcWorkerD1Ev=0x08fa5f40 _ZTV15CGSwdlIpcWorker=0x0994d84c _ZN11CWorkerBaseC2Ev=0x08c781e8 _ZN15CGSwdlIpcWorkerC1EPiS0_RK9CHBStringh=0x08fa626c _ZN13CHBIpcMessageC1Ev=0x08fa6760 _ZN13CHBIpcMessageC1ERKS_=0x08fa6788 _ZN13CHBIpcMessageD1Ev=0x08fa67a0 _ZN31CGSwdlIpcWorkerNotificationDataC1E13CHBIpcMessage=0x08fa5e64 _ZN31CGSwdlIpcWorkerNotificationDataD1Ev=0x08fa5e8c memset=0x0804b7cc memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSwdlIpcWorker.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

struct fd_set {
    unsigned m_bits[8];
};

struct timeval {
    int tv_sec;
    int tv_usec;
};

extern "C" void *memset(void *destination, int value, unsigned size);
int hbSelect(int count, fd_set *read, fd_set *write, fd_set *except, timeval *timeout) __asm__("FUN_086e91e8");
int ipcOpen(const char *name, int flags) __asm__("FUN_093bd108");
int ipcWait(int handle, int timeout) __asm__("FUN_093bd510");
int ipcRead(int handle, void *buffer, int size) __asm__("FUN_093bd184");

extern const CHBTraceInfo traceInit __asm__("d_09d77ff0");
extern const CHBTraceInfo traceExecute __asm__("d_09d77ffc");
extern const char msgInit[] __asm__("s_0994d8a4");
extern const char msgRetryOpen[] __asm__("s_0994d8e8");
extern const char msgWaitAvailable[] __asm__("s_0994d914");
extern const char msgOpened[] __asm__("s_0994d934");
extern const char fileName[] __asm__("s_0994d95c");
extern const char msgReadFailed[] __asm__("s_0994d970");
extern const char msgReadBytes[] __asm__("s_0994d9a4");
extern const char msgAvailable[] __asm__("s_0994d9d4");

struct IpcRequest {
    unsigned char m_length;
    unsigned char m_code;
};

extern const IpcRequest openRequest __asm__("d_0994d95a");

enum { WorkerContinue = 10 };

class CHBEvent {
public:
    virtual ~CHBEvent();
    virtual void vf08();
    virtual void post();
};

class CGSwdlIpcWorkerNotificationData {
public:
    CGSwdlIpcWorkerNotificationData(CHBIpcMessage message);
    ~CGSwdlIpcWorkerNotificationData();

private:
    unsigned char m_message[256];
};

CHBEvent *createNotificationEvent(const CGSwdlIpcWorkerNotificationData &data) __asm__("FUN_08fa6094");

CGSwdlIpcWorker::CGSwdlIpcWorker(int *handle, int *available, const CHBString &channel, unsigned char headerLength)
    : m_handle(handle)
    , m_available(available)
    , m_open(0)
    , m_channel(channel)
    , m_headerLength(headerLength)
{
    memset(m_buffer, 0, sizeof(m_buffer));
    init();
}

static inline int isIpcReady(int handle, int timeout)
{
    if (ipcWait(handle, timeout) > 0)
        return 1;
    return 0;
}

void CGSwdlIpcWorker::init()
{
    CHBTrace trace(&traceInit);
    trace.info(msgInit, *m_handle, *m_available, m_channel.c_str());
    swdlDebugLog(msgInit, *m_handle, *m_available, m_channel.c_str());
    if (*m_handle == -1) {
        *m_handle = ipcOpen(m_channel.c_str(), 2);
        trace.info(msgRetryOpen);
        swdlDebugLog(msgRetryOpen);
        hbSleep(100);
        return;
    }
    if (!*m_available) {
        *m_available = isIpcReady(*m_handle, 2000);
        trace.info(msgWaitAvailable);
        swdlDebugLog(msgWaitAvailable);
        hbSleep(100);
        return;
    }
    m_open = 1;
    trace.info(msgOpened, *m_handle);
    swdlDebugLog(msgOpened, *m_handle);
    CHBIpcMessage message;
    IpcRequest request = openRequest;
    message.set(&request.m_code, request.m_length, 1);
    createNotificationEvent(CGSwdlIpcWorkerNotificationData(message))->post();
}

int CGSwdlIpcWorker::execute()
{
    CHBTrace trace(&traceExecute);
    if (!m_open) {
        init();
        return 0;
    }
    if (*m_available) {
        fd_set handles;
        memset(&handles, 0, sizeof(handles));
        handles.m_bits[(unsigned)*m_handle / 32] |= 1 << ((unsigned)*m_handle % 32);
        timeval timeout;
        timeout.tv_sec = 2;
        timeout.tv_usec = 0;
        int ready = hbSelect(*m_handle + 1, &handles, 0, 0, &timeout);
        if (ready == -1) {
            hbAssertFailed(99, fileName);
        } else if (ready > 0) {
            CHBIpcMessage message;
            int count = ipcRead(*m_handle, m_buffer, 254);
            if (count > 0 && m_buffer[0] + m_headerLength == count) {
                message.set(m_buffer, count, 0);
                createNotificationEvent(CGSwdlIpcWorkerNotificationData(message))->post();
            } else {
                trace.info(msgReadFailed, count, m_buffer[0] + m_headerLength);
                swdlDebugLog(msgReadFailed, count, m_buffer[0] + m_headerLength);
                trace.info(msgReadBytes, count, m_buffer[0], m_buffer[1], m_buffer[2], m_buffer[3], m_buffer[4]);
                swdlDebugLog(msgReadBytes, count, m_buffer[0], m_buffer[1], m_buffer[2], m_buffer[3], m_buffer[4]);
            }
        }
    } else {
        trace.info(msgAvailable, 0);
        swdlDebugLog(msgAvailable, *m_available);
    }
    return WorkerContinue;
}

void runIpcWorker(const CGSwdlIpcWorkerArguments &arguments, CHBThread *thread)
{
    CGSwdlIpcWorker worker(arguments.m_handle, arguments.m_available, *arguments.m_channel, *arguments.m_headerLength);
    thread->run(&worker);
}
