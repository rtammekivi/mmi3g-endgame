/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: atomic_add=0x0804992c atomic_sub=0x0804bb68 */
#include "CNdlHandle.h"

extern "C" void atomic_add(volatile unsigned *value, unsigned amount);
extern "C" void atomic_sub(volatile unsigned *value, unsigned amount);

class CNdlHandleList {
public:
    void append(const CNdlHandle &handle) __asm__("FUN_08236d34");
    int removeLast() __asm__("FUN_08236db4");

private:
    unsigned int m_capacity;
    unsigned int m_count;
    int m_growth;
    CNdlHandle *m_handles;
};

int CNdlHandleList::removeLast()
{
    if (m_handles && m_count) {
        m_handles[m_count - 1].release();
        m_count--;
        return 1;
    }
    return 0;
}

struct CNdlContext {
    int m_values[3];
    CNdlHandleList m_handles;
};

class CNdlSharedLoader {
public:
    void waitForAccess() __asm__("FUN_0823435c");
    void logState(const char *text) __asm__("FUN_08234340");
    void lock(const char *file, int flags) __asm__("FUN_082344d4");
    void unlock(const char *file, int line, int flags) __asm__("FUN_082343f0");

    int m_values[270];
    volatile int m_isReady;
    volatile unsigned m_userCount;
    int m_values2[2];
    volatile unsigned m_handleCount;
    volatile int m_isStopping;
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
    if (lockLoader->m_isStopping)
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
    if (unlockLoader->m_isStopping || unlockLoader->m_handleCount)
        unlockLoader->unlock(file, line, 0);
    else
        unlockDatabase(file, line);
    atomic_sub(&unlockLoader->m_userCount, 1);
}

void CNdlSharedLoader::waitForAccess()
{
    while (!m_isReady && !m_isStopping) {
        waitForDelay(20);
        if (m_isReady)
            logState(s_ready);
        else
            logState(s_waiting);
    }
    atomic_add(&m_userCount, 1);
}
