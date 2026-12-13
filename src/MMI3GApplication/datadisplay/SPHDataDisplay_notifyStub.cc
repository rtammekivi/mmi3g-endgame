/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CDDAttributeList {
public:
    CDDAttributeList &operator=(const CDDAttributeList &l) __asm__("FUN_09170fb0");
    char m_0[32];
};

class CDDVisibilities {
public:
    CDDVisibilities &operator=(const CDDVisibilities &v) __asm__("FUN_09171140");
    int m_visibility;
    int m_command;
};

struct CDDClient { int m_0[2]; int m_address; };
struct CDDClientList { CDDClient &at(int i) __asm__("FUN_08060c80"); int m_0; };

struct CDDNotifyMsg {
    char m_raw[56];
    int m_powerState;
    CDDAttributeList m_frames;
    char m_distanceBar;
    char m_93;
    char m_pad94[2];
    CDDVisibilities m_stateLine;
    CDDVisibilities m_list;
    CDDVisibilities m_rgi;
};

struct CSPHDataDisplayStubNotify {
    void notify(unsigned id) __asm__("FUN_0917173c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CDDNotifyMsg *make(CDDClient &c) __asm__("FUN_09171668");
    void send(int client, CDDNotifyMsg *msg) __asm__("FUN_0806ed8c");
    const int &powerState() const { return m_powerState; }

    char m_0[16];
    CDDClientList m_clients;
    char m_pad[88];
    int m_powerState;
    CDDAttributeList m_frames;
    char m_distanceBar;
    char m_145;
    char m_pad92[2];
    CDDVisibilities m_stateLine;
    CDDVisibilities m_list;
    CDDVisibilities m_rgi;
};

void CSPHDataDisplayStubNotify::notify(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        *(int *)((char *)this + 124 + 48) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_powerState = powerState();
            send(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        *(int *)((char *)this + 124 + 52) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_frames = m_frames;
            send(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        *(int *)((char *)this + 124 + 56) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_distanceBar = m_distanceBar;
            send(client, msg);
        }
        break;
    }
    case 0xc0000006: {
        *(int *)((char *)this + 124 + 60) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_93 = m_145;
            send(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        *(int *)((char *)this + 188) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_stateLine = m_stateLine;
            send(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        *(int *)((char *)this + 192) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_list = m_list;
            send(client, msg);
        }
        break;
    }
    case 0xc0000005: {
        *(int *)((char *)this + 196) = 2;
        client = findClient(id);
        if (client >= 0) {
            CDDNotifyMsg *msg = make(m_clients.at(client));
            msg->m_rgi = m_rgi;
            send(client, msg);
        }
        break;
    }
    }
}
