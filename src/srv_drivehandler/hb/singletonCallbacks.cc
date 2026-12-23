/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void closeDispatch(void *dispatch) __asm__("FUN_0804288c");

class CDeviceDispatcher {
public:
    void close() __asm__("FUN_08070e84");

private:
    int m_dispatcher[57];
    void *m_dispatch;
};

void CDeviceDispatcher::close()
{
    closeDispatch(m_dispatch);
}
