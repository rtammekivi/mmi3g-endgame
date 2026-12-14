/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec _ZN10CHBProcessC1ERKS_=0x08072692 */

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
    const CStubField &at(int off) const { return *(const CStubField *)((const char *)this + off); }
    template <class T> const T &get(int off) const { return *(const T *)((const char *)this + off); }
    int m_0;
};

struct CStubRequest {
    const CStubField &at(int off) const { return *(const CStubField *)((const char *)this + off); }
    template <class T> const T &get(int off) const { return *(const T *)((const char *)this + off); }
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_id;
    int m_52;
    CStubField m_data;
    CHBProcess sender() const { return m_sender; }
};

class S08c87834 {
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
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &, const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    int check08c877dc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08c877dc");
    void handle(const CStubRequest &msg) __asm__("FUN_08c87834");
    char m_4[96];
    int m_busy;
};

void S08c87834::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check08c877dc(client, 0x80000000, msg.m_52))
                v9(msg.m_data.at(0));
            break;
        case 5:
            v13(msg.m_data.at(56));
            break;
        case 10:
            if (check08c877dc(client, 0x80000006, msg.m_52))
                v19(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 3:
            if (check08c877dc(client, 0x80000003, msg.m_52))
                v10(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(8));
            break;
        case 11:
            if (check08c877dc(client, 0x80000007, msg.m_52))
                v20(msg.m_data.at(0), msg.m_data.at(112), msg.m_data.at(28), msg.m_data.at(116), msg.m_data.at(120));
            break;
        case 9:
            if (check08c877dc(client, 0x80000005, msg.m_52))
                v18(msg.m_data.at(0), msg.m_data.at(92));
            break;
        case 12:
            if (check08c877dc(client, 0x80000008, msg.m_52))
                v21(msg.m_data.at(0), msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(4));
            break;
        case 2:
            if (check08c877dc(client, 0x80000002, msg.m_52))
                v12(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(36));
            break;
        case 1:
            if (check08c877dc(client, 0x80000001, msg.m_52))
                v11(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(28));
            break;
        case 13:
            if (check08c877dc(client, 0x80000009, msg.m_52))
                v22(msg.m_data.at(0), msg.m_data.at(140));
            break;
        case 8:
            v17(msg.m_data.at(88));
            break;
        case 7:
            v16(msg.m_data.at(84));
            break;
        case 6:
            v15(msg.m_data.at(80));
            break;
        case 4:
            if (check08c877dc(client, 0x80000004, msg.m_52))
                v14(msg.m_data.at(0), msg.m_data.at(76));
            break;
        }
        m_busy = 0;
    }
}

