/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN13CHBWorkerBaseC2Ev=0x08c78120 _ZTV15CHBWorkerThread=0x09806354 _ZN14CHBThreadLocalI15CHBWorkerThreadE3setERKPS0_=0x08063b48 memcpy=0x08049910 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void **hbThreadSlot(int key) __asm__("FUN_08080f34");
void hbWorkerStarted(int on) __asm__("FUN_08081ba0");
extern const char sourceFileWorkerThread[] __asm__("s_0980638c");

struct CHBSemaphoreData {
    int m_0[8];
};

extern const CHBSemaphoreData semaphoreInit __asm__("d_093d5ec0");

class CHBSemaphore {
public:
    CHBSemaphore() : m_data(semaphoreInit) {}
    void create(int count, int a, int max) __asm__("FUN_08080380");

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

extern CHBThreadLocal<CHBWorkerThread> currentWorker __asm__("d_09d0ad5c");

CHBWorkerThread::CHBWorkerThread() : m_running(1)
{
    if (currentWorker.get() != 0)
        hbAssertFailed(39, sourceFileWorkerThread);
    else
        currentWorker.set(this);
    m_event.create(0, 1, 0);
    hbWorkerStarted(1);
}
