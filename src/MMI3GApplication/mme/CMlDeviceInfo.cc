/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CMlMsgAnwEj=0x0807e738 _ZN7CMlMsgBnwEj=0x0807e738 _ZN7CMlMsgCnwEj=0x0807e738 _ZN7CMlMsgDnwEj=0x0807e738 _ZN7CMlMsgAC1ERKiij=0x085f8cc0 _ZN7CMlMsgBC1ERKiij=0x085f8cc0 _ZN7CMlMsgCC1ERKiij=0x085f8cc0 _ZN7CMlMsgDC1ERKiij=0x085f8cc0 */

struct CMlClient {
    int m_0[2];
    int m_address;
};

struct CMlClientList {
    CMlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CMlPayloadA {
    CMlPayloadA &operator=(const CMlPayloadA &p) __asm__("FUN_085f7528");
    char m_raw[0x28];
};

struct CMlPayloadB {
    CMlPayloadB &operator=(const CMlPayloadB &p) __asm__("FUN_085f749c");
    char m_raw[0x18];
};

struct CMlPayloadC {
    CMlPayloadC &operator=(const CMlPayloadC &p) __asm__("FUN_085f72e4");
    char m_raw[0x28];
};

struct CMlPayloadD {
    CMlPayloadD &operator=(const CMlPayloadD &p) __asm__("FUN_085f7238");
    char m_raw[0x24];
};

struct CMlNested {
    char m_0[0x4c];
    CMlPayloadC m_c;
};

struct CMlMsgA {
    CMlMsgA(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[0xd8];
    CMlPayloadA m_p;
    char m_pad[0x104 - 0xd8 - 0x28];
};

struct CMlMsgB {
    CMlMsgB(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[0xc0];
    CMlPayloadB m_p;
    char m_pad[0x104 - 0xc0 - 0x18];
};

struct CMlMsgC {
    CMlMsgC(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[0x38];
    CMlNested m_n;
    char m_pad[0x104 - 0x38 - 0x74];
};

struct CMlMsgD {
    CMlMsgD(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[0x60];
    CMlPayloadD m_p;
    char m_pad[0x104 - 0x60 - 0x24];
};

class CMlDeviceInfo {
public:
    void setA(const CMlPayloadA &p) __asm__("FUN_085f8248");
    void setB(const CMlPayloadB &p) __asm__("FUN_085f82e8");
    void setC(const CMlPayloadC &p) __asm__("FUN_085f8388");
    void setD(const CMlPayloadD &p) __asm__("FUN_085f8428");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CMlMsgA *msg) __asm__("FUN_0806f404");
    void send(int client, CMlMsgB *msg) __asm__("FUN_0806f404");
    void send(int client, CMlMsgC *msg) __asm__("FUN_0806f404");
    void send(int client, CMlMsgD *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CMlClientList m_clients;
};

void CMlDeviceInfo::setA(const CMlPayloadA &p)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        CMlMsgA *msg = new CMlMsgA(m_clients.at(client).m_address, 0x200, 0x80000003);
        msg->m_p = p;
        send(client, msg);
    }
}

void CMlDeviceInfo::setB(const CMlPayloadB &p)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        CMlMsgB *msg = new CMlMsgB(m_clients.at(client).m_address, 0x200, 0x80000002);
        msg->m_p = p;
        send(client, msg);
    }
}

void CMlDeviceInfo::setC(const CMlPayloadC &p)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        CMlMsgC *msg = new CMlMsgC(m_clients.at(client).m_address, 0x200, 0x80000001);
        CMlNested &n = msg->m_n;
        n.m_c = p;
        send(client, msg);
    }
}

void CMlDeviceInfo::setD(const CMlPayloadD &p)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        CMlMsgD *msg = new CMlMsgD(m_clients.at(client).m_address, 0x200, 0x80000000);
        msg->m_p = p;
        send(client, msg);
    }
}
