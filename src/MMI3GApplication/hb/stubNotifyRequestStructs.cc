/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x08072630 _ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec _ZN10CHBProcessC1ERKS_=0x08072692 _ZN7CHBDataD1Ev=0x08084da2 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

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
    int find(const CHBStubClient &client) __asm__("FUN_08060c28");
    int insert(const CHBStubClient &client) __asm__("FUN_080615b8");
    void remove(const CHBStubClient &client) __asm__("FUN_080616a4");
    int m_count;
    char m_4[32];
};

struct CHBData {
    ~CHBData();
    char m_0[8];
};

struct CHBMessage {
};

template <class T> struct CHBField {
    T m_value;
    void set(const T &v) { m_value = v; }
};

struct CNotifyRequest {
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_attr;
    CHBProcess sender() const { return m_sender; }
};

struct V08168324_081152c8 {
    V08168324_081152c8 & operator=(const V08168324_081152c8 &o) __asm__("FUN_081152c8");
    char m_0[16];
};

struct V08168324_081153c4 {
    V08168324_081153c4 & operator=(const V08168324_081153c4 &o) __asm__("FUN_081153c4");
    char m_0[16];
};

struct V08168324_0811695c {
    V08168324_0811695c & operator=(const V08168324_0811695c &o) __asm__("FUN_0811695c");
    char m_0[28];
};

struct V08168324_08121778 {
    V08168324_08121778 & operator=(const V08168324_08121778 &o) __asm__("FUN_08121778");
    char m_0[20];
};

struct V08168324_08123e94 {
    V08168324_08123e94 & operator=(const V08168324_08123e94 &o) __asm__("FUN_08123e94");
    char m_0[52];
};

struct V08168324_08166c38 {
    void operator=(const V08168324_08166c38 &o) __asm__("FUN_08166c38");
    char m_0[20];
};

struct V08168324_08166d5c {
    V08168324_08166d5c & operator=(const V08168324_08166d5c &o) __asm__("FUN_08166d5c");
    char m_0[24];
};

struct V08168324_08166e30 {
    V08168324_08166e30 & operator=(const V08168324_08166e30 &o) __asm__("FUN_08166e30");
    char m_0[20];
};

struct V08168324_08d31550 {
    V08168324_08d31550 & operator=(const V08168324_08d31550 &o) __asm__("FUN_08d31550");
    char m_0[24];
};

struct V08168324_08d66378 {
    V08168324_08d66378 & operator=(const V08168324_08d66378 &o) __asm__("FUN_08d66378");
    char m_0[8];
};

struct V08168324_08d667cc {
    V08168324_08d667cc & operator=(const V08168324_08d667cc &o) __asm__("FUN_08d667cc");
    char m_0[16];
};

struct V08168324_08d6731c {
    V08168324_08d6731c & operator=(const V08168324_08d6731c &o) __asm__("FUN_08d6731c");
    char m_0[20];
};

struct V08168324_08d67c24 {
    V08168324_08d67c24 & operator=(const V08168324_08d67c24 &o) __asm__("FUN_08d67c24");
    char m_0[168];
};

struct V08168324_08d68180 {
    V08168324_08d68180 & operator=(const V08168324_08d68180 &o) __asm__("FUN_08d68180");
    char m_0[88];
};

struct V08168324_w2 {
    V08168324_w2 &operator=(const V08168324_w2 &o) { m_0 = o.m_0; m_4 = o.m_4; return *this; }
    int m_0;
    int m_4;
};

