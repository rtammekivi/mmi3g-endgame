/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBAddressD1Ev=0x0806b194 _ZN23CSGNavAppRequestMessageC1ERK10CHBAddressi=0x0810c894 _ZN23CSGNavAppRequestMessagenwEj=0x0807e738 */
#include "CSGNavAppRequestData.h"

class CHBAddress {
public:
    ~CHBAddress();

private:
    int m_0[4];
};

class CSGNavAppRequestMessage {
public:
    CSGNavAppRequestMessage(const CHBAddress &address, int type);
    static void *operator new(unsigned size) throw();

private:
    int m_0[14];
    CSGNavAppRequestData m_data;
};

class CSGNavAppRequestProxy {
public:
    CSGNavAppRequestMessage *createRequest(int type) __asm__("FUN_08105c90");

private:
    CHBAddress address() const __asm__("FUN_0809313c");
};

CSGNavAppRequestMessage *CSGNavAppRequestProxy::createRequest(int type)
{
    return new CSGNavAppRequestMessage(address(), type);
}
