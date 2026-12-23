/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBSyncRoutingClientBase.h"

struct CHBMessage {
    enum { RESPONSE = 0x200, RESPONSE_ERROR, ATTRIBUTE, ATTRIBUTE_ERROR, REQUEST_REJECTED, REQUEST_FAILED };

    int m_0[6];
    int m_type;
    int m_id;
    int m_sequence;
};

enum { STATE_VALID = 2 };

extern const char sourceFile[] __asm__("s_09858d9c");

void CHBSyncRoutingClientBase::onMessage(CHBMessage *message)
{
    if (m_broker == 0) {
        hbAssertFailed(173, sourceFile);
        return;
    }
    int type = message->m_type;
    int id = message->m_id;
    int sequence = message->m_sequence;
    m_24 = sequence;
    int state;
    switch (type) {
    case CHBMessage::ATTRIBUTE:
    case CHBMessage::ATTRIBUTE_ERROR:
        switch (static_cast<unsigned>(id)) {
        case 0xc0000000:
            state = m_broker->m_availableChannelsState;
            availableChannelsChanged(m_broker->m_availableChannels, state);
            break;
        case 0xc0000001:
            state = m_broker->m_boundaryState;
            boundaryChanged(m_broker->m_boundary, state);
            break;
        }
        break;
    case CHBMessage::REQUEST_REJECTED:
    case CHBMessage::REQUEST_FAILED:
        switch (static_cast<unsigned>(id)) {
        case 2:
            requestAllocationTableFailed(type);
            break;
        case 3:
            requestChannelCountFailed(type);
            break;
        case 1:
            requestDeinitResourceFailed(type);
            break;
        case 0:
            requestInitResourceFailed(type);
            break;
        }
        break;
    case CHBMessage::RESPONSE:
    case CHBMessage::RESPONSE_ERROR:
        bool isHandled = false;
        switch (static_cast<unsigned>(id)) {
        case 0x80000002:
            if (type == CHBMessage::RESPONSE) {
                bool isValid = true;
                int startState = m_broker->m_startState;
                const unsigned char &start = m_broker->m_start;
                isValid = isValid && startState == STATE_VALID;
                int tableState = m_broker->m_tableState;
                const CHBStream &table = m_broker->m_table;
                isValid = isValid && tableState == STATE_VALID;
                if (isValid) {
                    responseAllocationTable(start, table);
                    isHandled = true;
                }
            }
            break;
        case 0x80000003:
            if (type == CHBMessage::RESPONSE) {
                bool isValid = true;
                int countState = m_broker->m_countState;
                const unsigned char &count = m_broker->m_count;
                isValid = isValid && countState == STATE_VALID;
                if (isValid) {
                    responseChannelCount(count);
                    isHandled = true;
                }
            }
            break;
        case 0x80000001:
            if (type == CHBMessage::RESPONSE) {
                bool isValid = true;
                int handleState = m_broker->m_handleState;
                const CHBString &handle = m_broker->m_handle;
                isValid = isValid && handleState == STATE_VALID;
                int resultState = m_broker->m_resultState;
                const int &result = m_broker->m_result;
                isValid = isValid && resultState == STATE_VALID;
                int channelsState = m_broker->m_channelsState;
                const CHBStream &channels = m_broker->m_channels;
                isValid = isValid && channelsState == STATE_VALID;
                if (isValid) {
                    responseDeinitResource(handle, result, channels);
                    isHandled = true;
                }
            }
            break;
        case 0x80000000:
            if (type == CHBMessage::RESPONSE) {
                bool isValid = true;
                int handleState = m_broker->m_handleState;
                const CHBString &handle = m_broker->m_handle;
                isValid = isValid && handleState == STATE_VALID;
                int sourceState = m_broker->m_sourceState;
                const CHBString &source = m_broker->m_source;
                isValid = isValid && sourceState == STATE_VALID;
                int resultState = m_broker->m_resultState;
                const int &result = m_broker->m_result;
                isValid = isValid && resultState == STATE_VALID;
                int delayState = m_broker->m_delayState;
                const CHBStream &delay = m_broker->m_delay;
                isValid = isValid && delayState == STATE_VALID;
                int channelsState = m_broker->m_channelsState;
                const CHBStream &channels = m_broker->m_channels;
                isValid = isValid && channelsState == STATE_VALID;
                if (isValid) {
                    responseInitResource(handle, source, result, delay, channels);
                    isHandled = true;
                }
            }
            break;
        }
        if (!isHandled)
            responseFailed(id);
        break;
    }
}
