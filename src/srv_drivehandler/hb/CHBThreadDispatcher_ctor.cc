/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN13CHBDispatcherC2Ev=0x0804f2fc _ZN19CHBThreadDispatcherC1Ei=0x0804e088 _ZN12CHBStateLockC1EP13CHBDispatcheri=0x0805d0b0 */
class CHBDispatcher {
public:
    CHBDispatcher();

private:
    int m_0[27];
};

class CHBSemaphore {
public:
    void post() __asm__("FUN_08056444");

private:
    int m_0[4];
};

class CHBStateLock {
public:
    CHBStateLock(CHBDispatcher *dispatcher, int shared);
    static int enter(int state) __asm__("FUN_0805d06c");
    void leave() __asm__("FUN_0805d13c");

private:
    int m_0[4];
};

class CHBThreadDispatcher : public CHBDispatcher {
public:
    CHBThreadDispatcher(int shared);
    void detach() __asm__("FUN_0804e144");
    void wakeUp() __asm__("FUN_0804e898");

private:
    CHBSemaphore m_wakeUp;
    CHBStateLock m_state;
};

CHBThreadDispatcher::CHBThreadDispatcher(int shared) : m_state(this, shared)
{
}
