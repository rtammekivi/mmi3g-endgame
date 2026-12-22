/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSSDevImpl.h"

extern const char onAllocText[] __asm__("s_0940dde8");
extern const char onDeAllocText[] __asm__("s_0940de14");
extern const char onSrcConnText[] __asm__("s_0940de40");
extern const char onSrcDisConnText[] __asm__("s_0940de6c");
extern const char onExtAllocText[] __asm__("s_0940de9c");
extern const char onExtDeAllocText[] __asm__("s_0940decc");
extern const char onExtSrcConnText[] __asm__("s_0940defc");
extern const char onExtSrcDisConnText[] __asm__("s_0940df2c");

void CSSDevImpl::onAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncAllocate &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onAllocText, property.source());
    int sender = event.m_message.m_sender;
    allocate(SYNC_ALLOCATE, sender, property.source(), NET_MOST, 0);
}

void CSSDevImpl::onDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncDeAllocate &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onDeAllocText, property.source());
    int sender = event.m_message.m_sender;
    deAllocate(SYNC_DEALLOCATE, sender, property.source(), NET_MOST, 0);
}

void CSSDevImpl::onSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceConnect &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onSrcConnText, property.source());
    int sender = event.m_message.m_sender;
    connect(SYNC_CONNECT, sender, property.source(), NET_MOST, 0, property.channels());
}

void CSSDevImpl::onSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceDisConnect &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onSrcDisConnText, property.source());
    int sender = event.m_message.m_sender;
    disConnect(SYNC_DISCONNECT, sender, property.source(), NET_MOST, 0);
}

void CSSDevImpl::onExtAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtAllocate &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onExtAllocText, property.source());
    int sender = event.m_message.m_sender;
    allocate(SYNC_EXT_ALLOCATE, sender, property.source(), property.net(), property.subNet());
}

void CSSDevImpl::onExtDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtDeAllocate &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onExtDeAllocText, property.source());
    int sender = event.m_message.m_sender;
    deAllocate(SYNC_EXT_DEALLOCATE, sender, property.source(), property.net(), property.subNet());
}

void CSSDevImpl::onExtSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceConnect &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onExtSrcConnText, property.source());
    int sender = event.m_message.m_sender;
    connect(SYNC_EXT_CONNECT, sender, property.source(), property.net(), property.subNet(), property.channels());
}

void CSSDevImpl::onExtSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceDisConnect &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(onExtSrcDisConnText, property.source());
    int sender = event.m_message.m_sender;
    disConnect(SYNC_EXT_DISCONNECT, sender, property.source(), property.net(), property.subNet());
}
