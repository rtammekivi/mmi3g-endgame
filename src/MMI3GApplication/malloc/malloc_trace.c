/* cflags: -gcc=2.95 -O0 */
/* asmtree-syms: threadStats=0x09a65604 threadName=0x0805dd00 collectThreadNames=0x0805df60 dumpThreadStats=0x0805e140 threadAllocated=0x0805dc60 countMalloc=0x0805e400 countFree=0x0805e4e0 initTrace=0x0805e580 malloc=0x0805e5e0 realloc=0x0805e680 free=0x0805e7a0 calloc=0x0805e840 threadNameBuffer=0x09a6ae04 traceOnce=0x09a3121c _Ctype=0x09a610f0 heapMalloc=0x0805e900 heapFree=0x0805e920 heapRealloc=0x0805e940 lseek=0x0804a17c read=0x0804af98 strlen=0x0804cc08 strcpy=0x08048cd0 sprintf=0x0804bf58 open=0x0804cc5c close=0x0804d12c perror=0x080499f0 exit=0x0804c888 devctl=0x0804acdc getpid=0x0804968c write=0x0804a72c pthread_self=0x0804c3f0 msize=0x0804b59c memset=0x0804b7cc signal=0x0804af7c pthread_once=0x0804a9cc */
typedef unsigned int size_t;

typedef struct {
    int thread;
    unsigned mallocs;
    unsigned frees;
    unsigned mallocBytes;
    unsigned freeBytes;
    char name[68];
} ThreadStats;

typedef struct {
    void *exitfunc;
    void *arg;
    int *errnoptr;
    int errval;
    unsigned flags;
    int pid;
    int tid;
    int owner;
    void *stackaddr;
    unsigned reserved1;
    unsigned numkeys;
    void **keydata;
    void *cleanup;
    void *fpuemu;
    void *reserved2[2];
} ThreadLocalStorage;

typedef struct {
    int pid;
    int tid;
    unsigned flags;
    unsigned short why;
    unsigned short what;
    unsigned ip;
    unsigned sp;
    unsigned stkbase;
    unsigned tlsHigh;
    unsigned stksize;
    unsigned state;
    void *tls;
    char rest[180];
} ProcStatus;

extern ThreadStats threadStats[256];
extern char threadNameBuffer[64];
extern int traceOnce[];
extern const short *_Ctype;

extern const char s_noName[] __asm__("s_093d2a18");
extern const char s_procAs[] __asm__("s_093d2a20");
extern const char s_open[] __asm__("s_093d2a2c");
extern const char s_header[] __asm__("s_093d2a34");
extern const char s_line[] __asm__("s_093d2a68");
extern const char s_total[] __asm__("s_093d2a84");

void *heapMalloc(size_t size);
void heapFree(void *p);
void *heapRealloc(void *p, size_t size);
size_t msize(void *p);
void *malloc(size_t size);
void free(void *p);

int lseek(int fd, int offset, int whence);
int read(int fd, void *buf, size_t size);
int write(int fd, const void *buf, size_t size);
int open(const char *path, int flags, ...);
int close(int fd);
int devctl(int fd, int cmd, void *data, size_t size, int *info);
int sprintf(char *buf, const char *fmt, ...);
size_t strlen(const char *s);
char *strcpy(char *dst, const char *src);
void *memset(void *p, int c, size_t size);
void perror(const char *s);
void exit(int status) __attribute__((noreturn));
int getpid(void);
int pthread_self(void);
int pthread_once(int *once, void (*init)(void));
void (*signal(int sig, void (*handler)(int)))(int);

int threadAllocated(void)
{
    int tid = pthread_self();

    if (tid >= 0 && tid <= 255)
        return threadStats[tid].mallocBytes - threadStats[tid].freeBytes;
    return 0;
}

