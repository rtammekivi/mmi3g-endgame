/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: getpid=0x0804968c SignalKill=0x0804a470 */
extern "C" int getpid();
extern "C" int SignalKill(unsigned node, int process, int thread, int signal, int code, int value);

enum { SIGNAL_WAKE_UP = 18 };

class CHBThreadSignal {
public:
    void signal() __asm__("FUN_0807fcb0");

private:
    int m_0[2];
    int m_thread;
    int m_c[2];
    volatile int m_isWaiting;
};

void CHBThreadSignal::signal()
{
    if (m_isWaiting) {
        m_isWaiting = 0;
        SignalKill(0, getpid(), m_thread, SIGNAL_WAKE_UP, 0, 0);
    }
}
