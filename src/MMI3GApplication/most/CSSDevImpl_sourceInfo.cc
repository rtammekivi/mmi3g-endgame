/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CSSDevImpl.h"

extern const char sourceInfoText[] __asm__("s_0940e1e8");

void CSSDevImpl::onSrcInfoGET(const CSyncSourceEvent &event, CSyncSourceInfo &property)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(sourceInfoText, property.source());
    int index = m_sources.indexOf(property.source());
    if (index != -1) {
        CHBMemoryStream info;
        switch (m_sources.at(index).m_source.m_type) {
        case 0: {
            info << m_sources.at(index).m_source.m_format;
            info << (unsigned char)(m_sources.at(index).m_source.m_kind >> 1);
            info << getCurrentNodeDelay();
            int channels = m_channels.indexOf(property.source());
            if (channels != -1)
                info.append(m_channels.at(channels).m_channels.data(), m_channels.at(channels).m_channels.size());
            break;
        }
        case 255:
            break;
        case 2: {
            int channels = m_channels.indexOf(property.source());
            if (channels != -1)
                info.append(m_channels.at(channels).m_channels.data(), m_channels.at(channels).m_channels.size());
            break;
        }
        default: {
            info << m_sources.at(index).m_source.m_content;
            int channels = m_channels.indexOf(property.source());
            if (channels != -1)
                info.append(m_channels.at(channels).m_channels.data(), m_channels.at(channels).m_channels.size());
            break;
        }
        }
        property.setSource(property.source());
        property.setType(m_sources.at(index).m_source.m_type);
        property.setInfo(info);
        property.setTarget(event.m_message.m_sender);
        property.send();
    } else {
        sendErrMsg(property, ERROR_INVALID_PARAMETER, 1, event.m_message.m_sender);
    }
}
