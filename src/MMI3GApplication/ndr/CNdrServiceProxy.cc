/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CNdrMessageC1Ev=0x08f514c0 _ZN11CNdrMessageD1Ev=0x08f51538 _ZN11CNdrMessageC1ERKS_=0x08f51850 _ZTV11CNdrMessage=0x0992e528 */
#include "CHBRequestProxy.h"
#include "CNdrMessage.h"

class CNdrRequestMessage : public CHBRequestMessage {
public:
    CNdrMessage m_message;
};

class CNdrNotification {
public:
    int m_0[8];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    int m_44[3];
    CNdrMessage m_message;
};

struct CNdrServiceInterface {
    int m_0[7];
    const unsigned *m_responseIds;
};

extern const CNdrServiceInterface ndrServiceInterface __asm__("d_09cdfce8");

class CNdrServiceProxy : public CHBRequestProxy {
public:
    int requestMessage(const void *owner, const CNdrMessage &message) __asm__("FUN_0853fd88");
    void handleMessage(const CNdrNotification &message) __asm__("FUN_08540058");

private:
    CNdrRequestMessage *createMessage(int request) __asm__("FUN_0853fd38");
    void setState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned originalId, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_20[84];
    CNdrMessage m_message;
};

int CNdrServiceProxy::requestMessage(const void *owner, const CNdrMessage &message)
{
    attach(0x80000000, ++m_sequence, owner);
    CNdrRequestMessage *request = createMessage(0);
    request->m_message = message;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

void CNdrServiceProxy::handleMessage(const CNdrNotification &message)
{
    unsigned type = message.m_type;
    unsigned originalId = message.m_id;
    unsigned id = originalId;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setState(originalId, valid ? 2 : 1);
        if (valid) {
            switch (originalId) {
            case 0x80000000:
                m_message = message.m_message;
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned response = ndrServiceInterface.m_responseIds[originalId];
        if (response <= 0xbfffffff) {
            setState(response, 1);
            id = response;
        }
        break;
    }
    }
    dispatch(id, originalId, type, message.m_sequence);
}
