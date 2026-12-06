/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN22CSGVideoManagementMsg0nwEj=0x0807e738 _ZN22CSGVideoManagementMsg0C1ERKiij=0x0847b290 */

struct CSGVideoManagementClient {
    int m_0[2];
    int m_address;
};

struct CSGVideoManagementClientList {
    CSGVideoManagementClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSGVideoManagementSub {
    int m_w[24];
};

struct CSGVideoManagementMsg0 {
    CSGVideoManagementMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[80];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSGVideoManagementSub &sub(int off) { return *(CSGVideoManagementSub *)(m_raw + off); }
};

class CSGVideoManagement {
public:
    void post80000000(const int &a, const int &b) __asm__("FUN_0847acec");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGVideoManagementMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSGVideoManagementClientList m_clients;
};

void CSGVideoManagement::post80000000(const int &a, const int &b)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGVideoManagementMsg0 *msg = new CSGVideoManagementMsg0(address, 0x200, 0x80000000);
        CSGVideoManagementSub &s = msg->sub(56);
        s.m_w[4] = a;
        s.m_w[5] = b;
        send(client, msg);
    }
}
