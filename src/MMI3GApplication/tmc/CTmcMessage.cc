/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CTmcMessageIdsC2Eiii=0x080f7fcc _ZN11CTmcMessageC1EP10CTmcSourceiii=0x080f817c */
#include "CTmcSharedMemory.h"
#include "CTmcStorage.h"

CTmcMessage::CTmcMessage(CTmcSource *source, int messageId, int storageId, int state)
    : CTmcMessageIds(messageId, storageId, 3)
{
    if (source) {
        const CTmcSharedMemory *memory = (const CTmcSharedMemory *)source;
        m_firstReceived = memory->readField(storageId, 1);
        m_lastReceived = memory->readField(storageId, 3);
        memory->readCountryCode(storageId, m_country);
        memory->readKind(storageId, m_kind);
        memory->readLocationText(storageId, m_hasLocationText);
        m_areaCode = 0;
        if (m_hasLocationText)
            m_areaCode = memory->readField(storageId, 7);
        m_position = state;
        m_isChanged = 0;
    }
}

int CTmcMessage::differs(const CTmcMessage &other) const
{
    int differs = 1;
    if (m_country == other.m_country) {
        if (m_kind == other.m_kind) {
            if (!m_hasLocationText) {
                if (m_firstReceived == other.m_firstReceived && m_lastReceived == other.m_lastReceived &&
                    m_position == other.m_position)
                    differs = 0;
            } else {
                differs = m_areaCode != other.m_areaCode;
            }
        }
    }
    return differs;
}

CTmcMessage &CTmcMessage::operator=(const CTmcMessage &other)
{
    if (&other != this && !other.isSame(*this)) {
        m_position = other.m_position;
        m_isChanged = 1;
        m_storageId = other.m_storageId;
        m_messageId = other.m_messageId;
        m_details = other.m_details;
        m_areaCode = other.m_areaCode;
        m_hasLocationText = other.m_hasLocationText;
        m_firstReceived = other.m_firstReceived;
        m_lastReceived = other.m_lastReceived;
        m_country = other.m_country;
        m_kind = other.m_kind;
    }
    return *this;
}
