/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSSDevImpl.h"

extern const char sourceNameText[] __asm__("s_0940e1c0");
extern const char setAllocatedText[] __asm__("s_0940e20c");
extern const char wrongNetText[] __asm__("s_0940e248");
extern const char wrongSourceText[] __asm__("s_0940e27c");

void CSSDevImpl::onSrcNameGET(const CSyncSourceEvent &event, CSyncSourceName &property)
{
    CHBTrace trace(&syncSourceTrace);
    const CSyncSourceMessage &message = event.m_message;
    trace.info(sourceNameText, property.source(), m_sources.count());
    int index = m_sources.indexOf(property.source());
    if (index != -1) {
        property.setSource(property.source());
        property.setName(m_sources.at(index).m_source.m_sink);
        property.setTarget(message.m_sender);
        property.send();
    } else {
        sendErrMsg(property, ERROR_INVALID_PARAMETER, 1, message.m_sender);
    }
}

void CSSDevImpl::setAllocated(unsigned char source, int net, int subNet, int allocated)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(setAllocatedText, source, net, subNet);
    int index = m_allocations.indexOf(source);
    if (index != -1) {
        CNetList &nets = m_allocations.valueAt(index);
        if (nets.count() > net && nets[net].count() > subNet)
            nets[net][subNet] = allocated;
        else
            trace.error(wrongNetText);
    } else {
        trace.error(wrongSourceText);
    }
}

int CSSDevImpl::isAllocated(unsigned char source)
{
    int index = m_allocations.indexOf(source);
    if (index != -1) {
        const CNetList &nets = m_allocations.valueAt(index);
        for (int net = 0; net < nets.count(); net++) {
            for (int subNet = 0; subNet < nets[net].count(); subNet++) {
                if (nets[net][subNet])
                    return 1;
            }
        }
    }
    return 0;
}
