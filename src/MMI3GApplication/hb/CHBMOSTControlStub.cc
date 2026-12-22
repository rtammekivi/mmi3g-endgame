/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMOSTControlClient {
    int m_0[2];
    int m_address;
};

class CHBMOSTControlClients {
public:
    CHBMOSTControlClient &at(int index) __asm__("FUN_08060c80");

    int m_count;
};

struct CHBMOSTControlAttributes {
    int m_0[14];
    char m_first;
    int m_second;
};

class CHBMOSTControlStub {
public:
    void attributeChanged(unsigned id) __asm__("FUN_08c56b24");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CHBMOSTControlAttributes *createAttributes(CHBMOSTControlClient &client) __asm__("FUN_08c56928");
    void send(int client, CHBMOSTControlAttributes *attributes) __asm__("FUN_0806ed8c");
    const char &first() const { return m_first; }
    const int &second() const { return m_second; }

private:
    int m_0[4];
    CHBMOSTControlClients m_clients;
    int m_20[22];
    char m_first;
    int m_second;
    int m_firstStatus;
    int m_secondStatus;
};

void CHBMOSTControlStub::attributeChanged(unsigned id)
{
    switch (id) {
    case 0xc0000000: {
        m_firstStatus = 2;
        int client = findClient(id);
        if (client >= 0) {
            CHBMOSTControlAttributes *attributes = createAttributes(m_clients.at(client));
            attributes->m_first = first();
            send(client, attributes);
        }
        break;
    }
    case 0xc0000001: {
        m_secondStatus = 2;
        int client = findClient(id);
        if (client >= 0) {
            CHBMOSTControlAttributes *attributes = createAttributes(m_clients.at(client));
            attributes->m_second = second();
            send(client, attributes);
        }
        break;
    }
    }
}
