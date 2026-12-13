/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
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

class S08443084 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08443084");
    char m_4[96];
    int m_busy;
};

void S08443084::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v7(msg.at(60));
            break;
        case 0:
            v6(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S084528e4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_084528e4");
    char m_4[96];
    int m_busy;
};

void S084528e4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56));
        m_busy = 0;
    }
}

class S0847aa6c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0847aa6c");
    char m_4[96];
    int m_busy;
};

void S0847aa6c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v5(msg.at(56));
        m_busy = 0;
    }
}

class S085243f4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    void handle(const CStubRequest &msg) __asm__("FUN_085243f4");
    char m_4[96];
    int m_busy;
};

void S085243f4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v5();
            break;
        case 1:
            v6();
            break;
        }
        m_busy = 0;
    }
}

class S0853efd4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0853efd4");
    char m_4[96];
    int m_busy;
};

void S0853efd4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56));
        m_busy = 0;
    }
}

class S085f1504 {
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
    virtual void v10();
    virtual void v11();
    virtual void v12(const CStubField &);
    virtual void v13();
    int check085f14a4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_085f14a4");
    void handle(const CStubRequest &msg) __asm__("FUN_085f1504");
    char m_4[96];
    int m_busy;
};

void S085f1504::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check085f14a4(client, 0x80000000, msg.m_52))
                v12(msg.at(56));
            break;
        case 1:
            if (check085f14a4(client, 0x80000001, msg.m_52))
                v13();
            break;
        }
        m_busy = 0;
    }
}

class S085f9c54 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_085f9c54");
    char m_4[96];
    int m_busy;
};

void S085f9c54::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v4();
            break;
        case 0:
            v5(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S086bf7e8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    void handle(const CStubRequest &msg) __asm__("FUN_086bf7e8");
    char m_4[96];
    int m_busy;
};

void S086bf7e8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4();
        m_busy = 0;
    }
}

class S0870350c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5();
    void handle(const CStubRequest &msg) __asm__("FUN_0870350c");
    char m_4[96];
    int m_busy;
};

void S0870350c::handle(const CStubRequest &msg)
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

class S087054f0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_087054f0");
    char m_4[96];
    int m_busy;
};

void S087054f0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v4(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 1:
            v5(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S08707be0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08707be0");
    char m_4[96];
    int m_busy;
};

void S08707be0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v6(msg.at(56), msg.at(60), msg.at(64));
        m_busy = 0;
    }
}

class S08725c3c {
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
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08725c3c");
    char m_4[96];
    int m_busy;
};

void S08725c3c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v10(msg.at(56));
            break;
        case 1:
            v11(msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S088d274c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    virtual void v5(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_088d274c");
    char m_4[96];
    int m_busy;
};

void S088d274c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v5(msg.at(60));
            break;
        case 0:
            v4(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S088d37c0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    void handle(const CStubRequest &msg) __asm__("FUN_088d37c0");
    char m_4[96];
    int m_busy;
};

void S088d37c0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4();
        m_busy = 0;
    }
}

class S089c9240 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_089c9240");
    char m_4[96];
    int m_busy;
};

void S089c9240::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v5(msg.at(56));
        m_busy = 0;
    }
}

class S08c74670 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    void handle(const CStubRequest &msg) __asm__("FUN_08c74670");
    char m_4[96];
    int m_busy;
};

void S08c74670::handle(const CStubRequest &msg)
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
    int check08dedc58(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08dedc58");
    void handle(const CStubRequest &msg) __asm__("FUN_08dedcb8");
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

class S08fb985c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int check08fb97fc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08fb97fc");
    void handle(const CStubRequest &msg) __asm__("FUN_08fb985c");
    char m_4[96];
    int m_busy;
};

void S08fb985c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check08fb97fc(client, 0x80000000, msg.m_52))
                v4();
        }
        m_busy = 0;
    }
}

class S0902dadc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0902dadc");
    char m_4[96];
    int m_busy;
};

void S0902dadc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56), msg.at(72));
        m_busy = 0;
    }
}

class S090311f0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int check09031190(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09031190");
    void handle(const CStubRequest &msg) __asm__("FUN_090311f0");
    char m_4[96];
    int m_busy;
};

void S090311f0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check09031190(client, 0x80000000, msg.m_52))
                v4();
        }
        m_busy = 0;
    }
}

class S09068d14 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6();
    void handle(const CStubRequest &msg) __asm__("FUN_09068d14");
    char m_4[96];
    int m_busy;
};

void S09068d14::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v5(msg.at(56));
            break;
        case 1:
            v6();
            break;
        }
        m_busy = 0;
    }
}

class S0906e5ec {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    int check0906e58c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0906e58c");
    void handle(const CStubRequest &msg) __asm__("FUN_0906e5ec");
    char m_4[96];
    int m_busy;
};

void S0906e5ec::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check0906e58c(client, 0x80000000, msg.m_52))
                v6(msg.at(56));
        }
        m_busy = 0;
    }
}

class S09070050 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    int check0906fff0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0906fff0");
    void handle(const CStubRequest &msg) __asm__("FUN_09070050");
    char m_4[96];
    int m_busy;
};

void S09070050::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check0906fff0(client, 0x80000001, msg.m_52))
                v5(msg.at(72), msg.at(76), msg.at(108));
            break;
        case 0:
            if (check0906fff0(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S09121900 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    int check091218a0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091218a0");
    void handle(const CStubRequest &msg) __asm__("FUN_09121900");
    char m_4[96];
    int m_busy;
};

void S09121900::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check091218a0(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(60));
        }
        m_busy = 0;
    }
}

