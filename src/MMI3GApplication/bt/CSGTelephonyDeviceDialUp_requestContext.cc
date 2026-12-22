/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CHBString;

struct CGprsContextName {
    CHBString *m_text;
};

class CSGTelephonyDialUpApi {
public:
    int callGetGprsContext(const CGprsContextName &name, int cookie) __asm__("FUN_0849eed4");

private:
    int m_0[39];
};

class CSGTelephonyDeviceDialUp {
public:
    void requestContext() __asm__("FUN_0849e7ec");

private:
    int m_0[35];
    CSGTelephonyDialUpApi m_api;
    CGprsContextName m_contextName;
};

void CSGTelephonyDeviceDialUp::requestContext()
{
    m_api.callGetGprsContext(m_contextName, 0);
}
