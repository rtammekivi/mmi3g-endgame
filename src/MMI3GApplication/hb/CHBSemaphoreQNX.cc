/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN12CHBSemaphoreC1ERVijii=0x0807fbd8 _ZN12CHBSemaphoreD1Ev=0x0807fc44 */
extern "C" void *memset(void *to, int value, unsigned size);
int semWait(int *semaphore) __asm__("FUN_08049da8");
int semGetValue(int *semaphore, int *value) __asm__("FUN_0804c7a8");
int semPost(int *semaphore) __asm__("FUN_08049e34");
int pthread_mutex_init(int *mutex, const void *attributes) __asm__("FUN_0804cbb4");
int pthread_mutex_destroy(int *mutex) __asm__("FUN_0804c6c8");
int hbLastError() __asm__("FUN_08081b5c");
void hbReportSystemError(int thread, int level, int error, const char *text) __asm__("FUN_0807fb38");
const char *errorText(int error) __asm__("FUN_080491bc");
void hbErrorLog(int thread, int level, const char *format, ...) __asm__("FUN_08082e60");
void hbAbort() __asm__("FUN_0804a294") __attribute__((noreturn));

extern const char unknownError[] __asm__("s_093d5de8");
extern const char abortingProcess[] __asm__("s_093d5e14");
extern const char cannotInitialize[] __asm__("s_093d5e4c");
extern const char cannotDestroy[] __asm__("s_093d5e64");

class CHBWakeUp {
public:
    int wait() __asm__("FUN_0807fabc");
    int signal() __asm__("FUN_0807faf4");

private:
    int m_state;
    int m_semaphore[2];
};

int CHBWakeUp::wait()
{
    int error;
    do {
        error = semWait(m_semaphore);
        if (error)
            error = hbLastError();
    } while (error == 4);
    return error == 0;
}

int CHBWakeUp::signal()
{
    int value = 0;
    int error = semGetValue(m_semaphore, &value);
    if (!error && value <= 0)
        error = semPost(m_semaphore);
    return error == 0;
}

void hbSystemError(int thread, int error, const char *text) __asm__("FUN_0807fb8c");
void hbSystemError(int thread, int error, const char *text)
{
    const char *description = errorText(error);
    if (!description)
        description = unknownError;
    hbErrorLog(thread, 1, abortingProcess, text, error, description);
    hbAbort();
}

class CHBSemaphore {
public:
    CHBSemaphore(volatile int &owners, unsigned count, int a, int b);
    ~CHBSemaphore();

private:
    unsigned m_count;
    volatile int *m_owners;
    int m_waiting;
    int m_mutex[2];
    int m_20;
    int m_24;
    int m_28;
};

CHBSemaphore::CHBSemaphore(volatile int &owners, unsigned count, int a, int b)
{
    m_count = count;
    m_owners = &owners;
    m_waiting = 0;
    memset(m_mutex, 0, sizeof(m_mutex));
    m_20 = 0;
    m_24 = a;
    m_28 = b;
    for (unsigned i = 0; i < m_count; i++)
        m_owners[i] = -1;
    int error = pthread_mutex_init(m_mutex, 0);
    if (error)
        hbReportSystemError(0, 4, error, cannotInitialize);
}

CHBSemaphore::~CHBSemaphore()
{
    int error = pthread_mutex_destroy(m_mutex);
    if (error)
        hbReportSystemError(0, 4, error, cannotDestroy);
    m_owners = 0;
}
