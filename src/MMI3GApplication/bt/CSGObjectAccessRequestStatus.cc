/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSGObjectAccessApi {
public:
    int Call_GetStatus(int replyTo) __asm__("FUN_0849ba90");
};

class CSGObjectAccess {
public:
    int requestStatus() __asm__("FUN_0848f498");

private:
    int m_0[34];
    CSGObjectAccessApi m_api;
};

int CSGObjectAccess::requestStatus()
{
    return m_api.Call_GetStatus(0);
}
