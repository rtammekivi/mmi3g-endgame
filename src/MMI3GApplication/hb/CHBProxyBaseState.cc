/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBProxyBase.h"

extern const char proxyFile[] __asm__("s_093d78d0");

void CHBProxyBase::setAttributeState(const unsigned id, int state)
{
    if (id > 0xbfffffff) {
        if (id == InterfaceVersion)
            m_versionState = state;
        else
            m_attributeStates[id & 0x3fffffff] = state;
    } else if (m_info->m_responseCount) {
        unsigned index = 0x80000000;
        index += id;
        if (m_info->m_requestCount <= index)
            hbAssertFailed(525, proxyFile);
        unsigned response = m_info->m_responses[index];
        if (response != 0x3fffffff) {
            if (response <= 0x3ffffffe) {
                m_responseStates[response] = state;
            } else {
                unsigned first = response - 0x3fffffff;
                const unsigned *next = &m_info->m_responses[first];
                do {
                    m_responseStates[*next++] = state;
                } while (*next != 0x3fffffff);
            }
        }
    }
}
