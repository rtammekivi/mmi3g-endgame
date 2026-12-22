/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNdlHeapLockC1Ev=0x08237300 _ZN8CNdlHeapC1Ev=0x08237338 _ZTV8CNdlHeap=0x094260b0 */
#pragma interface

extern const char s_heapFile[] __asm__("s_09426138");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

class CNdlHeapLock {
public:
    CNdlHeapLock();

private:
    int m_values[13];
};

class CNdlHeap {
public:
    CNdlHeap();

    virtual void v0();

private:
    CNdlHeapLock m_lock;
    int m_used;
    int m_free;
    char m_buffer[0x11200];
    char *m_start;
};

static inline char *alignBlock(char *start)
{
    return (char *)(((int)start + 511) / 512 * 512);
}

CNdlHeap::CNdlHeap()
{
    m_used = 0;
    m_free = 0;
    char *start = m_buffer;
    start = alignBlock(start);
    m_start = start;
    if (start < m_buffer || start + 0x10000 >= &m_buffer[sizeof(m_buffer) - 3])
        assertFailed(0, s_heapFile, 83);
}
