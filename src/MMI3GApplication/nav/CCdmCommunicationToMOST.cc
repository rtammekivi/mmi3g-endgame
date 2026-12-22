/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#include "cdmTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);

extern const char cCdmCommunicationToMOSTSendProperty2MOSTMRingstructCDM2NavTaskNotInitialzedText[] __asm__("s_09879d74");
extern const char cCdmCommunicationToMOSTGetMessageFromMOSTFoundMOSTMessageText[] __asm__("s_09879dc8");
extern const char cCdmCommunicationToMOSTGetMessageFromMOSTFoundMOSTMessageText2[] __asm__("s_09879e1c");
extern const char cCdmCommunicationToMOSTGetMessageFromMOSTInvalidMessageTypeText[] __asm__("s_09879e98");
extern const char cCdmCommunicationToMOSTGetMessageFromMOSTMRingstructNavTask2CDMNotInitialzedText[] __asm__("s_09879ee0");

struct SCdmMostMessage {
    int m_0;
    int m_type;
    char m_data[444];
};

class CRingBuffer;

int putRingEvent(CRingBuffer *ring, int first, int event, int third, int tries, int (*wait)(int ticks))
    __asm__("FUN_08ea17d8");
int peekRingMessage(CRingBuffer *ring, SCdmMostMessage *message, int size, int *length, int wait) __asm__("FUN_08ea1b88");
int removeRingMessage(CRingBuffer *ring) __asm__("FUN_08ea1958");

class CCdmCommunicationToMOST {
public:
    int sendProperty2MOST(int property) __asm__("FUN_08e91498");
    int getMessageFromMOST(int type, SCdmMostMessage *message) __asm__("FUN_08e914ec");

private:
    CRingBuffer *mRingstructCDM2NavTask;
    CRingBuffer *mRingstructNavTask2CDM;
};

int CCdmCommunicationToMOST::sendProperty2MOST(int property)
{
    if (mRingstructCDM2NavTask) {
        if (putRingEvent(mRingstructCDM2NavTask, property, 0xeec, 0, 10, sleepTicks) == 0)
            return 1;
    } else {
        CDM_TRACE(cdmFatal, cCdmCommunicationToMOSTSendProperty2MOSTMRingstructCDM2NavTaskNotInitialzedText);
    }
    return 0;
}

int CCdmCommunicationToMOST::getMessageFromMOST(int type, SCdmMostMessage *message)
{
    if (mRingstructNavTask2CDM) {
        if (type > 0 && type <= 11110) {
            SCdmMostMessage found;
            int length = 0;
            if (peekRingMessage(mRingstructNavTask2CDM, &found, sizeof(found), &length, 0) == 0) {
                if (found.m_type == type) {
                    memcpy(message, &found, sizeof(found));
                    removeRingMessage(mRingstructNavTask2CDM);
                    return 1;
                }
                if (CDM_UNLIKELY(found.m_type == -1 || found.m_type == 0 || found.m_type == 5500 || found.m_type == 5502)) {
                    removeRingMessage(mRingstructNavTask2CDM);
                    CDM_TRACE(cdmDebug, cCdmCommunicationToMOSTGetMessageFromMOSTFoundMOSTMessageText, message->m_type);
                    return 0;
                }
                CDM_TRACE(cdmInfo, cCdmCommunicationToMOSTGetMessageFromMOSTFoundMOSTMessageText2, message->m_type);
                return 0;
            }
        } else {
            CDM_TRACE(cdmError, cCdmCommunicationToMOSTGetMessageFromMOSTInvalidMessageTypeText, type);
            return 0;
        }
    } else {
        CDM_TRACE(cdmFatal, cCdmCommunicationToMOSTGetMessageFromMOSTMRingstructNavTask2CDMNotInitialzedText);
    }
    return 0;
}
