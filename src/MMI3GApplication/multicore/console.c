/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: slogf=0x0804b660 snprintf=0x080492f0 vsnprintf=0x08049d70 TraceEvent=0x0804b9c4 getpid=0x0804968c memcpy=0x08049910 open=0x0804cc5c writev=0x08048ec8 __get_errno_ptr=0x0804acc0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 delay=0x0804be08 ClockTime_r=0x0804cbec _syspage_ptr=0x09a610f4 __divdi3_i4=0x0804ab70 */
typedef __builtin_va_list va_list;

typedef struct {
    int m_count;
    unsigned m_owner;
} pthread_mutex_t;

struct iovec {
    void *iov_base;
    unsigned iov_len;
};

struct qtime_entry {
    unsigned long long cycles_per_sec;
    unsigned long long nsec_tod_adjust;
    volatile unsigned long long nsec;
    unsigned long nsec_inc;
};

struct syspage_entry {
    char m_0[32];
    unsigned short m_qtime;
};

enum { CLOCK_MONOTONIC = 2 };
enum { O_WRONLY = 1, O_NONBLOCK = 0x80 };
enum { EPERM = 1, EAGAIN = 11, EINVAL = 22, EDEADLK = 45 };
enum { TRACE_USER_STRING = 0x30000020, TRACE_CONSOLE = 2100 };

extern struct syspage_entry *_syspage_ptr;
int ClockTime_r(int clock, const unsigned long long *set, unsigned long long *get);
int TraceEvent(int mode, ...);
unsigned delay(unsigned milliseconds);
int *__get_errno_ptr(void) __attribute__((const));
#define errno (*__get_errno_ptr())
int getpid(void);
void *memcpy(void *to, const void *from, unsigned size);
int open(const char *path, int flags, ...);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);
int slogf(int code, int severity, const char *format, ...);
int snprintf(char *buffer, unsigned size, const char *format, ...);
int vsnprintf(char *buffer, unsigned size, const char *format, va_list ap);
int writev(int fd, const struct iovec *vector, int count);

enum { BUFFER_COUNT = 100, BUFFER_SIZE = 255, VECTOR_COUNT = 200, END_MARKER = 0x12345678 };
enum { BUFFER_FREE, BUFFER_BUSY, BUFFER_QUEUED, BUFFER_INVALID };
enum { LOCK_VECTOR, LOCK_BUFFER, LOCK_COMMAND };

struct McBuffer {
    int state;
    char data[BUFFER_SIZE + 5];
    unsigned marker;
};

extern const char *mcRootName __asm__("d_09a32070");
extern unsigned mcRootLength __asm__("d_09a3248c");
extern unsigned mcDefaultLevel __asm__("d_09a324a8");
extern const char *mcProcName __asm__("d_09a3206c");
extern int mcProcNameLength __asm__("d_09a324a4");
extern char mcProcBuf[10] __asm__("d_09a6e3e0");
extern int mcModuleState[] __asm__("d_09a324c4");
extern const char *mcThreadNames[10] __asm__("d_09a758a0");
extern pthread_mutex_t mcVectorMutex __asm__("d_09a328c4");
extern pthread_mutex_t mcCommandMutex __asm__("d_09a328cc");
extern pthread_mutex_t mcBufferMutex __asm__("d_09a328d4");
extern pthread_mutex_t mcUnknownMutex __asm__("d_09a758cc");
extern struct McBuffer mcBuffers[BUFFER_COUNT] __asm__("d_09a6e3ec");
extern unsigned long mcBadVectors __asm__("d_09a32074");
extern unsigned long mcWriteIgnored __asm__("d_09a32078");
extern unsigned long mcWriteErrors __asm__("d_09a3207c");
extern unsigned long mcOpenErrors __asm__("d_09a32080");
extern unsigned long mcWriteCount __asm__("d_09a32084");
extern unsigned long mcOpenCount __asm__("d_09a32088");
extern int mcVecCount __asm__("d_09a32490");
extern unsigned mcLastFlush __asm__("d_09a32494");
extern unsigned mcFlushPeriod __asm__("d_09a32498");
extern int mcVecBytes __asm__("d_09a3249c");
extern int mcOutFd __asm__("d_09a324a0");
extern int mcOpenWarned __asm__("d_09a324ac");
extern unsigned mcLastWrite __asm__("d_09a324b0");
extern unsigned long mcNoBuffer __asm__("d_09a324b4");
extern unsigned long mcNoFreeFlushes __asm__("d_09a324b8");
extern unsigned long mcNoFree __asm__("d_09a324bc");
extern int mcNoFreeWarned __asm__("d_09a324c0");
extern struct iovec mcVec[] __asm__("d_09a6dd90");
extern unsigned long mcLengthHistogram[BUFFER_SIZE + 2] __asm__("d_09a74c9c");
extern unsigned long mcSentCount[] __asm__("d_09a750a0");
extern unsigned long mcSentBytes[] __asm__("d_09a754a0");
extern struct qtime_entry *mcQtime __asm__("d_09a758d4");

