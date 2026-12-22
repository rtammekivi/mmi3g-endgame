/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN10CGResourceC1ERK9CHBStringy=0x080b3fc4 _ZN10CGResourceD1Ev=0x080b403c _ZN10CGResourceD2Ev=0x080b4008 _ZN10CGResourceD0Ev=0x080b4070 _ZTV10CGResource=0x093ddcf4 memset=0x0804b7cc _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 */
#include "CGFileResource.h"

extern "C" void *memset(void *data, int value, unsigned size);

CGResource::CGResource(const CHBString &name, unsigned long long size) : m_name(name), m_size(size)
{
    CGnTraceNull trace;
    memset(m_header, 0, sizeof(m_header));
}

CGResource::~CGResource()
{
    CGnTraceNull trace;
    memset(m_header, 0, sizeof(m_header));
}
