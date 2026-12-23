/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14CHBApplicationC1Ei=0x08091ec4 memset=0x0804b7cc */
typedef __SIZE_TYPE__ size_t;
extern "C" void *memset(void *to, int value, size_t size);
void *operator new[](size_t size) throw() __asm__("FUN_0807e738");

extern const char *const applicationName __asm__("d_093d5efc");
extern const int nameSeparator __asm__("d_093d5f04");

int hbProcess() __asm__("FUN_0805297c");
const int *hbThreadProcesses(unsigned *count) __asm__("FUN_080529b8");
const char *const *hbProcessNames(unsigned *count) __asm__("FUN_080529cc");
const char *const *hbThreadNames(unsigned *count) __asm__("FUN_080529e0");

struct CHBThreadState {
    const char *m_name;
    int m_id;
    int m_process;
};

class CHBApplication {
public:
    CHBApplication(int information);

private:
    int m_information;
    int m_process;
    int m_ownThreads;
    const char *m_name;
    char m_separator;
    unsigned m_processCount;
    const char **m_processNames;
    unsigned m_threadCount;
    CHBThreadState *m_threads;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
};

CHBApplication::CHBApplication(int information)
{
    unsigned i;
    memset(this, 0, sizeof(*this));
    m_information = information;
    m_process = hbProcess();
    m_name = applicationName;
    m_separator = nameSeparator;
    const char *const *processNames = hbProcessNames(&m_processCount);
    const char **names = new const char *[m_processCount];
    memset(names, 0, m_processCount * sizeof(*names));
    for (i = 0; i < m_processCount; i++)
        names[i] = processNames[i];
    m_processNames = names;
    const char *const *threadNames = hbThreadNames(&m_threadCount);
    const int *threadProcesses = hbThreadProcesses(&i);
    CHBThreadState *threads = new CHBThreadState[m_threadCount];
    memset(threads, 0, m_threadCount * sizeof(*threads));
    for (i = 0; i < m_threadCount; i++) {
        threads[i].m_name = threadNames[i];
        threads[i].m_id = 0;
        threads[i].m_process = threadProcesses[i];
    }
    m_threads = threads;
    m_ownThreads = 0;
    for (i = 0; i < m_threadCount; i++) {
        if (threadProcesses[i] == m_process)
            m_ownThreads++;
    }
    m_36 = 0;
    m_40 = 0;
    m_44 = 0;
    m_48 = 0;
    m_52 = 0;
}
