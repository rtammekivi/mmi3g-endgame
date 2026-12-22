/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23SMapIntersectionMessageC1ERKS_=0x081e5534 _ZN23SMapIntersectionMessageC1Ev=0x081e5c20 _ZN23SMapIntersectionMessageD1Ev=0x081e5c4c _ZN11CNavPayloadC1Ei=0x0807dc60 _ZN11CNavPayloadC1ERKS_=0x0807d454 */
#include "CSNCNavMapImpl.h"

extern int mapSequence __asm__("d_09a32978");

int storeIntersectionMessage(unsigned short funcId, int auftragsnummer, unsigned short id, const void *data, int size) __asm__("FUN_081e563c");
void sendIntersectionMessage(const SMapIntersectionMessage &message, unsigned short threadId) __asm__("FUN_081e55fc");

enum { MESSAGE_CAPACITY = 4096 };

SMapIntersectionMessage::SMapIntersectionMessage()
    : m_sequence(0), m_funcId(0), m_auftragsnummer(-1), m_id(0), m_data(MESSAGE_CAPACITY)
{
}

SMapIntersectionMessage::SMapIntersectionMessage(const SMapIntersectionMessage &other)
    : m_sequence(other.m_sequence), m_funcId(other.m_funcId), m_auftragsnummer(other.m_auftragsnummer), m_id(other.m_id),
      m_data(other.m_data)
{
}

int storeIntersectionMessage(unsigned short funcId, int auftragsnummer, unsigned short id, const void *data, int size)
{
    int isStored = 0;
    if (mapThreadId != NO_THREAD) {
        if (data) {
            if (size > 0) {
                unsigned short length = size;
                SMapIntersectionMessage message;
                message.m_sequence = ++mapSequence;
                message.m_funcId = funcId;
                message.m_auftragsnummer = auftragsnummer;
                message.m_id = id;
                message.m_data.append(data, length);
                sendIntersectionMessage(message, mapThreadId);
                isStored = 1;
            }
        }
    }
    return isStored;
}