class S09122458 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09122458");
    char m_4[96];
    int m_busy;
};

void S09122458::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56), msg.at(60));
        m_busy = 0;
    }
}

class S0913b1e0 {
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
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0913b1e0");
    char m_4[96];
    int m_busy;
};

void S0913b1e0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v9(msg.at(56), msg.at(60));
            break;
        case 1:
            v10(msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S0913fdb4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    int check0913fd54(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0913fd54");
    void handle(const CStubRequest &msg) __asm__("FUN_0913fdb4");
    char m_4[96];
    int m_busy;
};

void S0913fdb4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v8(msg.at(56));
            break;
        case 1:
            if (check0913fd54(client, 0x80000000, msg.m_52))
                v9(msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S0916094c {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0916094c");
    char m_4[96];
    int m_busy;
};

void S0916094c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v29(msg.at(56));
        m_busy = 0;
    }
}

class S091670b4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int check09167054(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09167054");
    void handle(const CStubRequest &msg) __asm__("FUN_091670b4");
    char m_4[96];
    int m_busy;
};

void S091670b4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check09167054(client, 0x80000000, msg.m_52))
                v4();
        }
        m_busy = 0;
    }
}

class S09179174 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    virtual void v5();
    int check09179114(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09179114");
    void handle(const CStubRequest &msg) __asm__("FUN_09179174");
    char m_4[96];
    int m_busy;
};

void S09179174::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check09179114(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 1:
            if (check09179114(client, 0x80000001, msg.m_52))
                v5();
            break;
        }
        m_busy = 0;
    }
}

class S0917fa0c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0917fa0c");
    char m_4[96];
    int m_busy;
};

void S0917fa0c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56));
        m_busy = 0;
    }
}

class S09189d00 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    int check09189ca0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09189ca0");
    void handle(const CStubRequest &msg) __asm__("FUN_09189d00");
    char m_4[96];
    int m_busy;
};

void S09189d00::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check09189ca0(client, 0x80000000, msg.m_52))
                v4(msg.at(56));
        }
        m_busy = 0;
    }
}

class S0918b0e8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    int check0918b088(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0918b088");
    void handle(const CStubRequest &msg) __asm__("FUN_0918b0e8");
    char m_4[96];
    int m_busy;
};

void S0918b0e8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check0918b088(client, 0x80000001, msg.m_52))
                v5();
            break;
        case 0:
            v4();
            break;
        }
        m_busy = 0;
    }
}

class S091930f8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091930f8");
    char m_4[96];
    int m_busy;
};

void S091930f8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v7(msg.at(56));
        m_busy = 0;
    }
}

class S09196c98 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09196c98");
    char m_4[96];
    int m_busy;
};

void S09196c98::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56), msg.at(60), msg.at(64));
        m_busy = 0;
    }
}

class S09198268 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09198268");
    char m_4[96];
    int m_busy;
};

void S09198268::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56));
        m_busy = 0;
    }
}

class S091a1b14 {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091a1b14");
    char m_4[96];
    int m_busy;
};

void S091a1b14::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v17(msg.at(64));
            break;
        case 0:
            v16(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S091a48f0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091a48f0");
    char m_4[96];
    int m_busy;
};

void S091a48f0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v7(msg.at(56));
            break;
        case 0:
            v6(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S091af97c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    int check091af91c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091af91c");
    void handle(const CStubRequest &msg) __asm__("FUN_091af97c");
    char m_4[96];
    int m_busy;
};

void S091af97c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v6(msg.at(56));
            break;
        case 1:
            if (check091af91c(client, 0x80000001, msg.m_52))
                v7(msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S091b14c0 {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091b14c0");
    char m_4[96];
    int m_busy;
};

void S091b14c0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v17(msg.at(56), msg.at(60));
        m_busy = 0;
    }
}

class S091ba42c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091ba42c");
    char m_4[96];
    int m_busy;
};

void S091ba42c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v6(msg.at(56));
            break;
        case 0:
            v7(msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S091bd3fc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091bd3fc");
    char m_4[96];
    int m_busy;
};

void S091bd3fc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v9(msg.at(58));
            break;
        case 0:
            v8(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S091c7d9c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    int check091c7d3c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091c7d3c");
    void handle(const CStubRequest &msg) __asm__("FUN_091c7d9c");
    char m_4[96];
    int m_busy;
};

void S091c7d9c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check091c7d3c(client, 0x80000001, msg.m_52))
                v4(msg.at(56), msg.at(72));
        }
        m_busy = 0;
    }
}

class S091c9388 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    int check091c9328(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091c9328");
    void handle(const CStubRequest &msg) __asm__("FUN_091c9388");
    char m_4[96];
    int m_busy;
};

void S091c9388::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v6(msg.at(56));
            break;
        case 0:
            if (check091c9328(client, 0x80000000, msg.m_52))
                v5();
            break;
        }
        m_busy = 0;
    }
}

class S091d123c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    int check091d11dc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091d11dc");
    void handle(const CStubRequest &msg) __asm__("FUN_091d123c");
    char m_4[96];
    int m_busy;
};

void S091d123c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check091d11dc(client, 0x80000000, msg.m_52))
                v4();
        }
        m_busy = 0;
    }
}

class S091d27bc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091d27bc");
    char m_4[96];
    int m_busy;
};

void S091d27bc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v5(msg.at(56));
        m_busy = 0;
    }
}

class S091d3aec {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091d3aec");
    char m_4[96];
    int m_busy;
};

void S091d3aec::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56));
        m_busy = 0;
    }
}