extern const char s_processId[] __asm__("d_09401b70");
extern const char s_unknownProcess[] __asm__("s_09401b74");
extern const char s_changeLevel[] __asm__("s_09401b7c");
extern const char s_defaultPath[] __asm__("s_09401ec8");
extern const char s_rootTooBig[] __asm__("s_09401ee8");
extern const char s_multi[] __asm__("s_09401f28");
extern const char s_openError[] __asm__("s_09401f34");
extern const char s_opened[] __asm__("s_09401f5c");
extern const char s_writeError[] __asm__("s_09401f84");
extern const char s_vectorOverflow[] __asm__("s_09401fbc");
extern const char s_ignoredVector[] __asm__("s_09401fe8");
extern const char s_wrongLength[] __asm__("s_0940201c");
extern const char s_ignoredBuffer[] __asm__("s_09402054");
extern const char s_invalidState[] __asm__("s_094022c8");
extern const char s_noFreeBuffers[] __asm__("s_09402300");
extern const char s_invalidIndex[] __asm__("s_0940232c");
extern const char s_invalidPointer[] __asm__("s_09402374");
extern const char s_invalidBuffer[] __asm__("s_094023e0");
extern const char s_notBusy[] __asm__("s_09402414");
extern const char s_lengthOverrun[] __asm__("s_0940244c");
extern const char s_markerOverrun[] __asm__("s_09402494");
extern const char s_ignoredLength[] __asm__("s_094024d8");
extern const char s_time[] __asm__("s_09402614");
extern const char s_threadId[] __asm__("s_09402624");
extern const char s_threadName[] __asm__("s_0940262c");
extern const char s_dataLost[] __asm__("s_09402634");
extern const char s_unknownLock[] __asm__("s_09402644");
extern const char s_lockAgain[] __asm__("s_09402664");
extern const char s_lockDeadlock[] __asm__("s_09402684");
extern const char s_lockInvalid[] __asm__("s_094026a8");
extern const char s_lockError[] __asm__("s_094026c8");
extern const char s_unlockNotOwner[] __asm__("s_094026e4");
extern const char s_unlockInvalid[] __asm__("s_09402708");
extern const char s_unlockError[] __asm__("s_0940272c");

int mcEnabled(char module, int level) __asm__("FUN_08180eb0");
const char *mcName(void) __asm__("FUN_08180ed4");
int mcSetDefault(unsigned level) __asm__("FUN_08180f50");
int mcNameLength(void) __asm__("FUN_08180f98");
void mcWriteQueued(void) __asm__("FUN_08180fb0");
void mcAddWriteVector(struct McBuffer *b, unsigned n) __asm__("FUN_081811b0");
void mcFlush(void) __asm__("FUN_08181360");
char *mcGetBuffer(void) __asm__("FUN_0818138c");
int mcBufferIndex(char *p) __asm__("FUN_08181500");
int mcLogBuffer(char module, unsigned char length, char *p) __asm__("FUN_081815ac");
void mcReleaseBuffers(void) __asm__("FUN_08181744");
void mcPut(char module, const char *fmt, va_list ap) __asm__("FUN_08181778");
void multicoreLogV(char module, int level, const char *fmt, va_list ap) __asm__("FUN_08181990");
unsigned mcThread(int tid) __asm__("FUN_081819dc");
pthread_mutex_t *mcMutex(unsigned which) __asm__("FUN_08181a00");
void mcLock(unsigned which) __asm__("FUN_08181a60");
void mcUnlock(unsigned which) __asm__("FUN_08181b70");
unsigned mcNow(void) __asm__("FUN_08181c10");

