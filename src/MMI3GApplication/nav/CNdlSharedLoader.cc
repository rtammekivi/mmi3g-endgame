/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: atomic_add=0x0804992c atomic_sub=0x0804bb68 realloc=0x0805e680 */
#include "CNdlHandle.h"

extern "C" void atomic_add(volatile unsigned *value, unsigned amount);
extern "C" void atomic_sub(volatile unsigned *value, unsigned amount);

extern "C" void *realloc(void *block, unsigned size);

inline void *operator new(unsigned, void *place)
{
    return place;
}

class CNdlHandleList {
public:
    void append(const CNdlHandle &handle) __asm__("FUN_08236d34");

private:
    unsigned int m_capacity;
    unsigned int m_count;
    int m_growth;
    CNdlHandle *m_handles;
};

struct CNdlContext {
    int isValid() __asm__("FUN_0823422c");

    int m_value;
    int m_lockCount;
    int m_value2;
    CNdlHandleList m_handles;
    int m_values[5];
    unsigned m_version;
};

class CNdlSharedLoader {
public:
    void waitForAccess() __asm__("FUN_0823435c");
    void logState(const char *text) __asm__("FUN_08234340");
    void lock(const char *file, CNdlContext *context) __asm__("FUN_082344d4");
    CNdlContext *getContext() __asm__("FUN_082343d4");
    void unlock(const char *file, int line, int flags) __asm__("FUN_082343f0");

    int m_values[270];
    volatile int m_isReady;
    volatile unsigned m_userCount;
    int m_values2[2];
    volatile unsigned m_handleCount;
    volatile unsigned m_lockCount;
    volatile unsigned m_version;
};

CNdlSharedLoader *getNdlLoader() __asm__("FUN_08234938");
int getNdlSize(int size) __asm__("FUN_08234272");
int registerNdlHandle(CNdlContext *context, CNdlHandle &handle) __asm__("FUN_0823494c");
void lockNdl(const char *file) __asm__("FUN_08235d80");
void lockDatabase(const char *file) __asm__("FUN_08ea3bcc");
void unlockNdl(const char *file, int line) __asm__("FUN_08235cfc");
void unlockDatabase(const char *file, int line) __asm__("FUN_08ea3c40");
int waitForDelay(int milliseconds) __asm__("FUN_08e880d8");

extern bool hasHandleLoader __asm__("d_09bde0f4");
extern CNdlSharedLoader *handleLoader __asm__("d_09bde1c4");
extern bool hasLockLoader __asm__("d_09bde1bc");
extern CNdlSharedLoader *lockLoader __asm__("d_09bde228");
extern bool hasUnlockLoader __asm__("d_09bde1b4");
extern CNdlSharedLoader *unlockLoader __asm__("d_09bde224");
extern const char s_ready[] __asm__("s_0942597c");
extern const char s_waiting[] __asm__("s_09425994");

int registerNdlHandle(CNdlContext *context, CNdlHandle &handle)
{
    if (!handle.isValid())
        return 0;
    if (!hasHandleLoader) {
        handleLoader = getNdlLoader();
        hasHandleLoader = true;
    }
    atomic_add(&handleLoader->m_handleCount, 1);
    context->m_handles.append(handle);
    return getNdlSize(handle.getSize());
}

void lockNdl(const char *file)
{
    if (!hasLockLoader) {
        lockLoader = getNdlLoader();
        hasLockLoader = true;
    }
    lockLoader->waitForAccess();
    if (lockLoader->m_lockCount)
        lockLoader->lock(file, 0);
    else
        lockDatabase(file);
}

void unlockNdl(const char *file, int line)
{
    if (!hasUnlockLoader) {
        unlockLoader = getNdlLoader();
        hasUnlockLoader = true;
    }
    if (unlockLoader->m_lockCount || unlockLoader->m_handleCount)
        unlockLoader->unlock(file, line, 0);
    else
        unlockDatabase(file, line);
    atomic_sub(&unlockLoader->m_userCount, 1);
}

void CNdlSharedLoader::lock(const char *file, CNdlContext *context)
{
    if (!context)
        context = getContext();
    if (context && context->isValid()) {
        if (!context->m_lockCount) {
            lockDatabase(file);
            atomic_add(&m_version, 1);
            context->m_version = m_version;
        }
        atomic_add(&m_lockCount, 1);
        context->m_lockCount++;
    } else {
        lockDatabase(file);
    }
}

void CNdlSharedLoader::waitForAccess()
{
    while (!m_isReady && !m_lockCount) {
        waitForDelay(20);
        if (m_isReady)
            logState(s_ready);
        else
            logState(s_waiting);
    }
    atomic_add(&m_userCount, 1);
}

void CNdlHandleList::append(const CNdlHandle &handle)
{
    if (m_count >= m_capacity) {
        unsigned int capacity = m_growth + m_capacity;
        CNdlHandle *handles = (CNdlHandle *)realloc(m_handles, capacity * sizeof(CNdlHandle));
        if (handles) {
            m_handles = handles;
            m_capacity = capacity;
        }
    }
    if (m_handles && m_count < m_capacity) {
        CNdlHandle *place = &m_handles[m_count];
        place = new (place) CNdlHandle;
        if (place) {
            place->assign(handle);
            m_count++;
        }
    }
}
