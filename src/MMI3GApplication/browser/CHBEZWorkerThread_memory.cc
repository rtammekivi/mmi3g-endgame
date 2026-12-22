/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CBrowserMemory {
public:
    void *allocate(unsigned size) __asm__("FUN_083ac7cc");
    void release(void *address) __asm__("FUN_083ac978");
};

class CHBEZWorkerThread {
public:
    void *allocateMemory(unsigned size) __asm__("FUN_083ad578");
    void releaseMemory(void *address) __asm__("FUN_083ad594");

private:
    char m_0[352];
    CBrowserMemory m_memory;
};

void *CHBEZWorkerThread::allocateMemory(unsigned size)
{
    return m_memory.allocate(size);
}

void CHBEZWorkerThread::releaseMemory(void *address)
{
    m_memory.release(address);
}