const char *mcName(void)
{
    if (mcProcName == 0) {
        int n = snprintf(mcProcBuf, sizeof mcProcBuf, s_processId, getpid());
        if (n < 0) {
            char unknown[7];
            memcpy(unknown, s_unknownProcess, sizeof unknown);
            mcProcName = unknown;
            mcProcNameLength = n = 6;
        } else {
            mcProcName = mcProcBuf;
            if (n > 9)
                n = 9;
            mcProcNameLength = n;
        }
    }
    return mcProcName;
}

int mcSetDefault(unsigned level)
{
    if (level > 3)
        return 0;
    mcDefaultLevel = level;
    slogf(10000, 4, s_changeLevel, mcName(), level);
    return 1;
}

static int openOutput(void)
{
    char path[64];
    const char *name = s_defaultPath;
    if (mcRootName != 0) {
        if (mcRootLength == 0 || mcRootLength + 12 > 64) {
            slogf(10000, 4, s_rootTooBig, mcName(), mcRootName,
                  mcRootLength);
            return 0;
        }
        memcpy(path, mcRootName, mcRootLength);
        memcpy(path + mcRootLength, s_multi, 12);
        name = path;
    }
    mcOutFd = open(name, O_WRONLY | O_NONBLOCK, 0200);
    mcOpenCount++;
    if (mcOutFd == -1) {
        int error = errno;
        mcOpenErrors++;
        if (mcOpenWarned == 0) {
            slogf(10000, 4, s_openError, mcName(), name, error);
            mcOpenWarned = 1;
        }
        return 0;
    }
    slogf(10000, 4, s_opened, mcName(), name, mcOutFd);
    mcOpenWarned = 0;
    return 1;
}

void mcWriteQueued(void)
{
    int tries = 0;
    int written;
    mcLastFlush = mcNow();
    if (mcVecCount == 0)
        return;
    if (mcOutFd == -1 && !openOutput()) {
        mcReleaseBuffers();
        mcVecBytes = 0;
        mcVecCount = 0;
        mcWriteIgnored++;
        return;
    }
    do {
        written = writev(mcOutFd, mcVec, mcVecCount);
        if (written != mcVecBytes) {
            int error = errno;
            tries++;
            slogf(10000, 4, s_writeError, mcName(), error, written,
                  mcVecBytes);
            mcWriteErrors++;
        }
    } while (tries < 10 && mcOutFd != -1 && written != mcVecBytes);
    mcReleaseBuffers();
    mcVecCount = 0;
    mcVecBytes = 0;
    mcWriteCount++;
}

static inline int hasLength(const unsigned char *data, unsigned n)
{
    if (n == data[1] + 2)
        return 1;
    return 0;
}

void mcAddWriteVector(struct McBuffer *b, unsigned n)
{
    if (b != 0 && n != 0) {
        char text[64];
        unsigned now = mcNow();
        unsigned length = n;
        unsigned char *data;
        if (length > sizeof text - 1)
            length = sizeof text - 1;
        memcpy(text, b->data + 2, length);
        text[length] = 0;
        data = (unsigned char *)b->data;
        TraceEvent(TRACE_USER_STRING, TRACE_CONSOLE, text);
        mcLock(LOCK_VECTOR);
        mcLastWrite = now;
        b->state = BUFFER_QUEUED;
        if (mcVecCount > VECTOR_COUNT + 1)
            slogf(10000, 4, s_vectorOverflow, mcName());
        else if (data == 0 || n <= 2) {
            mcBadVectors++;
            slogf(10000, 4, s_ignoredVector, mcName(), data, n);
        } else if (!hasLength(data, n)) {
            mcBadVectors++;
            slogf(10000, 4, s_wrongLength, mcName(), data, n, data[1]);
        } else {
            mcVec[mcVecCount].iov_base = data;
            mcVec[mcVecCount].iov_len = n;
            mcVecCount++;
            mcVecBytes += n;
        }
        if (now > mcFlushPeriod + mcLastFlush || mcVecCount > VECTOR_COUNT)
            mcWriteQueued();
        mcUnlock(LOCK_VECTOR);
    } else
        slogf(10000, 4, s_ignoredBuffer, mcName(), b, n);
}

