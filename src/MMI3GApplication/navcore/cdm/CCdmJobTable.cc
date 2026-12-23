/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 memset=0x0804b7cc _ZN16CCdmJobTableBaseC2Ev=0x08e8cbe8 _ZN12CCdmJobTableC1Ev=0x08e8cbf8 */
enum { JobCount = 10 };

struct SChannelLock {
    int m_0;
    int m_4;
};

class CCdmJob {
public:
    virtual ~CCdmJob();
    virtual int execute();
};

class CCdmJobTableBase {
public:
    CCdmJobTableBase();
};

class CCdmJobTable : public CCdmJobTableBase {
public:
    CCdmJobTable();
    int execute(unsigned index) __asm__("FUN_08e8cc44");

private:
    CCdmJob *m_jobs[JobCount];
    SChannelLock m_lock;
};

int createChannelLock(SChannelLock *lock) __asm__("FUN_08e88e3c");
int takeChannelLock(SChannelLock *lock) __asm__("FUN_08e88f4c");
int giveChannelLock(SChannelLock *lock) __asm__("FUN_08e88ed8");
int enterCriticalSection() __asm__("FUN_08e88dc8");
int leaveCriticalSection() __asm__("FUN_08e88de0");
CCdmJobTable *getJobTable() __asm__("FUN_08e8c020");

extern CCdmJobTable *g_jobTable __asm__("d_09a5bbb8");

CCdmJobTable *getJobTable()
{
    if (!g_jobTable) {
        enterCriticalSection();
        if (!g_jobTable)
            g_jobTable = new CCdmJobTable;
        leaveCriticalSection();
    }
    return g_jobTable;
}

CCdmJobTable::CCdmJobTable() : m_jobs(), m_lock()
{
    createChannelLock(&m_lock);
    for (int i = 0; i < JobCount; i++)
        m_jobs[i] = 0;
}

int CCdmJobTable::execute(unsigned index)
{
    int result = 0;
    takeChannelLock(&m_lock);
    if (index < JobCount && m_jobs[index])
        result = m_jobs[index]->execute();
    giveChannelLock(&m_lock);
    return result;
}
