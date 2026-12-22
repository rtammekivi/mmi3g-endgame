/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CACAsyncRequestState {
public:
    bool isCurrent() __asm__("FUN_082274a0");
    bool isIdle() __asm__("FUN_082275fc");
    bool isCanceled() __asm__("FUN_08227630");
    bool isFinished() __asm__("FUN_08227664");

private:
    void *m_request;
    int m_state;
};

bool CACAsyncRequestState::isIdle()
{
    return isCurrent() && m_state == 0;
}

bool CACAsyncRequestState::isCanceled()
{
    return isCurrent() && m_state == 3;
}
