/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

class CHBSignalObserver;

class CHBChildWaiter {
public:
    void lock() __asm__("FUN_08056608");
    void unlock() __asm__("FUN_08056620");
    int wait(CHBSignalObserver *observer) __asm__("FUN_0805667c");

private:
    int m_0[6];
};

class CHBApplicationControllerSP {
public:
    virtual ~CHBApplicationControllerSP();
    void waitForSignal(CHBSignalObserver *observer) __asm__("FUN_080483e8");

private:
    int m_4;
    CHBChildWaiter m_waiter;
};

void CHBApplicationControllerSP::waitForSignal(CHBSignalObserver *observer)
{
    m_waiter.lock();
    if (m_waiter.wait(observer) != -2)
        hbAssertFailed(122, "CHBApplicationControllerSP.cpp");
    m_waiter.unlock();
}