struct D08168324 {
    int m_f1;
    char m_f2;
    char m_pad0[3];
    int m_f3;
    int m_f4;
    V08168324_08166e30 m_f5;
    V08168324_0811695c m_f6;
    V08168324_081153c4 m_f7;
    V08168324_081153c4 m_f8;
    int m_f9;
    int m_f10;
    int m_f11;
    V08168324_08d667cc m_f12;
    V08168324_081152c8 m_f13;
    int m_f14;
    int m_f15;
    int m_f16;
    V08168324_w2 m_f17;
    V08168324_08d66378 m_f18;
    short m_f19;
    char m_pad1[2];
    int m_f20;
    V08168324_08166c38 m_f21;
    V08168324_08d67c24 m_f22;
    int m_f23;
    V08168324_08121778 m_f24;
    V08168324_08121778 m_f25;
    int m_f26;
    V08168324_08d68180 m_f27;
    int m_f28;
    int m_f29;
    float m_f30;
    V08168324_08d6731c m_f31;
    V08168324_08d31550 m_f32;
    int m_f33;
    int m_f34;
    V08168324_08123e94 m_f35;
    V08168324_08166d5c m_f36;
    void set1(const int &v) { m_f1 = v; }
    void set2(const char &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const V08168324_08166e30 &v) { m_f5 = v; }
    void set6(const V08168324_0811695c &v) { m_f6 = v; }
    void set7(const V08168324_081153c4 &v) { m_f7 = v; }
    void set8(const V08168324_081153c4 &v) { m_f8 = v; }
    void set9(const int &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const int &v) { m_f11 = v; }
    void set12(const V08168324_08d667cc &v) { m_f12 = v; }
    void set13(const V08168324_081152c8 &v) { m_f13 = v; }
    void set14(const int &v) { m_f14 = v; }
    void set15(const int &v) { m_f15 = v; }
    void set16(const int &v) { m_f16 = v; }
    void set17(const V08168324_w2 &v) { m_f17 = v; }
    void set18(const V08168324_08d66378 &v) { m_f18 = v; }
    void set19(const short &v) { m_f19 = v; }
    void set20(const int &v) { m_f20 = v; }
    void set21(const V08168324_08166c38 &v) { *(V08168324_08166c38 *)this = v; }
    void set22(const V08168324_08d67c24 &v) { m_f22 = v; }
    void set23(const int &v) { m_f23 = v; }
    void set24(const V08168324_08121778 &v) { m_f24 = v; }
    void set25(const V08168324_08121778 &v) { m_f25 = v; }
    void set26(const int &v) { m_f26 = v; }
    void set27(const V08168324_08d68180 &v) { m_f27 = v; }
    void set28(const int &v) { m_f28 = v; }
    void set29(const int &v) { m_f29 = v; }
    void set30(const float &v) { m_f30 = v; }
    void set31(const V08168324_08d6731c &v) { m_f31 = v; }
    void set32(const V08168324_08d31550 &v) { m_f32 = v; }
    void set33(const int &v) { m_f33 = v; }
    void set34(const int &v) { m_f34 = v; }
    void set35(const V08168324_08123e94 &v) { m_f35 = v; }
    void set36(const V08168324_08166d5c &v) { m_f36 = v; }
};

struct M08168324 : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08168324 m_data;
};

M08168324 *create08168324_0(void *x, const CHBStubClient *c) __asm__("FUN_0816602c");

class S08168324 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08168324");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    int m_v1;
    char m_v2;
    char m_pad1[3];
    int m_v3;
    int m_v4;
    V08168324_08166e30 m_v5;
    V08168324_0811695c m_v6;
    V08168324_081153c4 m_v7;
    V08168324_081153c4 m_v8;
    int m_v9;
    int m_v10;
    int m_v11;
    V08168324_08d667cc m_v12;
    V08168324_081152c8 m_v13;
    int m_v14;
    int m_v15;
    int m_v16;
    V08168324_w2 m_v17;
    V08168324_08d66378 m_v18;
    short m_v19;
    char m_pad2[2];
    int m_v20;
    V08168324_08166c38 m_v21;
    V08168324_08d67c24 m_v22;
    int m_v23;
    V08168324_08121778 m_v24;
    V08168324_08121778 m_v25;
    int m_v26;
    V08168324_08d68180 m_v27;
    int m_v28;
    int m_v29;
    float m_v30;
    V08168324_08d6731c m_v31;
    V08168324_08d31550 m_v32;
    int m_v33;
    int m_v34;
    V08168324_08123e94 m_v35;
    V08168324_08166d5c m_v36;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
    int m_s15;
    int m_s16;
    int m_s17;
    int m_s18;
    int m_s19;
    int m_s20;
    int m_s21;
    int m_s22;
    int m_s23;
    int m_s24;
    int m_s25;
    int m_s26;
    int m_s27;
    int m_s28;
    int m_s29;
    int m_s30;
    int m_s31;
    int m_s32;
    int m_s33;
    int m_s34;
    int m_s35;
    int m_s36;
};

