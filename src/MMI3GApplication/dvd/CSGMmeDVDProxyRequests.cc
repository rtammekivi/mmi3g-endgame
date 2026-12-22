/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"

class CMmeDVDParams {
public:
    void setMedium(const long long &medium) { m_medium = medium; }

private:
    char m_0[36];
    long long m_medium;
};

struct CMmeDVDRequest : public CHBRequestMessage {
    CMmeDVDParams m_params;
};

class CSGMmeDVDProxy : public CHBRequestProxy {
public:
    int getRegionCode(const void *owner, const long long &medium) __asm__("FUN_08459164");

private:
    CMmeDVDRequest *newRequest(int code) __asm__("FUN_08458f7c");
};

int CSGMmeDVDProxy::getRegionCode(const void *owner, const long long &medium)
{
    attach(0x80000002, ++m_sequence, owner);
    CMmeDVDRequest *request = newRequest(3);
    CMmeDVDParams &params = request->m_params;
    params.setMedium(medium);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
