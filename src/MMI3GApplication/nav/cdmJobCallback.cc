/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
struct SCdmJobCallback {
    int m_0[5];
    void (*m_callback)(int context);
    int m_context;

    void call() __asm__("FUN_08e91144");
};

void SCdmJobCallback::call()
{
    void (*callback)(int) = m_callback;
    int context = m_context;
    m_callback = 0;
    m_context = 0;
    if (callback)
        callback(context);
}
