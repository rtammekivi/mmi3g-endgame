/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CHBSemaphoreC1ERVijii=0x08056560 _ZN12CHBSemaphoreD1Ev=0x080565cc */
extern "C" void *memset(void *to, int value, unsigned size);
int pthread_mutex_init(int *mutex, const void *attributes) __asm__("FUN_0804353c");
int pthread_mutex_destroy(int *mutex) __asm__("FUN_080433d0");
void hbReportSystemError(int thread, int level, int error, const char *text) __asm__("FUN_080564c0");
extern const char cannotInitialize[] __asm__("s_0807755c");
extern const char cannotDestroy[] __asm__("s_08077574");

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
