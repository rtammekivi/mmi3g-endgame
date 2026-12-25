/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

struct SStubClient {
    unsigned m_id;
    int m_state;
};

class CStubRequestHandler {
public:
    int accept(SStubClient &client, unsigned id, int state) __asm__("FUN_08c877dc");
    int isKnown(unsigned id) __asm__("FUN_0806ee98");
    void add(SStubClient &client, int state, unsigned id) __asm__("FUN_0806f254");
    void reject(SStubClient &client) __asm__("FUN_08c87790");
};

int CStubRequestHandler::accept(SStubClient &client, unsigned id, int state)
{
    int isAccepted = 0;
    if (isKnown(id)) {
        client.m_state = state;
        reject(client);
    } else {
        add(client, state, id);
        isAccepted = 1;
    }
    return isAccepted;
}
