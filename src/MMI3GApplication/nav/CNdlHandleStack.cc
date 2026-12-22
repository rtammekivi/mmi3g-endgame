/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CNdlHandle {
public:
    void release() __asm__("FUN_08cc4900");

private:
    void *m_block;
};

class CNdlHandleStack {
public:
    bool pop() __asm__("FUN_08236db4");

private:
    void *m_owner;
    int m_count;
    int m_capacity;
    CNdlHandle *m_handles;
};

bool CNdlHandleStack::pop()
{
    if (m_handles && m_count) {
        m_handles[m_count - 1].release();
        m_count--;
        return true;
    }
    return false;
}