char *mcGetBuffer(void)
{
    int i;
    int queued = 0;
    mcLock(LOCK_BUFFER);
    for (i = 0; i < BUFFER_COUNT; i++) {
        switch (mcBuffers[i].state) {
        case BUFFER_FREE:
            mcBuffers[i].state = BUFFER_BUSY;
            mcUnlock(LOCK_BUFFER);
            mcBuffers[i].marker = END_MARKER;
            mcNoFreeWarned = 0;
            return &mcBuffers[i].data[2];
        case BUFFER_QUEUED:
            queued = 1;
            break;
        case BUFFER_BUSY:
        case BUFFER_INVALID:
            break;
        default:
            mcBuffers[i].state = BUFFER_INVALID;
            slogf(10000, 4, s_invalidState, mcName(), i,
                  mcBuffers[i].state);
            break;
        }
    }
    mcNoFree++;
    if (queued) {
        mcFlush();
        mcNoFreeFlushes++;
    }
    for (i = 0; i < BUFFER_COUNT; i++)
        if (mcBuffers[i].state == BUFFER_INVALID)
            mcBuffers[i].state = BUFFER_FREE;
    for (i = 0; i < BUFFER_COUNT; i++) {
        if (mcBuffers[i].state == BUFFER_FREE) {
            mcBuffers[i].state = BUFFER_BUSY;
            mcUnlock(LOCK_BUFFER);
            mcBuffers[i].marker = END_MARKER;
            mcNoFreeWarned = 0;
            return &mcBuffers[i].data[2];
        }
    }
    mcUnlock(LOCK_BUFFER);
    if (mcNoFreeWarned == 0) {
        mcNoFreeWarned = 1;
        slogf(10000, 4, s_noFreeBuffers, mcName());
    }
    mcNoBuffer++;
    return 0;
}

int mcBufferIndex(char *p)
{
    int offset = p - (char *)mcBuffers;
    int index = offset / (int)sizeof(struct McBuffer);
    if (index < 0 || index >= BUFFER_COUNT) {
        slogf(10000, 4, s_invalidIndex, mcName(), p, offset,
              index);
        return -1;
    }
    if (&mcBuffers[index].data[2] != p) {
        slogf(10000, 4,
              s_invalidPointer,
              mcName(), p, index, &mcBuffers[index].data[2], &mcBuffers[index]);
        return -1;
    }
    return index;
}

int mcLogBuffer(char module, unsigned char length, char *p)
{
    unsigned n = length;
    int index = mcBufferIndex(p);
    if (index < 0) {
        slogf(10000, 4, s_invalidBuffer, mcName(), p);
        return 0;
    }
    if (mcBuffers[index].state != BUFFER_BUSY) {
        slogf(10000, 4, s_notBusy, mcName(), index,
              mcBuffers[index].state);
        return 0;
    }
    if (n > BUFFER_SIZE) {
        slogf(10000, 4, s_lengthOverrun, mcName(), n,
              BUFFER_SIZE);
        n = BUFFER_SIZE;
    }
    if (mcBuffers[index].marker != END_MARKER)
        slogf(10000, 4, s_markerOverrun, mcName(),
              mcBuffers[index].marker);
    if (n <= BUFFER_SIZE)
        mcLengthHistogram[n]++;
    else
        mcLengthHistogram[BUFFER_SIZE + 1]++;
    if (n == 0) {
        slogf(10000, 4, s_ignoredLength, mcName(), n);
        mcBuffers[index].state = BUFFER_FREE;
        return 1;
    }
    mcBuffers[index].data[0] = module;
    mcBuffers[index].data[1] = n;
    mcSentCount[module]++;
    mcSentBytes[module] += n;
    mcAddWriteVector(&mcBuffers[index], n + 2);
    return 1;
}

void mcReleaseBuffers(void)
{
    int i;
    for (i = 0; i < BUFFER_COUNT; i++)
        if (mcBuffers[i].state == BUFFER_QUEUED)
            mcBuffers[i].state = BUFFER_FREE;
}

