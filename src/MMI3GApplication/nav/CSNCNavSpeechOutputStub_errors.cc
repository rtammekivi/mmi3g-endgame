/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN27SNCNavSpeechOutputErrorBodynwEj=0x0807e738 _ZN27SNCNavSpeechOutputErrorBodyC1ERKiij=0x081cf3b0 */
#include "CSNCNavStubMessage.h"

struct SNCNavSpeechOutputErrorBody {
    SNCNavSpeechOutputErrorBody(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[56];
};

class CSNCNavSpeechOutputStub : public CSNCNavStubBase {
public:
    void setError(unsigned id) __asm__("FUN_08e4fda4");

private:
    enum { INVALID = 1 };
    enum { REQUEST_ERROR = 513, ATTRIBUTE_ERROR = 515 };

    int m_32[35];
    int m_states[3];
};

void CSNCNavSpeechOutputStub::setError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0xc0000000:
        kind = ATTRIBUTE_ERROR;
        m_states[0] = INVALID;
        break;
    case 0xc0000001:
        kind = ATTRIBUTE_ERROR;
        m_states[1] = INVALID;
        break;
    case 0xc0000002:
        kind = ATTRIBUTE_ERROR;
        m_states[2] = INVALID;
        break;
    case 0x80000000:
        kind = REQUEST_ERROR;
        break;
    case 0x80000001:
        kind = REQUEST_ERROR;
        break;
    case 0x80000002:
        kind = REQUEST_ERROR;
        break;
    case 0x80000003:
        kind = REQUEST_ERROR;
        break;
    case 0x80000004:
        kind = REQUEST_ERROR;
        break;
    case 0x80000006:
        kind = REQUEST_ERROR;
        break;
    case 0x80000005:
        kind = REQUEST_ERROR;
        break;
    }
    int target = findClient(id);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        sendError(target, new SNCNavSpeechOutputErrorBody(address, kind, id));
    }
}
