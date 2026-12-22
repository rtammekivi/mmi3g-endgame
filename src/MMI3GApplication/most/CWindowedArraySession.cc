/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
class CWindowedArray {
public:
    void finishSession(long long handle, int reason, int error) __asm__("FUN_0923faf0");

private:
    void setReason(long long handle, int reason) __asm__("FUN_080ad630");
    void setError(long long handle, int error) __asm__("FUN_080ad5a8");
    void remove(long long handle) __asm__("FUN_080ae940");
};

void CWindowedArray::finishSession(long long handle, int reason, int error)
{
    setReason(handle, reason);
    setError(handle, error);
    remove(handle);
}
