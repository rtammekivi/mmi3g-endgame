/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x08072630 _ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec _ZN10CHBProcessC1ERKS_=0x08072692 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char stubBaseFile[] __asm__("s_093d4aa4");

struct CHBProcess {
    CHBProcess();
    CHBProcess(const CHBProcess &p);
    bool operator==(const CHBProcess &other) const __asm__("FUN_08072604");
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CHBStubClientList {
    int find(const CHBStubClient &client) __asm__("FUN_08060c28");
    CHBStubClient &at(int i) __asm__("FUN_08060c80");
    void remove(int from, int to) __asm__("FUN_0806162c");
    int insert(const CHBStubClient &client) __asm__("FUN_080615b8");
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
    void setSender(const void *sender) __asm__("FUN_0806ffe4");
    char m_4[32];
    unsigned m_id;
    int m_state;
};

class CHBStubBase {
public:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int i, CHBMessage *msg) __asm__("FUN_0806f2a0");
    bool hasClient(unsigned id) __asm__("FUN_0806ee98");
    void sendResponse(int i, CHBMessage *msg) __asm__("FUN_0806f404");
    void sendAttribute(int i, CHBMessage *msg) __asm__("FUN_0806ed8c");
    void removeClients(const CHBProcess &process, unsigned *ids, int &count) __asm__("FUN_0806f5a4");
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");

private:
    char m_0[16];
    CHBStubClientList m_clients;
};

int CHBStubBase::findClient(unsigned id)
{
    CHBStubClient client(id, -1, CHBProcess());
    return m_clients.find(client);
}

void CHBStubBase::send(int i, CHBMessage *msg)
{
    int first = -1;
    unsigned id = msg->m_id;
    msg->setSender((char *)this + 52);
    bool more;
    CHBMessage *next;
    do {
        CHBStubClientList &list = m_clients;
        if (list.at(i).m_state > 0)
            msg->m_state = list.at(i).m_state;
        else
            msg->m_state = -list.at(i).m_state;
        if (list.at(i).m_state > 0) {
            list.remove(i, i);
        } else {
            if (list.at(i).m_state != 0) {
                if (first != -1)
                    hbAssertFailed(288, stubBaseFile);
                first = i;
            }
            i++;
        }
        more = false;
        if (i < m_clients.m_count && list.at(i).m_id == id)
            more = true;
        next = 0;
        if (more)
            next = msg->clone(m_clients.at(i).m_process);
        deliver(msg);
        msg = next;
    } while (more);
    if (first >= 0) {
        CHBStubClient client(m_clients.at(first).m_id, 0, CHBProcess(m_clients.at(first).m_process));
        m_clients.remove(first, first);
        m_clients.insert(client);
    }
    if (next)
        hbAssertFailed(310, stubBaseFile);
}

bool CHBStubBase::hasClient(unsigned id)
{
    bool found = false;
    CHBStubClient client(id, -1, CHBProcess());
    CHBStubClientList &list = m_clients;
    int i = list.find(client);
    if (i >= 0) {
        do {
            found = list.at(i++).m_state != 0;
        } while (!found && i < m_clients.m_count && list.at(i).m_id == id);
    }
    return found;
}

void CHBStubBase::sendResponse(int i, CHBMessage *msg)
{
    int first = -1;
    unsigned id = msg->m_id;
    bool more;
    CHBMessage *next;
    do {
        CHBStubClientList &list = m_clients;
        if (list.at(i).m_state > 0) {
            msg->m_state = list.at(i).m_state;
        } else {
            msg->m_state = -list.at(i).m_state;
            if (list.at(i).m_state < 0) {
                CHBStubClient client(id, 0, CHBProcess(list.at(i).m_process));
                int pending = list.find(client);
                if (pending >= 0)
                    list.remove(pending, pending);
            }
        }
        if (list.at(i).m_state > 0) {
            list.remove(i, i);
        } else {
            if (list.at(i).m_state != 0) {
                if (first != -1)
                    hbAssertFailed(230, stubBaseFile);
                first = i;
            }
            i++;
        }
        more = false;
        if (i < m_clients.m_count && list.at(i).m_id == id)
            more = true;
        next = 0;
        if (more)
            next = msg->clone(m_clients.at(i).m_process);
        deliver(msg);
        msg = next;
    } while (more);
    if (first >= 0) {
        CHBStubClient client(m_clients.at(first).m_id, 0, CHBProcess(m_clients.at(first).m_process));
        m_clients.remove(first, first);
        m_clients.insert(client);
    }
    if (next)
        hbAssertFailed(251, stubBaseFile);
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
