/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x0804c32c _ZN13CHBStubClientC1EjiRK10CHBProcess=0x0806291c */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char stubBaseFile[] __asm__("s_0807dbd8");

struct CHBProcess {
    CHBProcess();
    CHBProcess(const CHBProcess &p);
    bool operator==(const CHBProcess &other) const __asm__("FUN_0804c300");
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CHBStubClientList {
    int find(const CHBStubClient &client) __asm__("FUN_08062ca4");
    CHBStubClient &at(int i) __asm__("FUN_08062cfc");
    void remove(int from, int to) __asm__("FUN_08063208");
    int insert(const CHBStubClient &client) __asm__("FUN_08063194");
    int m_count;
    char m_4[32];
};

class CHBMessage {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual CHBMessage *clone(const CHBProcess &process);
    void setSender(const void *sender) __asm__("FUN_0805c06c");
    char m_4[32];
    unsigned m_id;
    int m_state;
};

class CHBStubBase {
public:
    int findClient(unsigned id) __asm__("FUN_080716e4");
    void sendAttribute(int i, CHBMessage *msg) __asm__("FUN_08071628");
    void removeClients(const CHBProcess &process, unsigned *ids, int &count) __asm__("FUN_08071958");
    void deliver(CHBMessage *msg) __asm__("FUN_080714a4");

private:
    char m_0[16];
    CHBStubClientList m_clients;
};

int CHBStubBase::findClient(unsigned id)
{
    CHBStubClient client(id, -1, CHBProcess());
    return m_clients.find(client);
}

void CHBStubBase::sendAttribute(int i, CHBMessage *msg)
{
    unsigned id = msg->m_id;
    msg->setSender((char *)this + 52);
    bool more;
    CHBMessage *next;
    do {
        i++;
        CHBStubClientList &list = m_clients;
        more = false;
        if (i < m_clients.m_count && list.at(i).m_id == id)
            more = true;
        next = 0;
        if (more)
            next = msg->clone(list.at(i).m_process);
        deliver(msg);
        msg = next;
    } while (more);
    if (next)
        hbAssertFailed(345, stubBaseFile);
}

void CHBStubBase::removeClients(const CHBProcess &process, unsigned *ids, int &count)
{
    int capacity = count;
    count = 0;
    for (int i = m_clients.m_count - 1; i >= 0; i--) {
        CHBStubClientList &list = m_clients;
        if (list.at(i).m_process == process) {
            if (count < capacity) {
                ids[count] = list.at(i).m_id;
                count++;
            }
            list.remove(i, i);
        }
    }
}
