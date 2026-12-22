/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13CDSIAttributeC1ERKS_=0x081212aa _ZN13CDSIAttributeD1Ev=0x081135f0 */
#include "CDSIController.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_removeTrace __asm__("d_09cf5db4");
extern const CHBTraceInfo s_addTrace __asm__("d_09cf5dc0");
extern const CHBTraceInfo s_stubTrace __asm__("d_09cf5dd8");
extern const CHBTraceInfo s_stopTrace __asm__("d_09cf5d84");
extern const CHBTraceInfo s_dumpTrace __asm__("d_09cf5d18");
extern const char s_channelRemoved[] __asm__("s_095d3b7c");
extern const char s_channelAdded[] __asm__("s_095d38ac");
extern const char s_stubRemoved[] __asm__("s_095d3b90");
extern const char s_requestStop[] __asm__("s_095d3374");
extern const char s_notFound[] __asm__("s_095d33a0");
extern const char s_dumpLine[] __asm__("s_095d36a8");

struct CDSIAttribute {
    CDSIAttribute(const CDSIAttribute &attribute);
    ~CDSIAttribute();
    int m_id;
    int m_version;
};

struct CDSIAttributeList {
    CDSIAttribute &operator[](int index) __asm__("FUN_0865c730");
    int m_count;
    int m_4[3];
};

void CDSIController::channelRemoved(CDSIChannel *channel)
{
    CHBTrace trace(&s_removeTrace);
    if (trace.isEnabled(64))
        trace.debug(s_channelRemoved, channel->name().c_str());
    m_channels.drop(channel);
}

void CDSIController::channelAdded(CDSIChannel *channel)
{
    CHBTrace trace(&s_addTrace);
    if (trace.isEnabled(64))
        trace.debug(s_channelAdded, channel->name().c_str());
    m_channels.add(channel);
}

void CDSIController::stubRemoved(CDSIStub *stub)
{
    CHBTrace trace(&s_stubTrace);
    if (trace.isEnabled(64))
        trace.debug(s_stubRemoved, stub->name(), stub->channel()->id());
    m_stubs.drop(stub);
    stub->setController(0);
}

void CDSIController::requestStopComponent(const short &type, const int &instance)
{
    CHBTrace trace(&s_stopTrace);
    trace.info(s_requestStop, type, instance);
    CDSIStub *stub = findStub(type, instance);
    if (!stub) {
        trace.info(s_notFound);
        return;
    }
    stub->stop();
}

int CDSIController::hasStub(const char *name)
{
    int count = m_names.m_count;
    for (int i = 0; i < count; i++) {
        if (m_names[i] == CHBString(name))
            return 1;
    }
    return 0;
}

struct CDSIStubInfo : CDSIStub {
    void dumpAttributes() __asm__("FUN_086fa2c4");
    int m_0[29];
    CDSIAttributeList m_attributes;
};

void CDSIStubInfo::dumpAttributes()
{
    CHBTrace trace(&s_dumpTrace);
    CDSIAttributeList &list = m_attributes;
    int count = list.m_count;
    for (int i = 0; i < count; i++) {
        CDSIAttribute attribute(list[i]);
        int id = attribute.m_id;
        int version = attribute.m_version;
        if (trace.isEnabled(64))
            trace.debug(s_dumpLine, interfaceName(), this->version(), id, version);
    }
}
