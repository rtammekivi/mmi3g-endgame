/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CNdlLockC1ER9CNdlMutex=0x080b8bb8 _ZN8CNdlLockD1Ev=0x080b8b88 pthread_self=0x0804c3f0 */
extern "C" int pthread_self();

extern const char s_managerFile[] __asm__("s_094259e4");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

class CNdlMutex {
private:
    int m_values[10];
};

class CNdlLock {
public:
    CNdlLock(CNdlMutex &mutex);
    ~CNdlLock();

private:
    int m_values[2];
};

class CNdlContext {
public:
    int getThread() __asm__("FUN_082341f2");
    void setThread(int thread) __asm__("FUN_082342cc");

private:
    int m_values[13];
};

class CNdlContextList {
public:
    int append(CNdlContext *context) __asm__("FUN_08234654");
};

class CNdlManager {
public:
    int registerThread() __asm__("FUN_08234674");

private:
    int m_value;
    int m_count;
    CNdlContext m_contexts[20];
    CNdlMutex m_mutex;
    CNdlContextList m_list;
};

int CNdlManager::registerThread()
{
    CNdlLock lock(m_mutex);
    if (m_count > 19)
        return -2;
    int thread = pthread_self();
    if (!thread)
        return -100;
    for (int i = 0; i < m_count; i++) {
        if (thread == m_contexts[i].getThread()) {
            if (thread == m_contexts[i].getThread())
                assertFailed(0, s_managerFile, 209);
            return -1;
        }
    }
    m_contexts[m_count].setThread(thread);
    m_list.append(&m_contexts[m_count]);
    m_count++;
    return 0;
}
