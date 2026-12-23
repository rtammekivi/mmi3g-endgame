/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
enum { SIGUSR1 = 16 };

struct CHBSignalAction {
    void (*m_handler)(int signal);
    int m_4[3];
};

extern CHBSignalAction s_previousAction __asm__("d_080807bc");
void hbExitProcess() __asm__("FUN_0805a508") __attribute__((noreturn));
void hbWatchdogSignal(int signal) __asm__("FUN_0805e254");

void hbWatchdogSignal(int signal)
{
    if (signal == SIGUSR1) {
        if (s_previousAction.m_handler)
            s_previousAction.m_handler(SIGUSR1);
        hbExitProcess();
    }
}
