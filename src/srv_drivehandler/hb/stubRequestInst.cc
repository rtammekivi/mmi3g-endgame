/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBStubClientC1EjiRK10CHBProcess=0x0806291c _ZN10CHBProcessC1ERKS_=0x0804c38e */

struct CHBProcess {
    CHBProcess(const CHBProcess &p);
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CStubField {
    int m_0;
};

struct CStubRequest {
    const CStubField &at(int off) const { return *(const CStubField *)((const char *)this + off); }
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_id;
    int m_52;
    CStubField m_data;
    CHBProcess sender() const { return m_sender; }
};

class S080687fc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5();
    void handle(const CStubRequest &msg) __asm__("FUN_080687fc");
    char m_4[96];
    int m_busy;
};

void S080687fc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v4(msg.at(56));
            break;
        case 1:
            v5();
            break;
        }
        m_busy = 0;
    }
}

class S0806e738 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    void handle(const CStubRequest &msg) __asm__("FUN_0806e738");
    char m_4[96];
    int m_busy;
};

void S0806e738::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4();
        m_busy = 0;
    }
}

class S08dedcb8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(const CStubField &);
    virtual void v11();
    int check08dedc58(const CHBStubClient &client, unsigned id, int n);
    void handle(const CStubRequest &msg);
    char m_4[96];
    int m_busy;
};

void S08dedcb8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v10(msg.at(56));
            break;
        case 1:
            if (check08dedc58(client, 0x80000000, msg.m_52))
                v11();
            break;
        }
        m_busy = 0;
    }
}
