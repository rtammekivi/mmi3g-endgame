/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN18CSyncSourceRequestC1Ev=0x081c83dc _ZN18CSyncSourceRequestC1Eihhih9CHBString=0x081c8428 */
#include "CSSDevImpl.h"

extern const char internalSuffix[] __asm__("s_0940df60");

CSyncSourceRequest::CSyncSourceRequest()
{
    m_function = 0;
    m_net = 0;
    m_subNet = 0;
    m_sender = -1;
    m_source = 0;
    m_handle = CHBString();
}

CSyncSourceRequest::CSyncSourceRequest(int function, unsigned char net, unsigned char subNet, int sender, unsigned char source, CHBString handle)
{
    m_sender = sender;
    m_function = function;
    m_net = net;
    m_subNet = subNet;
    m_source = source;
    m_handle = handle;
}

CHBString CSSDevImpl::sourceHandle(const CHBString &name, unsigned char net)
{
    CHBString handle(name);
    if (net == 1)
        handle += internalSuffix;
    return handle;
}
