/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

class CSGTelDevDialUpApi {
public:
    int Call_GetGPRSContext(const CHBString &device, int replyTo) __asm__("FUN_0849eed4");

private:
    int m_0[39];
};

class CSGTelDevDialUp {
public:
    int requestGPRSContext() __asm__("FUN_0849e7ec");

private:
    int m_0[35];
    CSGTelDevDialUpApi m_api;
    CHBString m_device;
};

int CSGTelDevDialUp::requestGPRSContext()
{
    return m_api.Call_GetGPRSContext(m_device, 0);
}
