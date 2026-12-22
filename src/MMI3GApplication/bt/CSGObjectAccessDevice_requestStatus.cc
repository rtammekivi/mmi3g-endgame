/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CSGObjectAccessApi {
public:
    int callGetStatus(int cookie) __asm__("FUN_0849ba90");

private:
    int m_0[34];
};

class CSGObjectAccessDevice {
public:
    void requestStatus() __asm__("FUN_0848f498");

private:
    int m_0[34];
    CSGObjectAccessApi m_api;
};

void CSGObjectAccessDevice::requestStatus()
{
    m_api.callGetStatus(0);
}