void S08168324::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[110];
        int n = 110;
        attributesOf(msg.m_sender, ids, n);
        for (int i = 0; i < n; i++) {
            if (m_clients.find(anyClient(ids, i)) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(anyClient(msg.m_attr));
    if (kind == 0x102) {
        if (m_clients.find(client) >= 0) {
            m_clients.remove(client);
            if (m_clients.find(any) < 0) {
                unsigned id = msg.m_attr;
                last(id);
            }
        }
    }
    if (kind == 0x101) {
        if (m_clients.find(any) < 0) {
            unsigned id = msg.m_attr;
            first(id);
        }
        m_clients.insert(client);
        M08168324 *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08168324_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000003:
            if (m_s2 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000013:
            if (m_s3 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000004:
            if (m_s4 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc000001b:
            if (m_s5 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000006:
            if (m_s6 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000017:
            if (m_s7 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000002:
            if (m_s8 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000021:
            if (m_s9 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc000001c:
            if (m_s10 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000001a:
            if (m_s11 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc0000007:
            if (m_s12 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc0000009:
            if (m_s13 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc0000008:
            if (m_s14 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        case 0xc0000001:
            if (m_s15 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set15(m_v15);
            }
            break;
        case 0xc0000020:
            if (m_s16 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set16(m_v16);
            }
            break;
        case 0xc000000c:
            if (m_s17 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set17(m_v17);
            }
            break;
        case 0xc000001d:
            if (m_s18 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set18(m_v18);
            }
            break;
        case 0xc000001f:
            if (m_s19 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set19(m_v19);
            }
            break;
        case 0xc000000a:
            if (m_s20 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set20(m_v20);
            }
            break;
        case 0xc000000b:
            if (m_s21 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set21(m_v21);
            }
            break;
        case 0xc0000018:
            if (m_s22 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set22(m_v22);
            }
            break;
        case 0xc0000010:
            if (m_s23 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set23(m_v23);
            }
            break;
        case 0xc000000d:
            if (m_s24 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set24(m_v24);
            }
            break;
        case 0xc0000012:
            if (m_s25 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set25(m_v25);
            }
            break;
        case 0xc000000f:
            if (m_s26 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set26(m_v26);
            }
            break;
        case 0xc000000e:
            if (m_s27 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set27(m_v27);
            }
            break;
        case 0xc0000011:
            if (m_s28 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set28(m_v28);
            }
            break;
        case 0xc0000016:
            if (m_s29 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set29(m_v29);
            }
            break;
        case 0xc0000015:
            if (m_s30 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set30(m_v30);
            }
            break;
        case 0xc0000019:
            if (m_s31 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set31(m_v31);
            }
            break;
        case 0xc0000005:
            if (m_s32 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set32(m_v32);
            }
            break;
        case 0xc0000014:
            if (m_s33 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set33(m_v33);
            }
            break;
        case 0xc000001e:
            if (m_s34 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set34(m_v34);
            }
            break;
        case 0xc0000022:
            if (m_s35 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set35(m_v35);
            }
            break;
        case 0xc0000023:
            if (m_s36 == 2) {
                m = create08168324_0(this, &client);
                m->m_data.set36(m_v36);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

struct V08d2a77c_08123e94 {
    V08d2a77c_08123e94 & operator=(const V08d2a77c_08123e94 &o) __asm__("FUN_08123e94");
    char m_0[52];
};

struct V08d2a77c_08d29a3c {
    V08d2a77c_08d29a3c & operator=(const V08d2a77c_08d29a3c &o) __asm__("FUN_08d29a3c");
    char m_0[32];
};

struct V08d2a77c_08d29cd4 {
    V08d2a77c_08d29cd4 & operator=(const V08d2a77c_08d29cd4 &o) __asm__("FUN_08d29cd4");
    char m_0[36];
};

struct V08d2a77c_08d29e24 {
    V08d2a77c_08d29e24 & operator=(const V08d2a77c_08d29e24 &o) __asm__("FUN_08d29e24");
    char m_0[32];
};

struct V08d2a77c_08d32858 {
    V08d2a77c_08d32858 & operator=(const V08d2a77c_08d32858 &o) __asm__("FUN_08d32858");
    char m_0[128];
};

struct V08d2a77c_w4 {
    V08d2a77c_w4 &operator=(const V08d2a77c_w4 &o) { m_0 = o.m_0; m_8 = o.m_8; return *this; }
    double m_0;
    double m_8;
};

struct D08d2a77c {
    float m_f1;
    short m_f2;
    char m_pad0[2];
    int m_f3;
    int m_f4;
    int m_f5;
    int m_f6;
    V08d2a77c_w4 m_f7;
    V08d2a77c_08d29cd4 m_f8;
    V08d2a77c_08d32858 m_f9;
    int m_f10;
    V08d2a77c_08d29e24 m_f11;
    V08d2a77c_08123e94 m_f12;
    V08d2a77c_08d32858 m_f13;
    V08d2a77c_08d29a3c m_f14;
    void set1(const float &v) { m_f1 = v; }
    void set2(const short &v) { m_f2 = v; }
    void set3(const int &v) { m_f3 = v; }
    void set4(const int &v) { m_f4 = v; }
    void set5(const int &v) { m_f5 = v; }
    void set6(const int &v) { m_f6 = v; }
    void set7(const V08d2a77c_w4 &v) { m_f7 = v; }
    void set8(const V08d2a77c_08d29cd4 &v) { m_f8 = v; }
    void set9(const V08d2a77c_08d32858 &v) { m_f9 = v; }
    void set10(const int &v) { m_f10 = v; }
    void set11(const V08d2a77c_08d29e24 &v) { m_f11 = v; }
    void set12(const V08d2a77c_08123e94 &v) { m_f12 = v; }
    void set13(const V08d2a77c_08d32858 &v) { m_f13 = v; }
    void set14(const V08d2a77c_08d29a3c &v) { m_f14 = v; }
};

struct M08d2a77c : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_0806e900");
    char m_0[56];
    D08d2a77c m_data;
};

M08d2a77c *create08d2a77c_0(void *x, const CHBStubClient *c) __asm__("FUN_08d28ca4");

class S08d2a77c {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual CHBData value();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void first(const unsigned &id);
    virtual void last(const unsigned &id);
    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_08d2a77c");
    char m_4[12];
    CHBStubClientList m_clients;
    char m_pad0[56];
    float m_v1;
    short m_v2;
    char m_pad1[2];
    int m_v3;
    int m_v4;
    int m_v5;
    int m_v6;
    V08d2a77c_w4 m_v7;
    V08d2a77c_08d29cd4 m_v8;
    V08d2a77c_08d32858 m_v9;
    int m_v10;
    V08d2a77c_08d29e24 m_v11;
    V08d2a77c_08123e94 m_v12;
    V08d2a77c_08d32858 m_v13;
    V08d2a77c_08d29a3c m_v14;
    int m_s1;
    int m_s2;
    int m_s3;
    int m_s4;
    int m_s5;
    int m_s6;
    int m_s7;
    int m_s8;
    int m_s9;
    int m_s10;
    int m_s11;
    int m_s12;
    int m_s13;
    int m_s14;
};

void S08d2a77c::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[103];
        int n = 103;
        attributesOf(msg.m_sender, ids, n);
        for (int i = 0; i < n; i++) {
            if (m_clients.find(anyClient(ids, i)) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(anyClient(msg.m_attr));
    if (kind == 0x102) {
        if (m_clients.find(client) >= 0) {
            m_clients.remove(client);
            if (m_clients.find(any) < 0) {
                unsigned id = msg.m_attr;
                last(id);
            }
        }
    }
    if (kind == 0x101) {
        if (m_clients.find(any) < 0) {
            unsigned id = msg.m_attr;
            first(id);
        }
        m_clients.insert(client);
        M08d2a77c *m = 0;
        switch (msg.m_attr) {
        case -2:
            m = create08d2a77c_0(this, &client);
            m->set(value());
            break;
        case 0xc0000000:
            if (m_s1 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set1(m_v1);
            }
            break;
        case 0xc0000001:
            if (m_s2 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set2(m_v2);
            }
            break;
        case 0xc0000002:
            if (m_s3 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set3(m_v3);
            }
            break;
        case 0xc0000003:
            if (m_s4 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set4(m_v4);
            }
            break;
        case 0xc0000004:
            if (m_s5 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set5(m_v5);
            }
            break;
        case 0xc0000005:
            if (m_s6 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set6(m_v6);
            }
            break;
        case 0xc0000006:
            if (m_s7 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set7(m_v7);
            }
            break;
        case 0xc0000007:
            if (m_s8 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set8(m_v8);
            }
            break;
        case 0xc0000008:
            if (m_s9 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set9(m_v9);
            }
            break;
        case 0xc0000009:
            if (m_s10 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set10(m_v10);
            }
            break;
        case 0xc000000a:
            if (m_s11 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set11(m_v11);
            }
            break;
        case 0xc000000b:
            if (m_s12 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set12(m_v12);
            }
            break;
        case 0xc000000c:
            if (m_s13 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set13(m_v13);
            }
            break;
        case 0xc000000d:
            if (m_s14 == 2) {
                m = create08d2a77c_0(this, &client);
                m->m_data.set14(m_v14);
            }
            break;
        }
        if (m)
            deliver(m);
    }
}

