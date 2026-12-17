/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN15CHBWorkerThreadC2Ev=0x08072f70 _ZN13CHBWorkerBaseC2Ev=0x08072ea8 _ZTV15CHBWorkerThread=0x0807ddb0 _ZN14CHBThreadLocalI15CHBWorkerThreadE3setERKPS0_=0x0804adf8 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void **hbThreadSlot(int key) __asm__("FUN_080577b0");
void hbWorkerStarted(int on) __asm__("FUN_080583d8");
extern const char sourceFileWorkerThread[] __asm__("s_0807dde8");

struct CHBSemaphoreData {
    int m_0[8];
};

extern const CHBSemaphoreData semaphoreInit __asm__("d_080775d0");

class CHBSemaphore {
public:
    CHBSemaphore() : m_data(semaphoreInit) {}
    void create(int count, int a, int max) __asm__("FUN_08056d08");

private:
    CHBSemaphoreData m_data;
};

template <class T> class CHBThreadLocal {
public:
    T *get() const { return *(T **)hbThreadSlot(m_key); }
    void set(T *const &value);

private:
    char m_0[12];
    int m_key;
};

class CHBWorkerBase {
public:
    CHBWorkerBase();
    virtual ~CHBWorkerBase();

private:
    int m_4;
};

class CHBWorkerThread : public CHBWorkerBase {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();

private:
    CHBSemaphore m_event;
    int m_running;
};

extern CHBThreadLocal<CHBWorkerThread> currentWorker __asm__("d_08080d30");

CHBWorkerThread::CHBWorkerThread() : m_running(1)
{
    if (currentWorker.get() != 0)
        hbAssertFailed(39, sourceFileWorkerThread);
    else
        currentWorker.set(this);
    m_event.create(0, 1, 0);
    hbWorkerStarted(1);
}
