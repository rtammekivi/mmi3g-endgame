/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  */
#pragma interface

#include "CHBString.h"
#include "CHBRequestProxy.h"

struct CSGBluetoothDeviceRequest : CHBRequestMessage {
    struct SData {
        CHBString m_value56;
        CHBString m_value60;
        int m_value64;
    } m_data;
};

class CSGBluetoothDeviceRequests : public CHBRequestProxy {
public:
    int request2(const void *owner, const CHBString &value56, const CHBString &value60, const int &value64)
        __asm__("FUN_08fd2830");

private:
    CSGBluetoothDeviceRequest *createRequest(int id) __asm__("FUN_08fd2768");
};

int CSGBluetoothDeviceRequests::request2(const void *owner, const CHBString &value56, const CHBString &value60,
                                         const int &value64)
{
    attach(0x80000003, ++m_sequence, owner);
    CSGBluetoothDeviceRequest *request = createRequest(2);
    CSGBluetoothDeviceRequest::SData &data = request->m_data;
    data.m_value56 = value56;
    data.m_value60 = value60;
    data.m_value64 = value64;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
