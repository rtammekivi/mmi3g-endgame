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
