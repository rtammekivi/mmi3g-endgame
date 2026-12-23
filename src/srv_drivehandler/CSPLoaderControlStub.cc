/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x0804c32c _ZN10CHBProcessC1ERKS_=0x0804c38e _ZN13CHBStubClientC1EjiRK10CHBProcess=0x0806291c _ZN10CHBVersionD1Ev=0x0805b37e */
extern "C" void *memcpy(void *to, const void *from, unsigned size);

struct CHBProcess {
    CHBProcess();
    CHBProcess(const CHBProcess &p);
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

static inline CHBStubClient anyClient(const int *ids, int i)
{
    CHBProcess process;
    return CHBStubClient(ids[i], -1, process);
}

static inline CHBStubClient anyClient(unsigned id)
{
    CHBProcess process;
    return CHBStubClient(id, -1, process);
}

struct CHBStubClientList {
    int find(const CHBStubClient &client) __asm__("FUN_08062ca4");
    int insert(const CHBStubClient &client) __asm__("FUN_08063194");
    void remove(const CHBStubClient &client) __asm__("FUN_08063280");
    int m_count;
    char m_4[32];
};

struct CHBVersion {
    ~CHBVersion();
    char m_0[8];
};

struct CSPLoaderInfo {
    char m_0[0x10c];
};

struct CSPDiscInfo {
    char m_0[0x17c];
    bool operator==(const CSPDiscInfo &info) const __asm__("FUN_0806cbd8");
    void set(const CSPDiscInfo &info) { memcpy(this, &info, sizeof(info)); }
};

struct CSPLoaderRequest {
    CHBProcess sender() const { return m_sender; }
    template <class T> const T &at(int offset) const { return *(const T *)((const char *)this + offset); }

    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_id;
};

struct CSPLoaderReply {
    void setDoor(const int &door) { m_door = door; }
    void setVersion(const CHBVersion &version) __asm__("FUN_080711d8");

    char m_0[56];
    CSPLoaderInfo m_info;
    CSPDiscInfo m_disc;
    int m_door;
};

class CSPLoaderControlStub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBVersion version();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void open(const int &path);
    virtual void close();
    virtual void load();
    virtual void eject();
    virtual void insert();
    virtual void setPower(const bool &on);
    virtual void setLock(const bool &on);
    virtual void reset();
    virtual void select(const int &slot);
    virtual void trace(const int &level);
    virtual void attributeAdded(const unsigned &id);
    virtual void attributeRemoved(const unsigned &id);

    void onRequest(const CSPLoaderRequest &request) __asm__("FUN_08062a50");
    void onNotify(const CSPLoaderRequest &request) __asm__("FUN_080632b8");
    CSPLoaderReply *createReply(const CHBStubClient *client) __asm__("FUN_08062b38");
    void attributesOf(const CHBProcess &process, int *ids, int &count) __asm__("FUN_08071958");
    void setDiscInfo(const CSPDiscInfo &info) __asm__("FUN_08062e94");
    void setDoor(const int &door) __asm__("FUN_08062e54");
    void notifyAttribute(unsigned id) __asm__("FUN_08062d10");
    void deliver(CSPLoaderReply *reply) __asm__("FUN_080714a4");

private:
    char m_4[12];
    CHBStubClientList m_clients;
    char m_52[48];
    int m_busy;
    int m_104;
    CSPLoaderInfo m_info;
    CSPDiscInfo m_disc;
    int m_door;
    int m_valid[3];
};

void CSPLoaderControlStub::onRequest(const CSPLoaderRequest &request)
{
    CHBStubClient client(request.m_id, 0, request.sender());
    if (request.m_kind == 0x100) {
        switch (request.m_id) {
        case 7:
            reset();
            break;
        case 3:
            eject();
            break;
        case 6:
            setLock(request.at<bool>(72));
            break;
        case 4:
            insert();
            break;
        case 2:
            load();
            break;
        case 5:
            setPower(request.at<bool>(72));
            break;
        case 8:
            select(request.at<int>(76));
            break;
        case 9:
            trace(request.at<int>(80));
            break;
        case 0:
            open(request.at<int>(56));
            break;
        case 1:
            close();
            break;
        }
        m_busy = 0;
    }
}

void CSPLoaderControlStub::onNotify(const CSPLoaderRequest &request)
{
    int kind = request.m_kind;
    if (kind == 0x104) {
        int ids[15];
        int count = 15;
        attributesOf(request.m_sender, ids, count);
        for (int i = 0; i < count; i++) {
            if (m_clients.find(anyClient(ids, i)) < 0)
                attributeRemoved(ids[i]);
        }
        return;
    }
    CHBStubClient client(request.m_id, 0, request.sender());
    CHBStubClient any(anyClient(request.m_id));
    if (kind == 0x102) {
        if (m_clients.find(client) >= 0) {
            m_clients.remove(client);
            if (m_clients.find(any) < 0) {
                unsigned id = request.m_id;
                attributeRemoved(id);
            }
        }
    }
    if (kind == 0x101) {
        if (m_clients.find(any) < 0) {
            unsigned id = request.m_id;
            attributeAdded(id);
        }
        m_clients.insert(client);
        CSPLoaderReply *reply = 0;
        switch (request.m_id) {
        case 0xfffffffe:
            reply = createReply(&client);
            reply->setVersion(version());
            break;
        case 0xc0000000:
            if (m_valid[0] != 2)
                return;
            reply = createReply(&client);
            memcpy(&reply->m_info, &m_info, sizeof(m_info));
            break;
        case 0xc0000001:
            if (m_valid[1] != 2)
                return;
            reply = createReply(&client);
            memcpy(&reply->m_disc, &m_disc, sizeof(m_disc));
            break;
        case 0xc0000002:
            if (m_valid[2] != 2)
                return;
            reply = createReply(&client);
            reply->setDoor(m_door);
            break;
        }
        if (reply)
            deliver(reply);
    }
}

void CSPLoaderControlStub::setDoor(const int &door)
{
    if (m_valid[2] != 2 || m_door != door) {
        m_door = door;
        notifyAttribute(0xc0000002);
    }
}

void CSPLoaderControlStub::setDiscInfo(const CSPDiscInfo &info)
{
    if (m_valid[1] != 2 || !(m_disc == info)) {
        m_disc.set(info);
        notifyAttribute(0xc0000001);
    }
}