void mcPut(char module, const char *fmt, va_list ap)
{
    char text[64];
    int room = BUFFER_SIZE;
    int length = 0;
    char *buffer = mcGetBuffer();
    int flags = mcModuleState[module];
    char *p = buffer;
    char *message;
    int n;
    unsigned copy;
    if (buffer == 0)
        return;
    if (flags & 1) {
        unsigned now = mcNow();
        length = snprintf(buffer, room, s_time, now / 1000, now % 1000);
        if (length == -1)
            length = 0;
        else if (length >= room)
            length = 0;
        p = buffer + length;
        room -= length;
    }
    if (flags & 2) {
        const char *name = mcName();
        int nameLength = mcNameLength();
        if (name != 0 && nameLength > 0 && nameLength < room) {
            memcpy(p, name, nameLength);
            p += nameLength;
            room -= nameLength;
            length += nameLength;
            *p++ = ' ';
            room--;
            length++;
        }
    }
    if (flags & 4) {
        unsigned thread = mcThread(0);
        if (thread > 9 || mcThreadNames[thread] == 0)
            n = snprintf(p, room, s_threadId, thread);
        else
            n = snprintf(p, room, s_threadName, mcThreadNames[thread]);
        if (n == -1)
            n = 0;
        else if (n >= room)
            n = 0;
        p += n;
        room -= n;
        length += n;
    }
    message = p;
    n = vsnprintf(p, room, fmt, ap);
    if (n == -1)
        n = 0;
    else if (n >= room) {
        n = snprintf(p, room, s_dataLost, fmt);
        if (n == -1)
            n = 0;
        else if (n >= room)
            n = room - 1;
    }
    p += n;
    room -= n;
    length += n;
    if (room > 0 && p[-1] != '\n') {
        *p = '\n';
        length++;
    }
    copy = length;
    if (copy > sizeof text - 1)
        copy = sizeof text - 1;
    memcpy(text, message, copy);
    text[copy] = 0;
    TraceEvent(TRACE_USER_STRING, TRACE_CONSOLE, text);
    mcLogBuffer(module, length, buffer);
}

void multicoreLogV(char module, int level, const char *fmt, va_list ap)
{
    if (mcEnabled(module, level) && fmt != 0)
        mcPut(module, fmt, ap);
}

pthread_mutex_t *mcMutex(unsigned which)
{
    switch (which) {
    case LOCK_VECTOR:
        return &mcVectorMutex;
    case LOCK_BUFFER:
        return &mcBufferMutex;
    case LOCK_COMMAND:
        return &mcCommandMutex;
    }
    slogf(10000, 4, s_unknownLock, mcName(), which);
    return &mcUnknownMutex;
}

void mcLock(unsigned which)
{
    int tries = 0;
    pthread_mutex_t *mutex = mcMutex(which);
    int result;
    do {
        result = pthread_mutex_lock(mutex);
        switch (result) {
        case 0:
            return;
        case EAGAIN:
            if (tries++ % 10 == 0)
                slogf(10000, 4, s_lockAgain, mcName());
            delay(10);
            break;
        case EDEADLK:
            slogf(10000, 4, s_lockDeadlock, mcName());
            return;
        case EINVAL:
            slogf(10000, 4, s_lockInvalid, mcName());
            return;
        default:
            slogf(10000, 4, s_lockError, result);
            return;
        }
    } while (result == EAGAIN);
}

void mcUnlock(unsigned which)
{
    int result = pthread_mutex_unlock(mcMutex(which));
    switch (result) {
    case 0:
        return;
    case EPERM:
        slogf(10000, 4, s_unlockNotOwner, mcName());
        return;
    case EINVAL:
        slogf(10000, 4, s_unlockInvalid, mcName());
        return;
    default:
        slogf(10000, 4, s_unlockError, mcName(), result);
        return;
    }
}

unsigned mcNow(void)
{
    struct qtime_entry *q = mcQtime;
    unsigned long long ns;
    unsigned long long t;
    if (q == 0) {
        mcQtime = (struct qtime_entry *)((char *)_syspage_ptr + _syspage_ptr->m_qtime);
        q = mcQtime;
    }
    do
        ns = q->nsec;
    while (ns != q->nsec);
    do {
        if (q->nsec_inc != 0)
            if (ns != -1ull)
                break;
        if (ClockTime_r(CLOCK_MONOTONIC, 0, &t) != 0)
            return 0;
        ns = t;
    } while (0);
    return (long long)ns / 1000000;
}