char *threadName(int fd, ProcStatus *status)
{
    ThreadLocalStorage tls;
    void *keydata;
    unsigned key;
    int i;
    int n;
    int found = 0;
    int error = 0;

    lseek(fd, (int)status->tls, 0);
    read(fd, &tls, sizeof(tls));
    if (tls.numkeys) {
        keydata = malloc(tls.numkeys * sizeof(void *));
        lseek(fd, (int)tls.keydata, 0);
        read(fd, keydata, tls.numkeys * sizeof(void *));
        for (key = 0; key < tls.numkeys; key++) {
            lseek(fd, (int)((void **)keydata)[key] + 4, 0);
            n = read(fd, threadNameBuffer, sizeof(threadNameBuffer));
            for (i = 0; i < n; i++) {
                if (!((short)(_Ctype[(int)threadNameBuffer[i]] & 0x23e)) && threadNameBuffer[i])
                    threadNameBuffer[i] = 0;
            }
            threadNameBuffer[strlen(threadNameBuffer)] = 0;
            found = 1;
            break;
        }
        free(keydata);
    }
    if (!found)
        strcpy(threadNameBuffer, s_noName);
    return threadNameBuffer;
}

int collectThreadNames(int pid)
{
    char path[256];
    int fd;
    ProcStatus status;

    status.pid = pid;
    status.tid = 0;
    sprintf(path, s_procAs, pid);
    if ((fd = open(path, 0)) == -1) {
        perror(s_open);
        exit(1);
    }
    for (status.tid = 1;; status.tid++) {
        if (devctl(fd, 0xc0e00807, &status, sizeof(status), 0)) {
            status.tid--;
            break;
        }
        if (status.tid <= 255)
            strcpy(threadStats[status.tid].name, threadName(fd, &status));
    }
    close(fd);
    return status.tid;
}

void dumpThreadStats(void)
{
    int i;
    int mallocs = 0;
    int frees = 0;
    int mallocBytes = 0;
    int freeBytes = 0;
    char header[160];
    char line[160];

    collectThreadNames(getpid());
    sprintf(header, s_header);
    write(1, header, strlen(header));
    for (i = 0; i <= 255; i++) {
        if (threadStats[i].thread) {
            sprintf(line, s_line, threadStats[i].thread, threadStats[i].name,
                    threadStats[i].mallocs, threadStats[i].frees, threadStats[i].mallocs - threadStats[i].frees,
                    threadStats[i].mallocBytes, threadStats[i].freeBytes,
                    threadStats[i].mallocBytes - threadStats[i].freeBytes);
            write(1, line, strlen(line));
            mallocs += threadStats[i].mallocs;
            frees += threadStats[i].frees;
            mallocBytes += threadStats[i].mallocBytes;
            freeBytes += threadStats[i].freeBytes;
        }
    }
    sprintf(line, s_total, mallocs, frees,
            mallocs - frees, mallocBytes, freeBytes, mallocBytes - freeBytes);
    write(1, line, strlen(line));
}

void countMalloc(char *p)
{
    int tid;

    if (p) {
        tid = pthread_self();
        if (tid >= 0 && tid <= 255) {
            p[msize(p) - 1] = tid;
            threadStats[tid].thread = tid ? tid : -1;
            threadStats[tid].mallocs++;
            threadStats[tid].mallocBytes += msize(p);
        }
    }
}

void countFree(unsigned char tid, size_t size)
{
    threadStats[tid].frees++;
    threadStats[tid].freeBytes += size;
}

void initTrace(void)
{
    memset(threadStats, 0, sizeof(threadStats));
    signal(1, (void (*)(int))dumpThreadStats);
}

void *malloc(size_t size)
{
    void *p;

    pthread_once(traceOnce, initTrace);
    p = heapMalloc(size + 1);
    countMalloc(p);
    return p;
}

void *realloc(void *p, size_t size)
{
    void *q;
    unsigned char tid;
    size_t old;

    pthread_once(traceOnce, initTrace);
    if (!p)
        return malloc(size);
    if (!size) {
        free(p);
        return 0;
    }
    tid = ((char *)p)[msize(p) - 1];
    old = msize(p);
    q = heapRealloc(p, size + 1);
    if (q == p) {
        countFree(tid, old);
        countMalloc(q);
    }
    return q;
}

void free(void *p)
{
    pthread_once(traceOnce, initTrace);
    if (p) {
        countFree(((char *)p)[msize(p) - 1], msize(p));
        heapFree(p);
    }
}

void *calloc(size_t n, size_t size)
{
    void *p;

    pthread_once(traceOnce, initTrace);
    p = heapMalloc(n * size + 1);
    memset(p, 0, msize(p));
    countMalloc(p);
    return p;
}
