/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CSGNADTelephonyErrornwEj=0x0807e738 _ZN20CSGNADTelephonyErrorC1ERK10CHBProcessij=0x0846a454 */
#include "CHBStub.h"

class CSGNADTelephonyError : public CHBStubMessage {
public:
    CSGNADTelephonyError(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();

private:
    char m_56[24];
};

class CSGNADTelephonyStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_08469ebc");

private:
    char m_108[24];
    int m_state;
};

void CSGNADTelephonyStub::sendError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0xc0000000:
        m_state = 1;
        kind = 515;
        break;
    }
    int client = findClient(id);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGNADTelephonyError *msg = new CSGNADTelephonyError(receiver, kind, id);
        sendErrorMessage(client, msg);
    }
}
