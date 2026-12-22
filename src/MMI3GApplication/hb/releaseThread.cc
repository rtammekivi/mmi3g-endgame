/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CHBThread {
public:
    CHBThread();
    virtual ~CHBThread();

    char m_4[12];
    unsigned m_id;
};

class CHBThreadRegistry {
public:
    int detach(CHBThread *thread, unsigned id, int code) __asm__("FUN_08075eb0");
};

extern CHBThreadRegistry threadRegistry __asm__("d_09a6b4b0");

void releaseThread(CHBThread *thread) __asm__("FUN_080765ac");

void releaseThread(CHBThread *thread)
{
    if (!threadRegistry.detach(thread, thread->m_id, 0))
        delete thread;
}
