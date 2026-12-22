/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  */
#pragma interface

#include "CHBString.h"
#include "CHBRequestProxy.h"

struct CSGDialUpValue {
    CSGDialUpValue &operator=(const CSGDialUpValue &value) __asm__("FUN_08f7bb98");
    char m_0[4];
};

struct CSGTelephonyDeviceDialUpRequest : CHBRequestMessage {
    char m_56[4];
    CHBString m_value60;
    CHBString m_value64;
    CHBString m_value68;
    CSGDialUpValue m_value72;
};

class CSGTelephonyDeviceDialUpRequests : public CHBRequestProxy {
public:
    int request2(const void *owner, const CHBString &value68, const CHBString &value60, const CHBString &value64,
                 const CSGDialUpValue &value72) __asm__("FUN_08fdd268");

private:
    CSGTelephonyDeviceDialUpRequest *createRequest(int id) __asm__("FUN_08fdd218");
};

int CSGTelephonyDeviceDialUpRequests::request2(const void *owner, const CHBString &value68, const CHBString &value60,
                                               const CHBString &value64, const CSGDialUpValue &value72)
{
    attach(0x80000003, ++m_sequence, owner);
    CSGTelephonyDeviceDialUpRequest *request = createRequest(2);
    request->m_value68 = value68;
    request->m_value60 = value60;
    request->m_value64 = value64;
    request->m_value72 = value72;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
