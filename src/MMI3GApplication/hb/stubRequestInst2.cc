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

class S080608c0 {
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
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14();
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    int check08060860(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08060860");
    void handle(const CStubRequest &msg) __asm__("FUN_080608c0");
    char m_4[96];
    int m_busy;
};

void S080608c0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            v19(msg.m_data.at(86), msg.m_data.at(96));
            break;
        case 8:
            v22(msg.m_data.at(68));
            break;
        case 3:
            v16(msg.m_data.at(72), msg.m_data.at(84));
            break;
        case 6:
            v20(msg.m_data.at(100), msg.m_data.at(86), msg.m_data.at(116), msg.m_data.at(32));
            break;
        case 12:
            v21(msg.m_data.at(100), msg.m_data.at(86), msg.m_data.at(116), msg.m_data.at(120), msg.m_data.at(32));
            break;
        case 9:
            v23(msg.m_data.at(124), msg.m_data.at(126));
            break;
        case 1:
            v13(msg.m_data.at(36), msg.m_data.at(32));
            break;
        case 11:
            v25(msg.m_data.at(68), msg.m_data.at(126));
            break;
        case 2:
            if (check08060860(client, 0x80000002, msg.m_52))
                v14();
            break;
        case 13:
            if (check08060860(client, 0x80000003, msg.m_52))
                v15(msg.m_data.at(68));
            break;
        case 4:
            v17(msg.m_data.at(86), msg.m_data.at(88));
            break;
        case 7:
            v18(msg.m_data.at(68), msg.m_data.at(92));
            break;
        case 10:
            v24(msg.m_data.at(124), msg.m_data.at(126));
            break;
        case 0:
            v12(msg.m_data.at(0), msg.m_data.at(32));
            break;
        }
        m_busy = 0;
    }
}

class S080ed478 {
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
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    int check080ed418(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_080ed418");
    void handle(const CStubRequest &msg) __asm__("FUN_080ed478");
    char m_4[96];
    int m_busy;
};

void S080ed478::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            if (check080ed418(client, 0x80000001, msg.m_52))
                v15(msg.m_data.at(52));
            break;
        case 4:
            if (check080ed418(client, 0x80000001, msg.m_52))
                v16(msg.m_data.at(68), msg.m_data.at(84));
            break;
        case 1:
            v13(msg.m_data.at(4), msg.m_data.at(8), msg.m_data.at(12));
            break;
        case 5:
            v17(msg.m_data.at(88));
            break;
        case 2:
            if (check080ed418(client, 0x80000000, msg.m_52))
                v14(msg.m_data.at(16));
            break;
        case 0:
            v12(msg.m_data.at(0));
            break;
        }
        m_busy = 0;
    }
}

class S080ef8b8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6();
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8();
    virtual void v9(const CStubField &);
    int check080ef858(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_080ef858");
    void handle(const CStubRequest &msg) __asm__("FUN_080ef8b8");
    char m_4[96];
    int m_busy;
};

void S080ef8b8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v7(msg.at(76), msg.at(80), msg.at(220));
            break;
        case 1:
            v6();
            break;
        case 0:
            v5(msg.at(56), msg.at(60), msg.at(64), msg.at(68), msg.at(72));
            break;
        case 3:
            if (check080ef858(client, 0x80000001, msg.m_52))
                v8();
            break;
        case 4:
            v9(msg.at(236));
            break;
        }
        m_busy = 0;
    }
}

class S080f1d90 {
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
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    int check080f1d30(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_080f1d30");
    void handle(const CStubRequest &msg) __asm__("FUN_080f1d90");
    char m_4[96];
    int m_busy;
};

void S080f1d90::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v14(msg.at(60));
            break;
        case 3:
            v16(msg.at(100), msg.at(104));
            break;
        case 2:
            if (check080f1d30(client, 0x80000000, msg.m_52))
                v15(msg.at(64));
            break;
        case 0:
            v13(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S080fe660 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75(const CStubField &);
    virtual void v76(const CStubField &);
    virtual void v77();
    virtual void v78(const CStubField &, const CStubField &);
    virtual void v79(const CStubField &, const CStubField &, const CStubField &);
    virtual void v80();
    virtual void v81(const CStubField &);
    virtual void v82(const CStubField &);
    virtual void v83(const CStubField &, const CStubField &);
    virtual void v84(const CStubField &);
    virtual void v85(const CStubField &, const CStubField &);
    virtual void v86(const CStubField &);
    virtual void v87(const CStubField &, const CStubField &, const CStubField &);
    virtual void v88(const CStubField &);
    virtual void v89();
    virtual void v90(const CStubField &, const CStubField &);
    virtual void v91(const CStubField &, const CStubField &, const CStubField &);
    virtual void v92(const CStubField &);
    virtual void v93(const CStubField &);
    virtual void v94(const CStubField &);
    virtual void v95(const CStubField &);
    virtual void v96(const CStubField &);
    virtual void v97(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v98(const CStubField &);
    virtual void v99(const CStubField &);
    virtual void v100(const CStubField &);
    virtual void v101(const CStubField &, const CStubField &);
    virtual void v102(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v103(const CStubField &);
    virtual void v104(const CStubField &, const CStubField &, const CStubField &);
    virtual void v105(const CStubField &, const CStubField &, const CStubField &);
    virtual void v106(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v107();
    virtual void v108(const CStubField &);
    virtual void v109();
    virtual void v110(const CStubField &);
    virtual void v111(const CStubField &);
    virtual void v112(const CStubField &);
    virtual void v113(const CStubField &, const CStubField &);
    virtual void v114(const CStubField &);
    virtual void v115(const CStubField &);
    virtual void v116(const CStubField &);
    virtual void v117();
    virtual void v118(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v119(const CStubField &);
    virtual void v120();
    virtual void v121(const CStubField &, const CStubField &, const CStubField &);
    virtual void v122(const CStubField &, const CStubField &, const CStubField &);
    virtual void v123(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v124(const CStubField &, const CStubField &, const CStubField &);
    virtual void v125(const CStubField &, const CStubField &);
    virtual void v126(const CStubField &);
    virtual void v127(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v128(const CStubField &, const CStubField &, const CStubField &);
    virtual void v129(const CStubField &);
    virtual void v130();
    virtual void v131(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v132(const CStubField &, const CStubField &);
    virtual void v133(const CStubField &);
    virtual void v134();
    virtual void v135(const CStubField &, const CStubField &);
    virtual void v136();
    virtual void v137();
    virtual void v138(const CStubField &, const CStubField &, const CStubField &);
    int check080fe600(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_080fe600");
    void handle(const CStubRequest &msg) __asm__("FUN_080fe660");
    char m_4[96];
    int m_busy;
};

void S080fe660::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 7:
            v74();
            break;
        case 52:
            v75(msg.m_data.at(0));
            break;
        case 9:
            v76(msg.m_data.at(4));
            break;
        case 8:
            v77();
            break;
        case 62:
            v78(msg.m_data.at(8), msg.m_data.at(12));
            break;
        case 64:
            if (check080fe600(client, 0x80000021, msg.m_52))
                v79(msg.m_data.at(14), msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 17:
            v80();
            break;
        case 18:
            if (check080fe600(client, 0x80000005, msg.m_52))
                v81(msg.m_data.at(20));
            break;
        case 41:
            if (check080fe600(client, 0x80000014, msg.m_52))
                v82(msg.m_data.at(24));
            break;
        case 25:
            if (check080fe600(client, 0x8000000b, msg.m_52))
                v85(msg.m_data.at(40), msg.m_data.at(56));
            break;
        case 30:
            if (check080fe600(client, 0x80000010, msg.m_52))
                v86(msg.m_data.at(60));
            break;
        case 2:
            v83(msg.m_data.at(28), msg.m_data.at(32));
            break;
        case 16:
            v84(msg.m_data.at(36));
            break;
        case 63:
            if (check080fe600(client, 0x80000020, msg.m_52))
                v87(msg.m_data.at(64), msg.m_data.at(66), msg.m_data.at(68));
            break;
        case 58:
            if (check080fe600(client, 0x8000001c, msg.m_52))
                v88(msg.m_data.at(72));
            break;
        case 60:
            if (check080fe600(client, 0x8000001d, msg.m_52))
                v89();
            break;
        case 59:
            if (check080fe600(client, 0x8000001e, msg.m_52))
                v90(msg.m_data.at(88), msg.m_data.at(104));
            break;
        case 21:
            v91(msg.m_data.at(108), msg.m_data.at(112), msg.m_data.at(116));
            break;
        case 27:
            if (check080fe600(client, 0x8000000d, msg.m_52))
                v92(msg.m_data.at(120));
            break;
        case 13:
            if (check080fe600(client, 0x80000004, msg.m_52))
                v93(msg.m_data.at(152));
            break;
        case 5:
            if (check080fe600(client, 0x80000002, msg.m_52))
                v94(msg.m_data.at(152));
            break;
        case 12:
            if (check080fe600(client, 0x80000003, msg.m_52))
                v95(msg.m_data.at(152));
            break;
        case 23:
            if (check080fe600(client, 0x8000000a, msg.m_52))
                v99(msg.m_data.at(152));
            break;
        case 26:
            if (check080fe600(client, 0x8000000c, msg.m_52))
                v100(msg.m_data.at(208));
            break;
        case 4:
            if (check080fe600(client, 0x80000001, msg.m_52))
                v96(msg.m_data.at(152));
            break;
        case 22:
            if (check080fe600(client, 0x80000008, msg.m_52))
                v98(msg.m_data.at(152));
            break;
        case 3:
            if (check080fe600(client, 0x80000000, msg.m_52))
                v97(msg.m_data.at(152), msg.m_data.at(184), msg.m_data.at(188), msg.m_data.at(192), msg.m_data.at(196), msg.m_data.at(200), msg.m_data.at(204));
            break;
        case 54:
            if (check080fe600(client, 0x8000001a, msg.m_52))
                v101(msg.m_data.at(344), msg.m_data.at(376));
            break;
        case 56:
            if (check080fe600(client, 0x8000001b, msg.m_52))
                v102(msg.m_data.at(380), msg.m_data.at(384), msg.m_data.at(388), msg.m_data.at(392), msg.m_data.at(393), msg.m_data.at(396), msg.m_data.at(120));
            break;
        case 14:
            if (check080fe600(client, 0x80000018, msg.m_52))
                v103(msg.m_data.at(400));
            break;
        case 49:
            if (check080fe600(client, 0x80000018, msg.m_52))
                v104(msg.m_data.at(404), msg.m_data.at(772), msg.m_data.at(1140));
            break;
        case 37:
            v105(msg.m_data.at(208), msg.m_data.at(1144), msg.m_data.at(1148));
            break;
        case 61:
            if (check080fe600(client, 0x8000001f, msg.m_52))
                v106(msg.m_data.at(1152), msg.m_data.at(1156), msg.m_data.at(1160), msg.m_data.at(1164));
            break;
        case 15:
            if (check080fe600(client, 0x80000018, msg.m_52))
                v107();
            break;
        case 55:
            if (check080fe600(client, 0x80000018, msg.m_52))
                v108(msg.m_data.at(1176));
            break;
        case 11:
            v109();
            break;
        case 34:
            if (check080fe600(client, 0x80000011, msg.m_52))
                v118(msg.m_data.at(1552), msg.m_data.at(1556), msg.m_data.at(1560), msg.m_data.at(1140), msg.m_data.at(1564), msg.m_data.at(1572), msg.m_data.at(1580), msg.m_data.at(1588));
            break;
        case 40:
            v110(msg.m_data.at(1544));
            break;
        case 39:
            v111(msg.m_data.at(1152));
            break;
        case 6:
            v112(msg.m_data.at(1548));
            break;
        case 31:
            if (check080fe600(client, 0x80000013, msg.m_52))
                v113(msg.m_data.at(208), msg.m_data.at(1152));
            break;
        case 10:
            v114(msg.m_data.at(152));
            break;
        case 38:
            v116(msg.m_data.at(1152));
            break;
        case 0:
            v115(msg.m_data.at(208));
            break;
        case 1:
            v117();
            break;
        case 32:
            v119(msg.m_data.at(1596));
            break;
        case 33:
            v120();
            break;
        case 51:
            if (check080fe600(client, 0x80000019, msg.m_52))
                v123(msg.m_data.at(1732), msg.m_data.at(2108), msg.m_data.at(2100), msg.m_data.at(2104), msg.m_data.at(2112));
            break;
        case 36:
            if (check080fe600(client, 0x80000012, msg.m_52))
                v122(msg.m_data.at(1732), msg.m_data.at(2100), msg.m_data.at(2104));
            break;
        case 35:
            v121(msg.m_data.at(1732), msg.m_data.at(2100), msg.m_data.at(2104));
            break;
        case 28:
            if (check080fe600(client, 0x8000000e, msg.m_52))
                v124(msg.m_data.at(152), msg.m_data.at(2116), msg.m_data.at(2120));
            break;
        case 19:
            if (check080fe600(client, 0x80000006, msg.m_52))
                v125(msg.m_data.at(152), msg.m_data.at(2124));
            break;
        case 20:
            if (check080fe600(client, 0x80000007, msg.m_52))
                v126(msg.m_data.at(2128));
            break;
        case 29:
            if (check080fe600(client, 0x8000000f, msg.m_52))
                v127(msg.m_data.at(2132), msg.m_data.at(2148), msg.m_data.at(2152), msg.m_data.at(2156));
            break;
        case 24:
            if (check080fe600(client, 0x80000009, msg.m_52))
                v128(msg.m_data.at(152), msg.m_data.at(2160), msg.m_data.at(2164));
            break;
        case 53:
            v137();
            break;
        case 50:
            if (check080fe600(client, 0x80000017, msg.m_52))
                v136();
            break;
        case 44:
            if (check080fe600(client, 0x80000015, msg.m_52))
                v134();
            break;
        case 43:
            if (check080fe600(client, 0x80000015, msg.m_52))
                v133(msg.m_data.at(2172));
            break;
        case 45:
            if (check080fe600(client, 0x80000015, msg.m_52))
                v132(msg.m_data.at(2172), msg.m_data.at(2200));
            break;
        case 47:
            if (check080fe600(client, 0x80000016, msg.m_52))
                v129(msg.m_data.at(2168));
            break;
        case 48:
            if (check080fe600(client, 0x80000016, msg.m_52))
                v130();
            break;
        case 42:
            if (check080fe600(client, 0x80000015, msg.m_52))
                v131(msg.m_data.at(2172), msg.m_data.at(2188), msg.m_data.at(2192), msg.m_data.at(2196));
            break;
        case 57:
            v138(msg.m_data.at(2228), msg.m_data.at(2232), msg.m_data.at(2236));
            break;
        case 46:
            if (check080fe600(client, 0x80000015, msg.m_52))
                v135(msg.m_data.at(2172), msg.m_data.at(2224));
            break;
        }
        m_busy = 0;
    }
}

class S0810d60c {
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
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    int check0810d5ac(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0810d5ac");
    void handle(const CStubRequest &msg) __asm__("FUN_0810d60c");
    char m_4[96];
    int m_busy;
};

void S0810d60c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check0810d5ac(client, 0x80000000, msg.m_52))
                v10(msg.at(56));
            break;
        case 2:
            if (check0810d5ac(client, 0x80000001, msg.m_52))
                v12(msg.at(88));
            break;
        case 1:
            v11(msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S081657f4 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40(const CStubField &, const CStubField &, const CStubField &);
    virtual void v41(const CStubField &, const CStubField &);
    virtual void v42(const CStubField &, const CStubField &);
    virtual void v43(const CStubField &, const CStubField &);
    virtual void v44();
    virtual void v45();
    virtual void v46(const CStubField &, const CStubField &);
    virtual void v47(const CStubField &);
    virtual void v48(const CStubField &);
    virtual void v49(const CStubField &);
    virtual void v50(const CStubField &);
    virtual void v51(const CStubField &);
    virtual void v52(const CStubField &);
    virtual void v53(const CStubField &);
    virtual void v54(const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56();
    virtual void v57();
    virtual void v58(const CStubField &, const CStubField &);
    virtual void v59(const CStubField &);
    virtual void v60(const CStubField &, const CStubField &, const CStubField &);
    virtual void v61(const CStubField &);
    virtual void v62(const CStubField &, const CStubField &);
    virtual void v63(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v64(const CStubField &, const CStubField &, const CStubField &);
    virtual void v65(const CStubField &, const CStubField &);
    virtual void v66(const CStubField &);
    virtual void v67(const CStubField &);
    virtual void v68(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v69(const CStubField &, const CStubField &, const CStubField &);
    virtual void v70(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v71(const CStubField &, const CStubField &);
    virtual void v72();
    virtual void v73();
    virtual void v74(const CStubField &, const CStubField &);
    virtual void v75(const CStubField &);
    virtual void v76(const CStubField &, const CStubField &);
    virtual void v77();
    virtual void v78(const CStubField &);
    virtual void v79(const CStubField &, const CStubField &);
    virtual void v80();
    virtual void v81(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v82();
    virtual void v83(const CStubField &, const CStubField &);
    virtual void v84(const CStubField &, const CStubField &);
    virtual void v85(const CStubField &);
    virtual void v86(const CStubField &);
    virtual void v87(const CStubField &, const CStubField &);
    virtual void v88(const CStubField &);
    virtual void v89(const CStubField &);
    virtual void v90(const CStubField &);
    virtual void v91(const CStubField &);
    virtual void v92(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v93(const CStubField &, const CStubField &);
    virtual void v94(const CStubField &);
    virtual void v95(const CStubField &);
    virtual void v96(const CStubField &);
    virtual void v97(const CStubField &, const CStubField &);
    virtual void v98(const CStubField &);
    virtual void v99(const CStubField &);
    virtual void v100(const CStubField &);
    virtual void v101(const CStubField &, const CStubField &);
    virtual void v102(const CStubField &, const CStubField &);
    virtual void v103(const CStubField &, const CStubField &, const CStubField &);
    virtual void v104(const CStubField &);
    virtual void v105(const CStubField &);
    virtual void v106();
    int check08165794(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08165794");
    void handle(const CStubRequest &msg) __asm__("FUN_081657f4");
    char m_4[96];
    int m_busy;
};

void S081657f4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 17:
            v99(msg.m_data.at(720));
            break;
        case 57:
            v100(msg.m_data.at(724));
            break;
        case 54:
            v101(msg.m_data.at(728), msg.m_data.at(732));
            break;
        case 53:
            if (check08165794(client, 0x80000004, msg.m_52))
                v102(msg.m_data.at(736), msg.m_data.at(112));
            break;
        case 15:
            v98(msg.m_data.at(716));
            break;
        case 32:
            v93(msg.m_data.at(624), msg.m_data.at(644));
            break;
        case 35:
            v94(msg.m_data.at(664));
            break;
        case 48:
            v85(msg.m_data.at(460));
            break;
        case 49:
            if (check08165794(client, 0x80000003, msg.m_52))
                v87(msg.m_data.at(504), msg.m_data.at(508));
            break;
        case 64:
            v89(msg.m_data.at(544));
            break;
        case 61:
            v88(msg.m_data.at(540));
            break;
        case 31:
            v86(msg.m_data.at(484));
            break;
        case 41:
            v55(msg.m_data.at(120));
            break;
        case 44:
            v84(msg.m_data.at(456), msg.m_data.at(458));
            break;
        case 12:
            if (check08165794(client, 0x80000001, msg.m_52))
                v68(msg.m_data.at(332), msg.m_data.at(340), msg.m_data.at(344), msg.m_data.at(348));
            break;
        case 9:
            if (check08165794(client, 0x80000000, msg.m_52))
                v67(msg.m_data.at(324));
            break;
        case 40:
            v92(msg.m_data.at(608), msg.m_data.at(612), msg.m_data.at(616), msg.m_data.at(620));
            break;
        case 33:
            v95(msg.m_data.at(668));
            break;
        case 34:
            v96(msg.m_data.at(664));
            break;
        case 43:
            v83(msg.m_data.at(352), msg.m_data.at(436));
            break;
        case 45:
            v97(msg.m_data.at(708), msg.m_data.at(36));
            break;
        case 7:
            v72();
            break;
        case 62:
            v69(msg.m_data.at(352), msg.m_data.at(360), msg.m_data.at(344));
            break;
        case 52:
            v70(msg.m_data.at(364), msg.m_data.at(360), msg.m_data.at(372), msg.m_data.at(376));
            break;
        case 59:
            v71(msg.m_data.at(380), msg.m_data.at(384));
            break;
        case 56:
            if (check08165794(client, 0x80000002, msg.m_52))
                v74(msg.m_data.at(388), msg.m_data.at(392));
            break;
        case 8:
            v73();
            break;
        case 19:
            v48(msg.m_data.at(76));
            break;
        case 30:
            v65(msg.m_data.at(312), msg.m_data.at(314));
            break;
        case 24:
            v63(msg.m_data.at(260), msg.m_data.at(264), msg.m_data.at(268), msg.m_data.at(272), msg.m_data.at(276));
            break;
        case 26:
            v64(msg.m_data.at(280), msg.m_data.at(272), msg.m_data.at(276));
            break;
        case 28:
            v60(msg.m_data.at(176), msg.m_data.at(208), msg.m_data.at(240));
            break;
        case 18:
            v51(msg.m_data.at(100));
            break;
        case 46:
            v52(msg.m_data.at(104));
            break;
        case 3:
            v62(msg.m_data.at(248), msg.m_data.at(252));
            break;
        case 6:
            v54(msg.m_data.at(112));
            break;
        case 50:
            v49(msg.m_data.at(80));
            break;
        case 1:
            v61(msg.m_data.at(244));
            break;
        case 39:
            v75(msg.m_data.at(400));
            break;
        case 2:
            v50(msg.m_data.at(84));
            break;
        case 51:
            v66(msg.m_data.at(316));
            break;
        case 38:
            v53(msg.m_data.at(108));
            break;
        case 55:
            v91(msg.m_data.at(592));
            break;
        case 0:
            v58(msg.m_data.at(136), msg.m_data.at(140));
            break;
        case 25:
            v59(msg.m_data.at(144));
            break;
        case 29:
            v90(msg.m_data.at(588));
            break;
        case 36:
            v81(msg.m_data.at(440), msg.m_data.at(444), msg.m_data.at(448), msg.m_data.at(452));
            break;
        case 13:
            v78(msg.m_data.at(432));
            break;
        case 42:
            v79(msg.m_data.at(434), msg.m_data.at(436));
            break;
        case 4:
            v76(msg.m_data.at(420), msg.m_data.at(424));
            break;
        case 37:
            v82();
            break;
        case 14:
            v80();
            break;
        case 5:
            v77();
            break;
        case 21:
            v56();
            break;
        case 20:
            v57();
            break;
        case 66:
            v104(msg.m_data.at(776));
            break;
        case 47:
            v103(msg.m_data.at(744), msg.m_data.at(768), msg.m_data.at(772));
            break;
        case 65:
            v105(msg.m_data.at(800));
            break;
        case 58:
            v106();
            break;
        case 27:
            v42(msg.m_data.at(0), msg.m_data.at(40));
            break;
        case 60:
            v43(msg.m_data.at(0), msg.m_data.at(44));
            break;
        case 16:
            v46(msg.m_data.at(0), msg.m_data.at(48));
            break;
        case 22:
            v44();
            break;
        case 63:
            v47(msg.m_data.at(72));
            break;
        case 23:
            v45();
            break;
        case 11:
            v40(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(20));
            break;
        case 10:
            v41(msg.m_data.at(0), msg.m_data.at(36));
            break;
        }
        m_busy = 0;
    }
}

class S0816c9fc {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99(const CStubField &);
    virtual void v100(const CStubField &);
    virtual void v101(const CStubField &);
    virtual void v102(const CStubField &);
    virtual void v103(const CStubField &, const CStubField &);
    virtual void v104(const CStubField &);
    virtual void v105();
    virtual void v106(const CStubField &);
    virtual void v107();
    virtual void v108(const CStubField &, const CStubField &, const CStubField &);
    virtual void v109(const CStubField &);
    virtual void v110(const CStubField &, const CStubField &);
    virtual void v111(const CStubField &);
    virtual void v112();
    virtual void v113(const CStubField &);
    virtual void v114();
    virtual void v115(const CStubField &);
    virtual void v116(const CStubField &, const CStubField &, const CStubField &);
    virtual void v117(const CStubField &);
    virtual void v118(const CStubField &);
    virtual void v119(const CStubField &);
    virtual void v120(const CStubField &);
    virtual void v121(const CStubField &, const CStubField &, const CStubField &);
    virtual void v122(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v123(const CStubField &);
    virtual void v124(const CStubField &);
    virtual void v125(const CStubField &);
    virtual void v126(const CStubField &);
    virtual void v127(const CStubField &);
    virtual void v128();
    virtual void v129();
    virtual void v130(const CStubField &, const CStubField &, const CStubField &);
    virtual void v131(const CStubField &);
    virtual void v132();
    virtual void v133(const CStubField &, const CStubField &);
    virtual void v134();
    virtual void v135(const CStubField &, const CStubField &, const CStubField &);
    virtual void v136(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v137(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v138();
    virtual void v139(const CStubField &);
    virtual void v140(const CStubField &);
    virtual void v141();
    virtual void v142(const CStubField &);
    virtual void v143(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v144(const CStubField &, const CStubField &);
    virtual void v145(const CStubField &, const CStubField &);
    virtual void v146(const CStubField &);
    virtual void v147(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v148(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v149(const CStubField &);
    virtual void v150(const CStubField &);
    virtual void v151(const CStubField &, const CStubField &, const CStubField &);
    virtual void v152(const CStubField &, const CStubField &, const CStubField &);
    virtual void v153(const CStubField &);
    virtual void v154(const CStubField &);
    virtual void v155(const CStubField &, const CStubField &);
    virtual void v156(const CStubField &, const CStubField &, const CStubField &);
    virtual void v157(const CStubField &);
    virtual void v158();
    virtual void v159();
    virtual void v160(const CStubField &);
    virtual void v161(const CStubField &);
    virtual void v162(const CStubField &);
    virtual void v163();
    virtual void v164();
    virtual void v165(const CStubField &);
    virtual void v166(const CStubField &);
    virtual void v167(const CStubField &);
    virtual void v168(const CStubField &);
    virtual void v169(const CStubField &, const CStubField &);
    virtual void v170(const CStubField &);
    virtual void v171();
    virtual void v172(const CStubField &);
    virtual void v173();
    virtual void v174(const CStubField &);
    virtual void v175(const CStubField &);
    virtual void v176();
    virtual void v177(const CStubField &);
    virtual void v178(const CStubField &);
    virtual void v179(const CStubField &);
    virtual void v180(const CStubField &);
    virtual void v181(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    int check0816c99c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0816c99c");
    void handle(const CStubRequest &msg) __asm__("FUN_0816c9fc");
    char m_4[96];
    int m_busy;
};

void S0816c9fc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 19:
            v98();
            break;
        case 18:
            v99(msg.m_data.at(0));
            break;
        case 60:
            v100(msg.m_data.at(4));
            break;
        case 44:
            v101(msg.m_data.at(8));
            break;
        case 67:
            v102(msg.m_data.at(12));
            break;
        case 29:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v103(msg.m_data.at(16), msg.m_data.at(116));
            break;
        case 31:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v104(msg.m_data.at(120));
            break;
        case 30:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v105();
            break;
        case 32:
            if (check0816c99c(client, 0x80000005, msg.m_52))
                v106(msg.m_data.at(120));
            break;
        case 79:
            if (check0816c99c(client, 0x8000000c, msg.m_52))
                v107();
            break;
        case 33:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v108(msg.m_data.at(120), msg.m_data.at(16), msg.m_data.at(116));
            break;
        case 80:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v109(msg.m_data.at(124));
            break;
        case 28:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v110(msg.m_data.at(240), msg.m_data.at(116));
            break;
        case 4:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v111(msg.m_data.at(120));
            break;
        case 5:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v112();
            break;
        case 1:
            if (check0816c99c(client, 0x80000000, msg.m_52))
                v113(msg.m_data.at(120));
            break;
        case 81:
            if (check0816c99c(client, 0x8000000d, msg.m_52))
                v114();
            break;
        case 27:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v116(msg.m_data.at(120), msg.m_data.at(240), msg.m_data.at(116));
            break;
        case 82:
            if (check0816c99c(client, 0x80000004, msg.m_52))
                v115(msg.m_data.at(376));
            break;
        case 64:
            if (check0816c99c(client, 0x8000000a, msg.m_52))
                v117(msg.m_data.at(528));
            break;
        case 23:
            if (check0816c99c(client, 0x80000003, msg.m_52))
                v118(msg.m_data.at(560));
            break;
        case 2:
            v119(msg.m_data.at(564));
            break;
        case 16:
            v120(msg.m_data.at(576));
            break;
        case 26:
            v121(msg.m_data.at(580), msg.m_data.at(584), msg.m_data.at(588));
            break;
        case 83:
            v122(msg.m_data.at(592), msg.m_data.at(596), msg.m_data.at(600), msg.m_data.at(604), msg.m_data.at(608), msg.m_data.at(612), msg.m_data.at(616));
            break;
        case 25:
            v123(msg.m_data.at(620));
            break;
        case 68:
            v124(msg.m_data.at(624));
            break;
        case 20:
            if (check0816c99c(client, 0x80000002, msg.m_52))
                v125(msg.m_data.at(656));
            break;
        case 21:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v126(msg.m_data.at(660));
            break;
        case 9:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v127(msg.m_data.at(684));
            break;
        case 11:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v128();
            break;
        case 13:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v129();
            break;
        case 17:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v130(msg.m_data.at(688), msg.m_data.at(692), msg.m_data.at(696));
            break;
        case 10:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v132();
            break;
        case 15:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v131(msg.m_data.at(700));
            break;
        case 14:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v133(msg.m_data.at(704), msg.m_data.at(708));
            break;
        case 12:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v134();
            break;
        case 7:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v135(msg.m_data.at(528), msg.m_data.at(712), msg.m_data.at(716));
            break;
        case 22:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v136(msg.m_data.at(720), msg.m_data.at(724), msg.m_data.at(728), msg.m_data.at(732), msg.m_data.at(736), msg.m_data.at(740), msg.m_data.at(744));
            break;
        case 8:
            if (check0816c99c(client, 0x80000001, msg.m_52))
                v137(msg.m_data.at(748), msg.m_data.at(728), msg.m_data.at(732), msg.m_data.at(736), msg.m_data.at(740), msg.m_data.at(752));
            break;
        case 35:
            v138();
            break;
        case 65:
            v139(msg.m_data.at(756));
            break;
        case 37:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v140(msg.m_data.at(684));
            break;
        case 42:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v141();
            break;
        case 62:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v142(msg.m_data.at(528));
            break;
        case 63:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v143(msg.m_data.at(760), msg.m_data.at(764), msg.m_data.at(528), msg.m_data.at(772));
            break;
        case 49:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v144(msg.m_data.at(528), msg.m_data.at(772));
            break;
        case 36:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v145(msg.m_data.at(528), msg.m_data.at(772));
            break;
        case 40:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v146(msg.m_data.at(528));
            break;
        case 51:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v147(msg.m_data.at(804), msg.m_data.at(808), msg.m_data.at(772), msg.m_data.at(812));
            break;
        case 50:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v148(msg.m_data.at(760), msg.m_data.at(764), msg.m_data.at(816), msg.m_data.at(820));
            break;
        case 48:
            if (check0816c99c(client, 0x80000008, msg.m_52))
                v149(msg.m_data.at(700));
            break;
        case 46:
            if (check0816c99c(client, 0x80000007, msg.m_52))
                v150(msg.m_data.at(656));
            break;
        case 45:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v151(msg.m_data.at(688), msg.m_data.at(692), msg.m_data.at(696));
            break;
        case 61:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v152(msg.m_data.at(700), msg.m_data.at(692), msg.m_data.at(696));
            break;
        case 47:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v153(msg.m_data.at(852));
            break;
        case 38:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v154(msg.m_data.at(876));
            break;
        case 41:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v155(msg.m_data.at(700), msg.m_data.at(876));
            break;
        case 39:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v156(msg.m_data.at(704), msg.m_data.at(708), msg.m_data.at(876));
            break;
        case 66:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v157(msg.m_data.at(880));
            break;
        case 43:
            if (check0816c99c(client, 0x80000006, msg.m_52))
                v158();
            break;
        case 59:
            v159();
            break;
        case 58:
            v160(msg.m_data.at(804));
            break;
        case 6:
            v164();
            break;
        case 34:
            v161(msg.m_data.at(564));
            break;
        case 3:
            v162(msg.m_data.at(240));
            break;
        case 0:
            v163();
            break;
        case 78:
            v165(msg.m_data.at(240));
            break;
        case 70:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v172(msg.m_data.at(1004));
            break;
        case 72:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v173();
            break;
        case 74:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v174(msg.m_data.at(240));
            break;
        case 75:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v175(msg.m_data.at(564));
            break;
        case 69:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v176();
            break;
        case 76:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v177(msg.m_data.at(240));
            break;
        case 73:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v178(msg.m_data.at(884));
            break;
        case 77:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v179(msg.m_data.at(700));
            break;
        case 71:
            if (check0816c99c(client, 0x8000000b, msg.m_52))
                v180(msg.m_data.at(700));
            break;
        case 54:
            if (check0816c99c(client, 0x80000009, msg.m_52))
                v166(msg.m_data.at(884));
            break;
        case 55:
            if (check0816c99c(client, 0x80000009, msg.m_52))
                v167(msg.m_data.at(884));
            break;
        case 57:
            if (check0816c99c(client, 0x80000009, msg.m_52))
                v168(msg.m_data.at(884));
            break;
        case 52:
            if (check0816c99c(client, 0x80000009, msg.m_52))
                v169(msg.m_data.at(888), msg.m_data.at(988));
            break;
        case 56:
            if (check0816c99c(client, 0x80000009, msg.m_52))
                v170(msg.m_data.at(992));
            break;
        case 53:
            if (check0816c99c(client, 0x80000009, msg.m_52))
                v171();
            break;
        case 24:
            v181(msg.m_data.at(1008), msg.m_data.at(1012), msg.m_data.at(1016), msg.m_data.at(1020));
            break;
        }
        m_busy = 0;
    }
}

class S0817c690 {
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
    virtual void v9(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17();
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    int check0817c630(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0817c630");
    void handle(const CStubRequest &msg) __asm__("FUN_0817c690");
    char m_4[96];
    int m_busy;
};

void S0817c690::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v9(msg.m_data.at(0), msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(144), msg.m_data.at(148), msg.m_data.at(152));
            break;
        case 17:
            if (check0817c630(client, 0x80000004, msg.m_52))
                v10(msg.m_data.at(156));
            break;
        case 4:
            if (check0817c630(client, 0x80000002, msg.m_52))
                v15(msg.m_data.at(156), msg.m_data.at(160));
            break;
        case 16:
            if (check0817c630(client, 0x80000004, msg.m_52))
                v11(msg.m_data.at(160));
            break;
        case 7:
            if (check0817c630(client, 0x80000004, msg.m_52))
                v12(msg.m_data.at(156));
            break;
        case 15:
            if (check0817c630(client, 0x80000004, msg.m_52))
                v13(msg.m_data.at(160), msg.m_data.at(164));
            break;
        case 6:
            if (check0817c630(client, 0x80000001, msg.m_52))
                v14(msg.m_data.at(156));
            break;
        case 9:
            if (check0817c630(client, 0x80000003, msg.m_52))
                v16(msg.m_data.at(156));
            break;
        case 18:
            if (check0817c630(client, 0x80000005, msg.m_52))
                v27(msg.m_data.at(188));
            break;
        case 11:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v25(msg.m_data.at(156));
            break;
        case 10:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v17();
            break;
        case 5:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v24(msg.m_data.at(156), msg.m_data.at(160));
            break;
        case 2:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v18(msg.m_data.at(156));
            break;
        case 1:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v19(msg.m_data.at(156), msg.m_data.at(0), msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(144), msg.m_data.at(148));
            break;
        case 14:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v20(msg.m_data.at(156), msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(144));
            break;
        case 19:
            if (check0817c630(client, 0x80000006, msg.m_52))
                v28(msg.m_data.at(204));
            break;
        case 3:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v21(msg.m_data.at(156), msg.m_data.at(160), msg.m_data.at(164));
            break;
        case 8:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v22(msg.m_data.at(156), msg.m_data.at(144));
            break;
        case 13:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v23(msg.m_data.at(156), msg.m_data.at(140));
            break;
        case 12:
            if (check0817c630(client, 0x80000000, msg.m_52))
                v26(msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(144), msg.m_data.at(152));
            break;
        }
        m_busy = 0;
    }
}

class S0817f1e4 {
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
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &);
    virtual void v20();
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23();
    virtual void v24();
    virtual void v25();
    int check0817f184(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0817f184");
    void handle(const CStubRequest &msg) __asm__("FUN_0817f1e4");
    char m_4[96];
    int m_busy;
};

void S0817f1e4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 8:
            if (check0817f184(client, 0x80000002, msg.m_52))
                v24();
            break;
        case 6:
            if (check0817f184(client, 0x80000002, msg.m_52))
                v21(msg.at(108), msg.at(112));
            break;
        case 10:
            v25();
            break;
        case 7:
            if (check0817f184(client, 0x80000002, msg.m_52))
                v23();
            break;
        case 9:
            if (check0817f184(client, 0x80000002, msg.m_52))
                v22(msg.at(108));
            break;
        case 4:
            v20();
            break;
        case 5:
            v14(msg.at(56), msg.at(60));
            break;
        case 1:
            if (check0817f184(client, 0x80000001, msg.m_52))
                v18(msg.at(96), msg.at(100), msg.at(104));
            break;
        case 2:
            if (check0817f184(client, 0x80000001, msg.m_52))
                v19(msg.at(96), msg.at(100), msg.at(104));
            break;
        case 0:
            if (check0817f184(client, 0x80000001, msg.m_52))
                v17(msg.at(92), msg.at(96), msg.at(100), msg.at(104));
            break;
        case 3:
            if (check0817f184(client, 0x80000000, msg.m_52))
                v15(msg.at(64), msg.at(68));
            break;
        case 11:
            if (check0817f184(client, 0x80000000, msg.m_52))
                v16(msg.at(72), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S081b2688 {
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
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14();
    void handle(const CStubRequest &msg) __asm__("FUN_081b2688");
    char m_4[96];
    int m_busy;
};

void S081b2688::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v12(msg.at(60), msg.at(64));
            break;
        case 3:
            v13(msg.at(92));
            break;
        case 4:
            v14();
            break;
        case 1:
            v11();
            break;
        case 0:
            v10(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S0832d24c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20();
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &, const CStubField &);
    virtual void v24();
    int check0832d1ec(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0832d1ec");
    void handle(const CStubRequest &msg) __asm__("FUN_0832d24c");
    char m_4[96];
    int m_busy;
};

void S0832d24c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 18:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v23(msg.at(116), msg.at(120), msg.at(124));
            break;
        case 19:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v24();
            break;
        case 8:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v12(msg.at(104), msg.at(108));
            break;
        case 3:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v7(msg.at(96), msg.at(100));
            break;
        case 5:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v9(msg.at(92), msg.at(100));
            break;
        case 6:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v10(msg.at(92), msg.at(100));
            break;
        case 10:
            if (check0832d1ec(client, 0x80000001, msg.m_52))
                v16(msg.at(92), msg.at(100));
            break;
        case 2:
            if (check0832d1ec(client, 0x80000000, msg.m_52))
                v13(msg.at(96));
            break;
        case 1:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v8(msg.at(96), msg.at(100));
            break;
        case 9:
            if (check0832d1ec(client, 0x80000001, msg.m_52))
                v15(msg.at(96), msg.at(100));
            break;
        case 7:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v11(msg.at(96));
            break;
        case 11:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v17(msg.at(100));
            break;
        case 12:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v18(msg.at(92));
            break;
        case 13:
            if (check0832d1ec(client, 0x80000001, msg.m_52))
                v19(msg.at(92));
            break;
        case 15:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v21(msg.at(92));
            break;
        case 16:
            if (check0832d1ec(client, 0x80000001, msg.m_52))
                v22(msg.at(92));
            break;
        case 14:
            if (check0832d1ec(client, 0x80000003, msg.m_52))
                v20();
            break;
        case 4:
            if (check0832d1ec(client, 0x80000002, msg.m_52))
                v14(msg.at(96), msg.at(112));
            break;
        case 17:
            v6(msg.at(72), msg.at(88), msg.at(92));
            break;
        case 0:
            v5(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S0832e9ac {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7();
    virtual void v8(const CStubField &);
    virtual void v9();
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &, const CStubField &, const CStubField &);
    int check0832e94c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0832e94c");
    void handle(const CStubRequest &msg) __asm__("FUN_0832e9ac");
    char m_4[96];
    int m_busy;
};

void S0832e9ac::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check0832e94c(client, 0x80000000, msg.m_52))
                v6(msg.at(68));
            break;
        case 2:
            if (check0832e94c(client, 0x80000001, msg.m_52))
                v7();
            break;
        case 0:
            if (check0832e94c(client, 0x80000003, msg.m_52))
                v5(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 7:
            if (check0832e94c(client, 0x80000009, msg.m_52))
                v12(msg.at(88));
            break;
        case 6:
            if (check0832e94c(client, 0x80000004, msg.m_52))
                v11(msg.at(80), msg.at(84));
            break;
        case 3:
            if (check0832e94c(client, 0x80000002, msg.m_52))
                v8(msg.at(68));
            break;
        case 14:
            v19(msg.at(72), msg.at(76), msg.at(96));
            break;
        case 5:
            v10(msg.at(72), msg.at(76));
            break;
        case 13:
            v18();
            break;
        case 4:
            v9();
            break;
        case 12:
            if (check0832e94c(client, 0x80000008, msg.m_52))
                v17(msg.at(92));
            break;
        case 9:
            if (check0832e94c(client, 0x80000006, msg.m_52))
                v14();
            break;
        case 10:
            if (check0832e94c(client, 0x80000007, msg.m_52))
                v15();
            break;
        case 8:
            if (check0832e94c(client, 0x80000005, msg.m_52))
                v13();
            break;
        case 11:
            if (check0832e94c(client, 0x80000007, msg.m_52))
                v16();
            break;
        }
        m_busy = 0;
    }
}

class S0833028c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    int check0833022c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0833022c");
    void handle(const CStubRequest &msg) __asm__("FUN_0833028c");
    char m_4[96];
    int m_busy;
};

void S0833028c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check0833022c(client, 0x80000000, msg.m_52))
                v7(msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 3:
            if (check0833022c(client, 0x80000001, msg.m_52))
                v8(msg.m_data.at(60), msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 5:
            if (check0833022c(client, 0x80000003, msg.m_52))
                v10(msg.m_data.at(20), msg.m_data.at(16), msg.m_data.at(76), msg.m_data.at(96), msg.m_data.at(48));
            break;
        case 9:
            if (check0833022c(client, 0x80000003, msg.m_52))
                v14(msg.m_data.at(20), msg.m_data.at(16), msg.m_data.at(76), msg.m_data.at(124), msg.m_data.at(48));
            break;
        case 4:
            v9(msg.m_data.at(52), msg.m_data.at(72));
            break;
        case 7:
            if (check0833022c(client, 0x80000005, msg.m_52))
                v12(msg.m_data.at(52));
            break;
        case 1:
            if (check0833022c(client, 0x80000002, msg.m_52))
                v6(msg.m_data.at(20), msg.m_data.at(16), msg.m_data.at(24), msg.m_data.at(32), msg.m_data.at(48));
            break;
        case 8:
            if (check0833022c(client, 0x80000002, msg.m_52))
                v13(msg.m_data.at(20), msg.m_data.at(16), msg.m_data.at(108), msg.m_data.at(32), msg.m_data.at(48));
            break;
        case 6:
            if (check0833022c(client, 0x80000004, msg.m_52))
                v11(msg.m_data.at(20), msg.m_data.at(16), msg.m_data.at(76), msg.m_data.at(96), msg.m_data.at(24), msg.m_data.at(32), msg.m_data.at(104), msg.m_data.at(48));
            break;
        case 10:
            if (check0833022c(client, 0x80000004, msg.m_52))
                v15(msg.m_data.at(20), msg.m_data.at(16), msg.m_data.at(76), msg.m_data.at(124), msg.m_data.at(108), msg.m_data.at(32), msg.m_data.at(104), msg.m_data.at(48));
            break;
        case 0:
            v5(msg.m_data.at(0), msg.m_data.at(8), msg.m_data.at(12), msg.m_data.at(16));
            break;
        }
        m_busy = 0;
    }
}

class S0838ef34 {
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
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &, const CStubField &);
    virtual void v29(const CStubField &, const CStubField &, const CStubField &);
    virtual void v30(const CStubField &, const CStubField &, const CStubField &);
    virtual void v31(const CStubField &, const CStubField &, const CStubField &);
    virtual void v32(const CStubField &, const CStubField &);
    virtual void v33(const CStubField &, const CStubField &, const CStubField &);
    virtual void v34(const CStubField &, const CStubField &, const CStubField &);
    virtual void v35(const CStubField &, const CStubField &, const CStubField &);
    virtual void v36(const CStubField &, const CStubField &);
    virtual void v37(const CStubField &, const CStubField &, const CStubField &);
    virtual void v38(const CStubField &, const CStubField &, const CStubField &);
    virtual void v39(const CStubField &, const CStubField &, const CStubField &);
    virtual void v40(const CStubField &, const CStubField &);
    virtual void v41(const CStubField &, const CStubField &, const CStubField &);
    virtual void v42(const CStubField &, const CStubField &, const CStubField &);
    virtual void v43(const CStubField &, const CStubField &);
    virtual void v44(const CStubField &, const CStubField &, const CStubField &);
    virtual void v45(const CStubField &, const CStubField &);
    int check0838eed4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0838eed4");
    void handle(const CStubRequest &msg) __asm__("FUN_0838ef34");
    char m_4[96];
    int m_busy;
};

void S0838ef34::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 13:
            v38(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 10:
            v34(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 16:
            v42(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 7:
            v30(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 19:
            v26(msg.at(60), msg.at(64), msg.at(77), msg.at(80));
            break;
        case 14:
            v36(msg.at(60), msg.at(64));
            break;
        case 11:
            v32(msg.at(60), msg.at(64));
            break;
        case 17:
            v40(msg.at(60), msg.at(64));
            break;
        case 23:
            v22(msg.at(72));
            break;
        case 32:
            if (check0838eed4(client, 0x80000006, msg.m_52))
                v18(msg.at(64));
            break;
        case 31:
            if (check0838eed4(client, 0x80000005, msg.m_52))
                v16(msg.at(60));
            break;
        case 21:
            v43(msg.at(60), msg.at(64));
            break;
        case 8:
            v28(msg.at(60), msg.at(64));
            break;
        case 5:
            v24(msg.at(60), msg.at(64));
            break;
        case 12:
            v37(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 9:
            v33(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 15:
            v41(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 6:
            v29(msg.at(60), msg.at(64), msg.at(77));
            break;
        case 18:
            v25(msg.at(60), msg.at(64), msg.at(77), msg.at(80));
            break;
        case 4:
            v21(msg.at(60), msg.at(64));
            break;
        case 24:
            v13(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 1:
            v17(msg.at(64), msg.at(68), msg.at(69), msg.at(71));
            break;
        case 0:
            v15(msg.at(60), msg.at(68), msg.at(69), msg.at(70));
            break;
        case 3:
            v20(msg.at(60), msg.at(64));
            break;
        case 2:
            v19(msg.at(60), msg.at(64));
            break;
        case 22:
            v45(msg.at(60), msg.at(64));
            break;
        case 29:
            v35(msg.at(60), msg.at(64), msg.at(84));
            break;
        case 28:
            v31(msg.at(60), msg.at(64), msg.at(84));
            break;
        case 30:
            v39(msg.at(60), msg.at(64), msg.at(84));
            break;
        case 20:
            v44(msg.at(60), msg.at(64), msg.at(88));
            break;
        case 27:
            v27(msg.at(60), msg.at(64), msg.at(84));
            break;
        case 26:
            v23(msg.at(60), msg.at(64), msg.at(76));
            break;
        case 25:
            v14(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S08393750 {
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
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &, const CStubField &, const CStubField &);
    virtual void v29(const CStubField &, const CStubField &);
    virtual void v30(const CStubField &, const CStubField &, const CStubField &);
    virtual void v31(const CStubField &, const CStubField &);
    virtual void v32(const CStubField &, const CStubField &, const CStubField &);
    virtual void v33(const CStubField &, const CStubField &);
    virtual void v34(const CStubField &, const CStubField &, const CStubField &);
    virtual void v35(const CStubField &, const CStubField &);
    virtual void v36(const CStubField &, const CStubField &, const CStubField &);
    virtual void v37(const CStubField &, const CStubField &);
    virtual void v38(const CStubField &, const CStubField &, const CStubField &);
    virtual void v39(const CStubField &, const CStubField &);
    virtual void v40(const CStubField &, const CStubField &);
    virtual void v41(const CStubField &, const CStubField &, const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43();
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &, const CStubField &);
    virtual void v46(const CStubField &, const CStubField &);
    virtual void v47(const CStubField &, const CStubField &);
    virtual void v48(const CStubField &, const CStubField &);
    virtual void v49(const CStubField &, const CStubField &);
    virtual void v50(const CStubField &, const CStubField &, const CStubField &);
    virtual void v51(const CStubField &, const CStubField &);
    int check083936f0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_083936f0");
    void handle(const CStubRequest &msg) __asm__("FUN_08393750");
    char m_4[96];
    int m_busy;
};

void S08393750::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 16:
            v42(msg.at(84));
            break;
        case 17:
            if (check083936f0(client, 0x80000000, msg.m_52))
                v43();
            break;
        case 7:
            v33(msg.at(56), msg.at(60));
            break;
        case 20:
            if (check083936f0(client, 0x80000005, msg.m_52))
                v46(msg.at(56), msg.at(60));
            break;
        case 19:
            if (check083936f0(client, 0x80000001, msg.m_52))
                v45(msg.at(56), msg.at(60));
            break;
        case 15:
            v40(msg.at(56), msg.at(60));
            break;
        case 0:
            v27(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 9:
            v35(msg.at(56), msg.at(60));
            break;
        case 4:
            v29(msg.at(56), msg.at(60));
            break;
        case 5:
            v31(msg.at(56), msg.at(60));
            break;
        case 11:
            v37(msg.at(56), msg.at(60));
            break;
        case 25:
            v51(msg.at(56), msg.at(60));
            break;
        case 22:
            if (check083936f0(client, 0x80000003, msg.m_52))
                v48(msg.at(56), msg.at(60));
            break;
        case 23:
            if (check083936f0(client, 0x80000004, msg.m_52))
                v49(msg.at(56), msg.at(60));
            break;
        case 21:
            if (check083936f0(client, 0x80000002, msg.m_52))
                v47(msg.at(56), msg.at(60));
            break;
        case 13:
            v39(msg.at(56), msg.at(60));
            break;
        case 6:
            v32(msg.at(56), msg.at(60), msg.at(72));
            break;
        case 18:
            v44(msg.at(88));
            break;
        case 14:
            v41(msg.at(56), msg.at(60), msg.at(82));
            break;
        case 1:
            v26(msg.at(56), msg.at(60), msg.at(64), msg.at(68));
            break;
        case 8:
            v34(msg.at(56), msg.at(60), msg.at(76));
            break;
        case 2:
            v28(msg.at(56), msg.at(60), msg.at(70));
            break;
        case 3:
            v30(msg.at(56), msg.at(60), msg.at(72));
            break;
        case 10:
            v36(msg.at(56), msg.at(60), msg.at(80));
            break;
        case 24:
            v50(msg.at(56), msg.at(60), msg.at(72));
            break;
        case 12:
            v38(msg.at(56), msg.at(60), msg.at(80));
            break;
        }
        m_busy = 0;
    }
}

class S08442290 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7();
    int check08442230(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08442230");
    void handle(const CStubRequest &msg) __asm__("FUN_08442290");
    char m_4[96];
    int m_busy;
};

void S08442290::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check08442230(client, 0x80000000, msg.m_52))
                v7();
            break;
        case 0:
            v5(msg.at(56));
            break;
        case 1:
            if (check08442230(client, 0x80000000, msg.m_52))
                v6(msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S08443f54 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7();
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10();
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19();
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22();
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27();
    virtual void v28(const CStubField &);
    int check08443ef4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08443ef4");
    void handle(const CStubRequest &msg) __asm__("FUN_08443f54");
    char m_4[96];
    int m_busy;
};

void S08443f54::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 21:
            v27();
            break;
        case 4:
            if (check08443ef4(client, 0x80000000, msg.m_52))
                v10();
            break;
        case 17:
            if (check08443ef4(client, 0x80000007, msg.m_52))
                v22();
            break;
        case 8:
            if (check08443ef4(client, 0x80000003, msg.m_52))
                v14(msg.at(72));
            break;
        case 5:
            if (check08443ef4(client, 0x80000001, msg.m_52))
                v12();
            break;
        case 7:
            if (check08443ef4(client, 0x80000002, msg.m_52))
                v13(msg.at(72));
            break;
        case 13:
            if (check08443ef4(client, 0x80000005, msg.m_52))
                v19();
            break;
        case 18:
            if (check08443ef4(client, 0x80000008, msg.m_52))
                v24(msg.at(72));
            break;
        case 10:
            if (check08443ef4(client, 0x80000004, msg.m_52))
                v16(msg.at(72));
            break;
        case 14:
            if (check08443ef4(client, 0x80000006, msg.m_52))
                v20(msg.at(88));
            break;
        case 0:
            v8(msg.at(60), msg.at(64));
            break;
        case 22:
            if (check08443ef4(client, 0x8000000b, msg.m_52))
                v28(msg.at(108));
            break;
        case 2:
            if (check08443ef4(client, 0x80000000, msg.m_52))
                v9(msg.at(65));
            break;
        case 15:
            if (check08443ef4(client, 0x80000007, msg.m_52))
                v21(msg.at(89));
            break;
        case 19:
            if (check08443ef4(client, 0x80000009, msg.m_52))
                v25(msg.at(100));
            break;
        case 3:
            if (check08443ef4(client, 0x80000001, msg.m_52))
                v11(msg.at(68));
            break;
        case 12:
            v18(msg.at(84));
            break;
        case 16:
            if (check08443ef4(client, 0x80000008, msg.m_52))
                v23(msg.at(90));
            break;
        case 9:
            if (check08443ef4(client, 0x80000004, msg.m_52))
                v15(msg.at(72), msg.at(76));
            break;
        case 11:
            v17(msg.at(80));
            break;
        case 20:
            if (check08443ef4(client, 0x8000000a, msg.m_52))
                v26(msg.at(104));
            break;
        case 6:
            v6(msg.at(56));
            break;
        case 1:
            v7();
            break;
        }
        m_busy = 0;
    }
}

class S08446374 {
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
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &, const CStubField &);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39(const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08446374");
    char m_4[96];
    int m_busy;
};

void S08446374::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 13:
            v34(msg.m_data.at(25));
            break;
        case 5:
            v30();
            break;
        case 4:
            v29();
            break;
        case 6:
            v31(msg.m_data.at(20));
            break;
        case 11:
            v37(msg.m_data.at(32), msg.m_data.at(36), msg.m_data.at(40), msg.m_data.at(44), msg.m_data.at(48), msg.m_data.at(52), msg.m_data.at(56), msg.m_data.at(60), msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 12:
            v38(msg.m_data.at(72));
            break;
        case 3:
            v28();
            break;
        case 2:
            v27(msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 15:
            v40(msg.m_data.at(80));
            break;
        case 19:
            v44(msg.m_data.at(92));
            break;
        case 18:
            v43(msg.m_data.at(88));
            break;
        case 16:
            v41(msg.m_data.at(84));
            break;
        case 14:
            v39(msg.m_data.at(76));
            break;
        case 8:
            v33(msg.m_data.at(24));
            break;
        case 17:
            v42(msg.m_data.at(44));
            break;
        case 9:
            v35(msg.m_data.at(28));
            break;
        case 0:
            v25(msg.m_data.at(0));
            break;
        case 10:
            v36(msg.m_data.at(28));
            break;
        case 1:
            v26(msg.m_data.at(4));
            break;
        case 7:
            v32(msg.m_data.at(4));
            break;
        }
        m_busy = 0;
    }
}

class S08449854 {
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
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(const CStubField &, const CStubField &, const CStubField &);
    virtual void v15();
    virtual void v16();
    int check084497f4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084497f4");
    void handle(const CStubRequest &msg) __asm__("FUN_08449854");
    char m_4[96];
    int m_busy;
};

void S08449854::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v9();
            break;
        case 5:
            v11();
            break;
        case 12:
            v16();
            break;
        case 7:
            v13();
            break;
        case 6:
            v12();
            break;
        case 2:
            v7();
            break;
        case 11:
            v15();
            break;
        case 9:
            if (check084497f4(client, 0x80000005, msg.m_52))
                v4();
            break;
        case 0:
            v5();
            break;
        case 1:
            v6();
            break;
        case 8:
            v10();
            break;
        case 3:
            v8(msg.at(56));
            break;
        case 10:
            v14(msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S0844b64c {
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
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &, const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14();
    virtual void v15(const CStubField &, const CStubField &, const CStubField &);
    virtual void v16();
    virtual void v17();
    void handle(const CStubRequest &msg) __asm__("FUN_0844b64c");
    char m_4[96];
    int m_busy;
};

void S0844b64c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v14();
            break;
        case 6:
            v17();
            break;
        case 1:
            v12(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 5:
            v16();
            break;
        case 0:
            v11(msg.at(56), msg.at(60));
            break;
        case 2:
            v13(msg.at(56));
            break;
        case 4:
            v15(msg.at(68), msg.at(72), msg.at(76));
            break;
        }
        m_busy = 0;
    }
}

class S0844e550 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    void handle(const CStubRequest &msg) __asm__("FUN_0844e550");
    char m_4[96];
    int m_busy;
};

void S0844e550::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v7(msg.at(74), msg.at(78));
            break;
        case 4:
            v8();
            break;
        case 5:
            v9();
            break;
        case 1:
            v6(msg.at(84));
            break;
        case 2:
            v5(msg.at(74), msg.at(76), msg.at(78), msg.at(80), msg.at(64), msg.at(68), msg.at(70), msg.at(72));
            break;
        case 0:
            v4(msg.at(56), msg.at(60), msg.at(64), msg.at(68), msg.at(70), msg.at(72));
            break;
        case 7:
            v11();
            break;
        case 6:
            v10();
            break;
        }
        m_busy = 0;
    }
}

class S08450490 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    int check08450430(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08450430");
    void handle(const CStubRequest &msg) __asm__("FUN_08450490");
    char m_4[96];
    int m_busy;
};

void S08450490::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v6(msg.at(76));
            break;
        case 0:
            if (check08450430(client, 0x80000000, msg.m_52))
                v5(msg.at(56), msg.at(60), msg.at(64), msg.at(68), msg.at(70), msg.at(72));
            break;
        case 2:
            v7(msg.at(80));
            break;
        }
        m_busy = 0;
    }
}

class S0845396c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    int check0845390c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0845390c");
    void handle(const CStubRequest &msg) __asm__("FUN_0845396c");
    char m_4[96];
    int m_busy;
};

void S0845396c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check0845390c(client, 0x80000003, msg.m_52))
                v5(msg.at(72));
            break;
        case 2:
            if (check0845390c(client, 0x80000001, msg.m_52))
                v6(msg.at(72), msg.at(64), msg.at(68));
            break;
        case 4:
            if (check0845390c(client, 0x80000004, msg.m_52))
                v7(msg.at(72), msg.at(76), msg.at(68));
            break;
        case 3:
            if (check0845390c(client, 0x80000002, msg.m_52))
                v8(msg.at(72), msg.at(80), msg.at(84), msg.at(88));
            break;
        case 0:
            if (check0845390c(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S084557e0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8();
    virtual void v9();
    virtual void v10(const CStubField &);
    int check08455780(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08455780");
    void handle(const CStubRequest &msg) __asm__("FUN_084557e0");
    char m_4[96];
    int m_busy;
};

void S084557e0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v8();
            break;
        case 1:
            v6();
            break;
        case 2:
            if (check08455780(client, 0x80000000, msg.m_52))
                v7(msg.at(72));
            break;
        case 5:
            if (check08455780(client, 0x80000003, msg.m_52))
                v10(msg.at(72));
            break;
        case 4:
            if (check08455780(client, 0x80000002, msg.m_52))
                v9();
            break;
        case 0:
            if (check08455780(client, 0x80000001, msg.m_52))
                v5(msg.at(56), msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S08457530 {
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
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &);
    int check084574d0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084574d0");
    void handle(const CStubRequest &msg) __asm__("FUN_08457530");
    char m_4[96];
    int m_busy;
};

void S08457530::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            v23(msg.at(80));
            break;
        case 3:
            if (check084574d0(client, 0x80000002, msg.m_52))
                v25(msg.at(92));
            break;
        case 1:
            v21(msg.at(68));
            break;
        case 2:
            v19(msg.at(60));
            break;
        case 7:
            v24(msg.at(84), msg.at(88));
            break;
        case 4:
            v18(msg.at(56));
            break;
        case 6:
            v22(msg.at(72), msg.at(76));
            break;
        case 0:
            v20(msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S0845af5c {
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
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &);
    virtual void v20();
    virtual void v21();
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29();
    virtual void v30(const CStubField &);
    int check0845aefc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0845aefc");
    void handle(const CStubRequest &msg) __asm__("FUN_0845af5c");
    char m_4[96];
    int m_busy;
};

void S0845af5c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 19:
            v30(msg.m_data.at(180));
            break;
        case 5:
            v18();
            break;
        case 4:
            v17(msg.m_data.at(36));
            break;
        case 9:
            v19(msg.m_data.at(52));
            break;
        case 18:
            v29();
            break;
        case 15:
            v26(msg.m_data.at(88), msg.m_data.at(96), msg.m_data.at(100), msg.m_data.at(84));
            break;
        case 14:
            v25(msg.m_data.at(52), msg.m_data.at(84));
            break;
        case 13:
            v24(msg.m_data.at(76));
            break;
        case 12:
            v23(msg.m_data.at(36), msg.m_data.at(72));
            break;
        case 7:
            v21();
            break;
        case 2:
            v15(msg.m_data.at(52), msg.m_data.at(48));
            break;
        case 1:
            v14(msg.m_data.at(36), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 3:
            v16(msg.m_data.at(56), msg.m_data.at(48));
            break;
        case 10:
            v12(msg.m_data.at(20), msg.m_data.at(16));
            break;
        case 11:
            v11(msg.m_data.at(4), msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 0:
            v13(msg.m_data.at(28));
            break;
        case 8:
            v22(msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 17:
            v27(msg.m_data.at(36), msg.m_data.at(104));
            break;
        case 20:
            if (check0845aefc(client, 0x80000002, msg.m_52))
                v28(msg.m_data.at(132));
            break;
        case 16:
            v10(msg.m_data.at(0));
            break;
        case 6:
            v20();
            break;
        }
        m_busy = 0;
    }
}

class S0845e218 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8();
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11();
    void handle(const CStubRequest &msg) __asm__("FUN_0845e218");
    char m_4[96];
    int m_busy;
};

void S0845e218::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v11();
            break;
        case 1:
            v8();
            break;
        case 2:
            v9(msg.at(64));
            break;
        case 4:
            v10(msg.at(72));
            break;
        case 0:
            v7(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S08460320 {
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
    virtual void v18(const CStubField &);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31();
    virtual void v32(const CStubField &);
    virtual void v33();
    virtual void v34(const CStubField &, const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36();
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39(const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &, const CStubField &);
    virtual void v44(const CStubField &, const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46(const CStubField &);
    virtual void v47(const CStubField &);
    virtual void v48();
    virtual void v49();
    virtual void v50(const CStubField &, const CStubField &);
    virtual void v51(const CStubField &, const CStubField &, const CStubField &);
    virtual void v52(const CStubField &, const CStubField &);
    virtual void v53(const CStubField &, const CStubField &, const CStubField &);
    int check084602c0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084602c0");
    void handle(const CStubRequest &msg) __asm__("FUN_08460320");
    char m_4[96];
    int m_busy;
};

void S08460320::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 19:
            v41(msg.m_data.at(84));
            break;
        case 10:
            v33();
            break;
        case 23:
            if (check084602c0(client, 0x80000003, msg.m_52))
                v45(msg.m_data.at(156));
            break;
        case 12:
            if (check084602c0(client, 0x80000002, msg.m_52))
                v34(msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 25:
            v47(msg.m_data.at(160));
            break;
        case 18:
            v38(msg.m_data.at(72));
            break;
        case 20:
            v42(msg.m_data.at(84));
            break;
        case 15:
            v40(msg.m_data.at(80));
            break;
        case 35:
            if (check084602c0(client, 0x80000006, msg.m_52))
                v50(msg.m_data.at(32), msg.m_data.at(168));
            break;
        case 30:
            if (check084602c0(client, 0x80000005, msg.m_52))
                v52(msg.m_data.at(32), msg.m_data.at(172));
            break;
        case 32:
            if (check084602c0(client, 0x80000005, msg.m_52))
                v51(msg.m_data.at(36), msg.m_data.at(44), msg.m_data.at(172));
            break;
        case 31:
            if (check084602c0(client, 0x80000005, msg.m_52))
                v53(msg.m_data.at(32), msg.m_data.at(168), msg.m_data.at(172));
            break;
        case 1:
            v20();
            break;
        case 0:
            v19();
            break;
        case 17:
            v37(msg.m_data.at(72));
            break;
        case 24:
            v46(msg.m_data.at(160));
            break;
        case 22:
            v39(msg.m_data.at(36));
            break;
        case 16:
            v36();
            break;
        case 3:
            v22(msg.m_data.at(4), msg.m_data.at(8));
            break;
        case 9:
            v32(msg.m_data.at(60));
            break;
        case 33:
            v27(msg.m_data.at(36), msg.m_data.at(44), msg.m_data.at(24), msg.m_data.at(28));
            break;
        case 21:
            v43(msg.m_data.at(84), msg.m_data.at(92));
            break;
        case 13:
            v18(msg.m_data.at(0));
            break;
        case 6:
            v28(msg.m_data.at(48));
            break;
        case 5:
            v25(msg.m_data.at(16), msg.m_data.at(24), msg.m_data.at(28));
            break;
        case 7:
            v29(msg.m_data.at(52));
            break;
        case 8:
            v30(msg.m_data.at(56));
            break;
        case 28:
            v26(msg.m_data.at(32), msg.m_data.at(24), msg.m_data.at(28));
            break;
        case 14:
            v35(msg.m_data.at(72));
            break;
        case 27:
            v44(msg.m_data.at(112), msg.m_data.at(116));
            break;
        case 11:
            v31();
            break;
        case 2:
            v24(msg.m_data.at(4), msg.m_data.at(12));
            break;
        case 26:
            v23(msg.m_data.at(4), msg.m_data.at(8));
            break;
        case 4:
            v21();
            break;
        case 29:
            v48();
            break;
        case 34:
            v49();
            break;
        }
        m_busy = 0;
    }
}

class S08464944 {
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
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22();
    virtual void v23(const CStubField &, const CStubField &, const CStubField &);
    int check084648e4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084648e4");
    void handle(const CStubRequest &msg) __asm__("FUN_08464944");
    char m_4[96];
    int m_busy;
};

void S08464944::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 10:
            v20(msg.m_data.at(80));
            break;
        case 1:
            v10(msg.m_data.at(8));
            break;
        case 0:
            v9(msg.m_data.at(0));
            break;
        case 5:
            v15(msg.m_data.at(48));
            break;
        case 3:
            v13(msg.m_data.at(40));
            break;
        case 4:
            v14(msg.m_data.at(44));
            break;
        case 11:
            v21(msg.m_data.at(84));
            break;
        case 12:
            v22();
            break;
        case 9:
            v19(msg.m_data.at(8), msg.m_data.at(76), msg.m_data.at(16));
            break;
        case 2:
            v11(msg.m_data.at(8), msg.m_data.at(16), msg.m_data.at(0));
            break;
        case 6:
            if (check084648e4(client, 0x80000002, msg.m_52))
                v16(msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 8:
            v18(msg.m_data.at(64));
            break;
        case 14:
            v12(msg.m_data.at(20), msg.m_data.at(36));
            break;
        case 7:
            v17(msg.m_data.at(64), msg.m_data.at(72));
            break;
        case 13:
            if (check084648e4(client, 0x80000005, msg.m_52))
                v23(msg.m_data.at(88), msg.m_data.at(96), msg.m_data.at(104));
            break;
        }
        m_busy = 0;
    }
}

class S0846bc28 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38(const CStubField &);
    virtual void v39();
    virtual void v40(const CStubField &);
    virtual void v41();
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &, const CStubField &);
    virtual void v44(const CStubField &, const CStubField &, const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46();
    virtual void v47(const CStubField &);
    virtual void v48(const CStubField &, const CStubField &, const CStubField &);
    virtual void v49();
    virtual void v50(const CStubField &);
    virtual void v51();
    virtual void v52(const CStubField &);
    virtual void v53(const CStubField &);
    virtual void v54(const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56(const CStubField &);
    virtual void v57(const CStubField &);
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62(const CStubField &);
    virtual void v63(const CStubField &);
    virtual void v64(const CStubField &);
    virtual void v65(const CStubField &, const CStubField &);
    virtual void v66(const CStubField &);
    virtual void v67(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v68(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v69();
    int check0846bbc8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0846bbc8");
    void handle(const CStubRequest &msg) __asm__("FUN_0846bc28");
    char m_4[96];
    int m_busy;
};

void S0846bc28::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 9:
            if (check0846bbc8(client, 0x80000008, msg.m_52))
                v55(msg.m_data.at(60));
            break;
        case 26:
            v64(msg.m_data.at(72));
            break;
        case 24:
            if (check0846bbc8(client, 0x8000000c, msg.m_52))
                v66(msg.m_data.at(84));
            break;
        case 29:
            if (check0846bbc8(client, 0x80000010, msg.m_52))
                v68(msg.m_data.at(104), msg.m_data.at(108), msg.m_data.at(112), msg.m_data.at(116));
            break;
        case 27:
            if (check0846bbc8(client, 0x8000000e, msg.m_52))
                v67(msg.m_data.at(88), msg.m_data.at(92), msg.m_data.at(96), msg.m_data.at(32), msg.m_data.at(100));
            break;
        case 5:
            if (check0846bbc8(client, 0x80000002, msg.m_52))
                v51();
            break;
        case 23:
            if (check0846bbc8(client, 0x8000000b, msg.m_52))
                v65(msg.m_data.at(76), msg.m_data.at(80));
            break;
        case 25:
            if (check0846bbc8(client, 0x8000000d, msg.m_52))
                v44(msg.m_data.at(12), msg.m_data.at(20), msg.m_data.at(24));
            break;
        case 18:
            v38(msg.m_data.at(0));
            break;
        case 28:
            if (check0846bbc8(client, 0x8000000f, msg.m_52))
                v56(msg.m_data.at(32));
            break;
        case 31:
            v49();
            break;
        case 3:
            if (check0846bbc8(client, 0x80000002, msg.m_52))
                v47(msg.m_data.at(32));
            break;
        case 20:
            if (check0846bbc8(client, 0x80000002, msg.m_52))
                v48(msg.m_data.at(32), msg.m_data.at(36), msg.m_data.at(40));
            break;
        case 19:
            v39();
            break;
        case 10:
            if (check0846bbc8(client, 0x80000007, msg.m_52))
                v57(msg.m_data.at(64));
            break;
        case 2:
            if (check0846bbc8(client, 0x80000002, msg.m_52))
                v46();
            break;
        case 14:
            if (check0846bbc8(client, 0x80000005, msg.m_52))
                v61();
            break;
        case 17:
            if (check0846bbc8(client, 0x80000001, msg.m_52))
                v43(msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 11:
            if (check0846bbc8(client, 0x80000009, msg.m_52))
                v58();
            break;
        case 21:
            v40(msg.m_data.at(4));
            break;
        case 30:
            if (check0846bbc8(client, 0x80000011, msg.m_52))
                v69();
            break;
        case 12:
            if (check0846bbc8(client, 0x8000000a, msg.m_52))
                v59();
            break;
        case 16:
            if (check0846bbc8(client, 0x80000003, msg.m_52))
                v63(msg.m_data.at(72));
            break;
        case 1:
            v45(msg.m_data.at(28));
            break;
        case 4:
            v50(msg.m_data.at(44));
            break;
        case 6:
            if (check0846bbc8(client, 0x80000002, msg.m_52))
                v52(msg.m_data.at(48));
            break;
        case 15:
            if (check0846bbc8(client, 0x80000004, msg.m_52))
                v62(msg.m_data.at(68));
            break;
        case 13:
            if (check0846bbc8(client, 0x80000006, msg.m_52))
                v60();
            break;
        case 7:
            v53(msg.m_data.at(52));
            break;
        case 8:
            v54(msg.m_data.at(56));
            break;
        case 0:
            if (check0846bbc8(client, 0x80000000, msg.m_52))
                v42(msg.m_data.at(8));
            break;
        case 22:
            v41();
            break;
        }
        m_busy = 0;
    }
}

class S08474e0c {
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
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &, const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32();
    virtual void v33();
    virtual void v34(const CStubField &, const CStubField &);
    virtual void v35();
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39();
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &, const CStubField &);
    virtual void v46(const CStubField &);
    virtual void v47(const CStubField &);
    virtual void v48(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08474e0c");
    char m_4[96];
    int m_busy;
};

void S08474e0c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 7:
            v38(msg.m_data.at(49));
            break;
        case 0:
            v28(msg.m_data.at(0));
            break;
        case 16:
            v45(msg.m_data.at(16), msg.m_data.at(20));
            break;
        case 9:
            v41(msg.m_data.at(52));
            break;
        case 8:
            v40(msg.m_data.at(50));
            break;
        case 20:
            v48(msg.m_data.at(88));
            break;
        case 15:
            v44(msg.m_data.at(68));
            break;
        case 2:
            v31(msg.m_data.at(12));
            break;
        case 11:
            v43(msg.m_data.at(64));
            break;
        case 18:
            v46(msg.m_data.at(72));
            break;
        case 6:
            v37(msg.m_data.at(48));
            break;
        case 5:
            v36(msg.m_data.at(24));
            break;
        case 19:
            v47(msg.m_data.at(84));
            break;
        case 10:
            v42(msg.m_data.at(56));
            break;
        case 3:
            v32();
            break;
        case 17:
            v33();
            break;
        case 12:
            v39();
            break;
        case 13:
            v35();
            break;
        case 14:
            v30(msg.m_data.at(4));
            break;
        case 4:
            v34(msg.m_data.at(16), msg.m_data.at(20));
            break;
        case 1:
            v29(msg.m_data.at(4), msg.m_data.at(8));
            break;
        }
        m_busy = 0;
    }
}

class S0847cde8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &);
    virtual void v28(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v29(const CStubField &, const CStubField &, const CStubField &);
    int check0847cd88(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0847cd88");
    void handle(const CStubRequest &msg) __asm__("FUN_0847cde8");
    char m_4[96];
    int m_busy;
};

void S0847cde8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 17:
            v10(msg.at(60), msg.at(61));
            break;
        case 4:
            v15(msg.at(60), msg.at(61), msg.at(74));
            break;
        case 6:
            v17(msg.at(60), msg.at(61), msg.at(74));
            break;
        case 5:
            v16(msg.at(60), msg.at(61), msg.at(74));
            break;
        case 8:
            v18(msg.at(60), msg.at(61), msg.at(74));
            break;
        case 1:
            v11(msg.at(60), msg.at(61));
            break;
        case 3:
            v13(msg.at(60), msg.at(61));
            break;
        case 2:
            v12(msg.at(60), msg.at(61));
            break;
        case 7:
            v14(msg.at(60), msg.at(61));
            break;
        case 15:
            v23(msg.at(60), msg.at(61));
            break;
        case 19:
            v25(msg.at(60), msg.at(61));
            break;
        case 22:
            v27(msg.at(60), msg.at(61));
            break;
        case 13:
            if (check0847cd88(client, 0x80000002, msg.m_52))
                v6(msg.at(56), msg.at(60), msg.at(61));
            break;
        case 0:
            v8(msg.at(60), msg.at(61), msg.at(64));
            break;
        case 9:
            v19(msg.at(60), msg.at(61), msg.at(76));
            break;
        case 11:
            v21(msg.at(60), msg.at(61), msg.at(76));
            break;
        case 10:
            v20(msg.at(60), msg.at(61), msg.at(76));
            break;
        case 23:
            v29(msg.at(92), msg.at(93), msg.at(100));
            break;
        case 12:
            v22(msg.at(60), msg.at(61), msg.at(76));
            break;
        case 16:
            v24(msg.at(60), msg.at(61), msg.at(80));
            break;
        case 18:
            v26(msg.at(60), msg.at(61), msg.at(84), msg.at(86), msg.at(88), msg.at(90));
            break;
        case 20:
            v28(msg.at(92), msg.at(93), msg.at(94), msg.at(96), msg.at(84), msg.at(86));
            break;
        case 21:
            v9(msg.at(60), msg.at(61), msg.at(68), msg.at(72), msg.at(64));
            break;
        case 14:
            v7(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S084894a0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8();
    virtual void v9();
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13(const CStubField &);
    int check08489440(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08489440");
    void handle(const CStubRequest &msg) __asm__("FUN_084894a0");
    char m_4[96];
    int m_busy;
};

void S084894a0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check08489440(client, 0x80000002, msg.m_52))
                v9();
            break;
        case 5:
            if (check08489440(client, 0x80000007, msg.m_52))
                v5();
            break;
        case 4:
            if (check08489440(client, 0x80000006, msg.m_52))
                v4();
            break;
        case 0:
            if (check08489440(client, 0x80000000, msg.m_52))
                v6();
            break;
        case 3:
            if (check08489440(client, 0x80000003, msg.m_52))
                v7(msg.at(56));
            break;
        case 8:
            if (check08489440(client, 0x8000000a, msg.m_52))
                v12();
            break;
        case 6:
            if (check08489440(client, 0x80000008, msg.m_52))
                v10(msg.at(56), msg.at(76));
            break;
        case 9:
            if (check08489440(client, 0x8000000b, msg.m_52))
                v13(msg.at(100));
            break;
        case 7:
            if (check08489440(client, 0x80000009, msg.m_52))
                v11(msg.at(80));
            break;
        case 1:
            if (check08489440(client, 0x80000001, msg.m_52))
                v8();
            break;
        }
        m_busy = 0;
    }
}

class S0848dc5c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    int check0848dbfc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0848dbfc");
    void handle(const CStubRequest &msg) __asm__("FUN_0848dc5c");
    char m_4[96];
    int m_busy;
};

void S0848dc5c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            if (check0848dbfc(client, 0x80000005, msg.m_52))
                v10(msg.at(56), msg.at(76));
            break;
        case 6:
            if (check0848dbfc(client, 0x80000009, msg.m_52))
                v15(msg.at(56), msg.at(80));
            break;
        case 5:
            if (check0848dbfc(client, 0x80000008, msg.m_52))
                v14(msg.at(56), msg.at(80));
            break;
        case 9:
            if (check0848dbfc(client, 0x80000002, msg.m_52))
                v6(msg.at(56), msg.at(60));
            break;
        case 2:
            if (check0848dbfc(client, 0x80000003, msg.m_52))
                v7(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 8:
            if (check0848dbfc(client, 0x80000006, msg.m_52))
                v11(msg.at(56));
            break;
        case 7:
            if (check0848dbfc(client, 0x80000007, msg.m_52))
                v12(msg.at(56));
            break;
        case 4:
            if (check0848dbfc(client, 0x80000001, msg.m_52))
                v13(msg.at(56), msg.at(60));
            break;
        case 0:
            if (check0848dbfc(client, 0x80000000, msg.m_52))
                v9(msg.at(56), msg.at(68));
            break;
        case 1:
            if (check0848dbfc(client, 0x80000004, msg.m_52))
                v8(msg.at(56), msg.at(68), msg.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S084cae84 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v7();
    virtual void v8();
    int check084cae24(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084cae24");
    void handle(const CStubRequest &msg) __asm__("FUN_084cae84");
    char m_4[96];
    int m_busy;
};

void S084cae84::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check084cae24(client, 0x80000001, msg.m_52))
                v7();
            break;
        case 3:
            if (check084cae24(client, 0x80000004, msg.m_52))
                v8();
            break;
        case 0:
            if (check084cae24(client, 0x80000000, msg.m_52))
                v5(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 2:
            if (check084cae24(client, 0x80000003, msg.m_52))
                v6(msg.at(68), msg.at(60), msg.at(64), msg.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S084cc384 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5();
    virtual void v6(const CStubField &);
    int check084cc324(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084cc324");
    void handle(const CStubRequest &msg) __asm__("FUN_084cc384");
    char m_4[96];
    int m_busy;
};

void S084cc384::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check084cc324(client, 0x80000001, msg.m_52))
                v5();
            break;
        case 2:
            if (check084cc324(client, 0x80000004, msg.m_52))
                v6(msg.at(60));
            break;
        case 0:
            if (check084cc324(client, 0x80000000, msg.m_52))
                v4(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S084cd440 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8();
    virtual void v9();
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13();
    virtual void v14(const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &);
    int check084cd3e0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084cd3e0");
    void handle(const CStubRequest &msg) __asm__("FUN_084cd440");
    char m_4[96];
    int m_busy;
};

void S084cd440::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 10:
            if (check084cd3e0(client, 0x8000000b, msg.m_52))
                v17(msg.at(92), msg.at(96), msg.at(100));
            break;
        case 7:
            if (check084cd3e0(client, 0x80000008, msg.m_52))
                v14(msg.at(76), msg.at(80), msg.at(84));
            break;
        case 8:
            if (check084cd3e0(client, 0x80000009, msg.m_52))
                v15(msg.at(88), msg.at(80));
            break;
        case 3:
            if (check084cd3e0(client, 0x80000003, msg.m_52))
                v10(msg.at(60));
            break;
        case 6:
            v13();
            break;
        case 1:
            if (check084cd3e0(client, 0x80000001, msg.m_52))
                v8();
            break;
        case 5:
            if (check084cd3e0(client, 0x80000005, msg.m_52))
                v12(msg.at(60));
            break;
        case 2:
            if (check084cd3e0(client, 0x80000002, msg.m_52))
                v9();
            break;
        case 0:
            if (check084cd3e0(client, 0x80000000, msg.m_52))
                v7(msg.at(56));
            break;
        case 4:
            if (check084cd3e0(client, 0x80000004, msg.m_52))
                v11(msg.at(60));
            break;
        case 9:
            if (check084cd3e0(client, 0x8000000a, msg.m_52))
                v16(msg.at(76));
            break;
        }
        m_busy = 0;
    }
}

class S084d0e78 {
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
    virtual void v10();
    virtual void v11();
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14();
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20();
    virtual void v21(const CStubField &, const CStubField &);
    int check084d0e18(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084d0e18");
    void handle(const CStubRequest &msg) __asm__("FUN_084d0e78");
    char m_4[96];
    int m_busy;
};

void S084d0e78::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 10:
            if (check084d0e18(client, 0x8000000b, msg.m_52))
                v19(msg.at(76), msg.at(92));
            break;
        case 0:
            if (check084d0e18(client, 0x80000000, msg.m_52))
                v13(msg.at(60));
            break;
        case 1:
            v14();
            break;
        case 3:
            if (check084d0e18(client, 0x80000002, msg.m_52))
                v10();
            break;
        case 5:
            if (check084d0e18(client, 0x80000004, msg.m_52))
                v12(msg.at(60));
            break;
        case 4:
            if (check084d0e18(client, 0x80000003, msg.m_52))
                v11();
            break;
        case 9:
            if (check084d0e18(client, 0x80000009, msg.m_52))
                v18(msg.at(80), msg.at(84), msg.at(88));
            break;
        case 11:
            if (check084d0e18(client, 0x8000000c, msg.m_52))
                v20();
            break;
        case 7:
            if (check084d0e18(client, 0x80000007, msg.m_52))
                v16(msg.at(76));
            break;
        case 2:
            if (check084d0e18(client, 0x80000001, msg.m_52))
                v9(msg.at(56));
            break;
        case 6:
            if (check084d0e18(client, 0x80000005, msg.m_52))
                v15(msg.at(60));
            break;
        case 8:
            if (check084d0e18(client, 0x80000008, msg.m_52))
                v17(msg.at(76));
            break;
        case 12:
            if (check084d0e18(client, 0x8000000d, msg.m_52))
                v21(msg.at(96), msg.at(100));
            break;
        }
        m_busy = 0;
    }
}

class S084d343c {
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
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22();
    virtual void v23(const CStubField &);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30(const CStubField &, const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &, const CStubField &);
    virtual void v33(const CStubField &, const CStubField &);
    virtual void v34(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v35();
    virtual void v36(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v37();
    virtual void v38(const CStubField &, const CStubField &);
    virtual void v39(const CStubField &, const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43();
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46();
    virtual void v47();
    virtual void v48(const CStubField &);
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58(const CStubField &);
    virtual void v59();
    virtual void v60(const CStubField &);
    int check084d33dc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084d33dc");
    void handle(const CStubRequest &msg) __asm__("FUN_084d343c");
    char m_4[96];
    int m_busy;
};

void S084d343c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 28:
            if (check084d33dc(client, 0x80000025, msg.m_52))
                v47();
            break;
        case 25:
            if (check084d33dc(client, 0x80000022, msg.m_52))
                v44(msg.m_data.at(92));
            break;
        case 1:
            if (check084d33dc(client, 0x80000001, msg.m_52))
                v20();
            break;
        case 7:
            if (check084d33dc(client, 0x80000007, msg.m_52))
                v28();
            break;
        case 6:
            if (check084d33dc(client, 0x80000006, msg.m_52))
                v27();
            break;
        case 0:
            if (check084d33dc(client, 0x80000000, msg.m_52))
                v19();
            break;
        case 4:
            if (check084d33dc(client, 0x80000004, msg.m_52))
                v25();
            break;
        case 26:
            if (check084d33dc(client, 0x80000023, msg.m_52))
                v45(msg.m_data.at(96));
            break;
        case 27:
            if (check084d33dc(client, 0x80000024, msg.m_52))
                v46();
            break;
        case 30:
            if (check084d33dc(client, 0x80000027, msg.m_52))
                v49();
            break;
        case 40:
            if (check084d33dc(client, 0x80000031, msg.m_52))
                v59();
            break;
        case 36:
            if (check084d33dc(client, 0x8000002d, msg.m_52))
                v55();
            break;
        case 37:
            if (check084d33dc(client, 0x8000002e, msg.m_52))
                v56();
            break;
        case 38:
            if (check084d33dc(client, 0x8000002f, msg.m_52))
                v57();
            break;
        case 39:
            if (check084d33dc(client, 0x80000030, msg.m_52))
                v58(msg.m_data.at(96));
            break;
        case 35:
            if (check084d33dc(client, 0x8000002c, msg.m_52))
                v54();
            break;
        case 29:
            if (check084d33dc(client, 0x80000026, msg.m_52))
                v48(msg.m_data.at(100));
            break;
        case 14:
            if (check084d33dc(client, 0x80000011, msg.m_52))
                v39(msg.m_data.at(24), msg.m_data.at(52));
            break;
        case 33:
            if (check084d33dc(client, 0x8000002a, msg.m_52))
                v52();
            break;
        case 32:
            if (check084d33dc(client, 0x80000029, msg.m_52))
                v51();
            break;
        case 34:
            if (check084d33dc(client, 0x8000002b, msg.m_52))
                v53();
            break;
        case 10:
            if (check084d33dc(client, 0x8000000a, msg.m_52))
                v31(msg.m_data.at(20));
            break;
        case 3:
            if (check084d33dc(client, 0x80000003, msg.m_52))
                v23(msg.m_data.at(8));
            break;
        case 22:
            v24();
            break;
        case 21:
            if (check084d33dc(client, 0x80000021, msg.m_52))
                v43();
            break;
        case 8:
            if (check084d33dc(client, 0x80000008, msg.m_52))
                v29();
            break;
        case 5:
            if (check084d33dc(client, 0x80000005, msg.m_52))
                v26();
            break;
        case 31:
            if (check084d33dc(client, 0x80000028, msg.m_52))
                v50();
            break;
        case 12:
            if (check084d33dc(client, 0x8000000d, msg.m_52))
                v33(msg.m_data.at(24), msg.m_data.at(44));
            break;
        case 13:
            if (check084d33dc(client, 0x8000000f, msg.m_52))
                v34(msg.m_data.at(24), msg.m_data.at(48), msg.m_data.at(52), msg.m_data.at(28));
            break;
        case 24:
            v35();
            break;
        case 15:
            if (check084d33dc(client, 0x80000013, msg.m_52))
                v36(msg.m_data.at(24), msg.m_data.at(56), msg.m_data.at(60), msg.m_data.at(64), msg.m_data.at(28), msg.m_data.at(68));
            break;
        case 11:
            if (check084d33dc(client, 0x8000000b, msg.m_52))
                v32(msg.m_data.at(24), msg.m_data.at(28));
            break;
        case 16:
            if (check084d33dc(client, 0x80000015, msg.m_52))
                v37();
            break;
        case 17:
            if (check084d33dc(client, 0x80000017, msg.m_52))
                v38(msg.m_data.at(72), msg.m_data.at(76));
            break;
        case 2:
            if (check084d33dc(client, 0x80000002, msg.m_52))
                v21(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 23:
            v22();
            break;
        case 19:
            if (check084d33dc(client, 0x8000001e, msg.m_52))
                v41(msg.m_data.at(84));
            break;
        case 41:
            if (check084d33dc(client, 0x80000032, msg.m_52))
                v60(msg.m_data.at(104));
            break;
        case 18:
            if (check084d33dc(client, 0x8000001d, msg.m_52))
                v40(msg.m_data.at(80));
            break;
        case 9:
            if (check084d33dc(client, 0x80000009, msg.m_52))
                v30(msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 20:
            if (check084d33dc(client, 0x80000020, msg.m_52))
                v42(msg.m_data.at(88));
            break;
        }
        m_busy = 0;
    }
}

class S084db194 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7();
    virtual void v8();
    int check084db134(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084db134");
    void handle(const CStubRequest &msg) __asm__("FUN_084db194");
    char m_4[96];
    int m_busy;
};

void S084db194::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check084db134(client, 0x80000002, msg.m_52))
                v7();
            break;
        case 0:
            if (check084db134(client, 0x80000000, msg.m_52))
                v5(msg.at(56));
            break;
        case 1:
            if (check084db134(client, 0x80000001, msg.m_52))
                v6(msg.at(60));
            break;
        case 3:
            if (check084db134(client, 0x80000003, msg.m_52))
                v8();
            break;
        }
        m_busy = 0;
    }
}

class S085258dc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9();
    virtual void v10(const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    int check0852587c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0852587c");
    void handle(const CStubRequest &msg) __asm__("FUN_085258dc");
    char m_4[96];
    int m_busy;
};

void S085258dc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 9:
            if (check0852587c(client, 0x80000009, msg.m_52))
                v16(msg.at(112), msg.at(113));
            break;
        case 2:
            if (check0852587c(client, 0x80000002, msg.m_52))
                v14(msg.at(108));
            break;
        case 7:
            if (check0852587c(client, 0x80000006, msg.m_52))
                v12(msg.at(64), msg.at(68));
            break;
        case 5:
            if (check0852587c(client, 0x80000004, msg.m_52))
                v10(msg.at(64), msg.at(60), msg.at(68));
            break;
        case 3:
            if (check0852587c(client, 0x80000003, msg.m_52))
                v15(msg.at(108));
            break;
        case 4:
            if (check0852587c(client, 0x80000008, msg.m_52))
                v7(msg.at(56));
            break;
        case 8:
            if (check0852587c(client, 0x80000007, msg.m_52))
                v13(msg.at(64), msg.at(68), msg.at(70), msg.at(76), msg.at(100), msg.at(104));
            break;
        case 0:
            if (check0852587c(client, 0x80000000, msg.m_52))
                v8(msg.at(60));
            break;
        case 6:
            if (check0852587c(client, 0x80000005, msg.m_52))
                v11(msg.at(64), msg.at(60), msg.at(68), msg.at(70), msg.at(76), msg.at(100), msg.at(104));
            break;
        case 1:
            if (check0852587c(client, 0x80000001, msg.m_52))
                v9();
            break;
        }
        m_busy = 0;
    }
}

class S085272a0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    virtual void v6();
    virtual void v7();
    int check08527240(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08527240");
    void handle(const CStubRequest &msg) __asm__("FUN_085272a0");
    char m_4[96];
    int m_busy;
};

void S085272a0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v5(msg.at(56), msg.at(58), msg.at(64));
            break;
        case 0:
            v4(msg.at(56), msg.at(58), msg.at(64));
            break;
        case 2:
            if (check08527240(client, 0x80000000, msg.m_52))
                v6();
            break;
        case 3:
            if (check08527240(client, 0x80000001, msg.m_52))
                v7();
            break;
        }
        m_busy = 0;
    }
}

class S08528e8c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    int check08528e2c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08528e2c");
    void handle(const CStubRequest &msg) __asm__("FUN_08528e8c");
    char m_4[96];
    int m_busy;
};

void S08528e8c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v9(msg.at(56), msg.at(60));
            break;
        case 5:
            v10(msg.at(56), msg.at(60));
            break;
        case 2:
            v5(msg.at(56));
            break;
        case 0:
            if (check08528e2c(client, 0x80000000, msg.m_52))
                v7(msg.at(56), msg.at(60), msg.at(62), msg.at(68), msg.at(92), msg.at(96));
            break;
        case 1:
            if (check08528e2c(client, 0x80000001, msg.m_52))
                v8(msg.at(56), msg.at(60), msg.at(62), msg.at(68), msg.at(92), msg.at(96));
            break;
        case 3:
            v6(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S085375fc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    int check0853759c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0853759c");
    void handle(const CStubRequest &msg) __asm__("FUN_085375fc");
    char m_4[96];
    int m_busy;
};

void S085375fc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check0853759c(client, 0x80000002, msg.m_52))
                v7(msg.at(68));
            break;
        case 4:
            if (check0853759c(client, 0x80000004, msg.m_52))
                v9(msg.at(80));
            break;
        case 3:
            if (check0853759c(client, 0x80000003, msg.m_52))
                v8(msg.at(72));
            break;
        case 1:
            if (check0853759c(client, 0x80000001, msg.m_52))
                v5(msg.at(56));
            break;
        case 0:
            if (check0853759c(client, 0x80000000, msg.m_52))
                v6(msg.at(60), msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S0853a644 {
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
    virtual void v13(const CStubField &);
    virtual void v14();
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16();
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19();
    virtual void v20(const CStubField &);
    virtual void v21();
    virtual void v22();
    virtual void v23(const CStubField &);
    virtual void v24();
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    int check0853a5e4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0853a5e4");
    void handle(const CStubRequest &msg) __asm__("FUN_0853a644");
    char m_4[96];
    int m_busy;
};

void S0853a644::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 7:
            if (check0853a5e4(client, 0x80000007, msg.m_52))
                v19();
            break;
        case 8:
            if (check0853a5e4(client, 0x80000008, msg.m_52))
                v20(msg.at(76));
            break;
        case 4:
            if (check0853a5e4(client, 0x80000004, msg.m_52))
                v14();
            break;
        case 13:
            if (check0853a5e4(client, 0x8000000d, msg.m_52))
                v25(msg.at(84));
            break;
        case 6:
            if (check0853a5e4(client, 0x80000006, msg.m_52))
                v16();
            break;
        case 1:
            if (check0853a5e4(client, 0x80000001, msg.m_52))
                v18(msg.at(72));
            break;
        case 3:
            if (check0853a5e4(client, 0x80000003, msg.m_52))
                v13(msg.at(60));
            break;
        case 18:
            if (check0853a5e4(client, 0x80000012, msg.m_52))
                v30(msg.at(56));
            break;
        case 15:
            if (check0853a5e4(client, 0x80000010, msg.m_52))
                v27(msg.at(92), msg.at(60), msg.at(96));
            break;
        case 11:
            if (check0853a5e4(client, 0x8000000b, msg.m_52))
                v23(msg.at(80));
            break;
        case 12:
            if (check0853a5e4(client, 0x8000000c, msg.m_52))
                v24();
            break;
        case 10:
            if (check0853a5e4(client, 0x8000000a, msg.m_52))
                v22();
            break;
        case 9:
            if (check0853a5e4(client, 0x80000009, msg.m_52))
                v21();
            break;
        case 17:
            v29(msg.at(96));
            break;
        case 5:
            if (check0853a5e4(client, 0x80000005, msg.m_52))
                v15(msg.at(56), msg.at(64));
            break;
        case 2:
            if (check0853a5e4(client, 0x80000002, msg.m_52))
                v12(msg.at(56));
            break;
        case 0:
            if (check0853a5e4(client, 0x80000000, msg.m_52))
                v17(msg.at(68));
            break;
        case 16:
            if (check0853a5e4(client, 0x80000011, msg.m_52))
                v28(msg.at(60));
            break;
        case 14:
            if (check0853a5e4(client, 0x8000000e, msg.m_52))
                v26(msg.at(88));
            break;
        }
        m_busy = 0;
    }
}

class S08542828 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    int check085427c8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_085427c8");
    void handle(const CStubRequest &msg) __asm__("FUN_08542828");
    char m_4[96];
    int m_busy;
};

void S08542828::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v6(msg.at(88), msg.at(92));
            break;
        case 0:
            if (check085427c8(client, 0x80000000, msg.m_52))
                v4(msg.at(56));
            break;
        case 1:
            v5(msg.at(88), msg.at(92));
            break;
        }
        m_busy = 0;
    }
}

class S085542d0 {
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
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_085542d0");
    char m_4[96];
    int m_busy;
};

void S085542d0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v20(msg.m_data.at(20));
            break;
        case 3:
            v19(msg.m_data.at(16));
            break;
        case 0:
            v16(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 7:
            v23(msg.m_data.at(32), msg.m_data.at(4));
            break;
        case 8:
            v24(msg.m_data.at(76));
            break;
        case 1:
            v17(msg.m_data.at(8));
            break;
        case 2:
            v18(msg.m_data.at(12));
            break;
        case 5:
            v21(msg.m_data.at(24), msg.m_data.at(4));
            break;
        case 6:
            v22(msg.m_data.at(28));
            break;
        }
        m_busy = 0;
    }
}

class S085f300c {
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
    int check085f2fac(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_085f2fac");
    void handle(const CStubRequest &msg) __asm__("FUN_085f300c");
    char m_4[96];
    int m_busy;
};

void S085f300c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check085f2fac(client, 0x80000000, msg.m_52))
                v7();
            break;
        case 3:
            v8();
            break;
        case 0:
            v5();
            break;
        case 1:
            v6();
            break;
        case 4:
            v9();
            break;
        case 5:
            v10();
            break;
        }
        m_busy = 0;
    }
}

class S085f462c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &);
    int check085f45cc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_085f45cc");
    void handle(const CStubRequest &msg) __asm__("FUN_085f462c");
    char m_4[96];
    int m_busy;
};

void S085f462c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v4(msg.m_data.at(0));
            break;
        case 3:
            v7(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 14:
            if (check085f45cc(client, 0x80000005, msg.m_52))
                v17(msg.m_data.at(40), msg.m_data.at(36));
            break;
        case 16:
            if (check085f45cc(client, 0x80000007, msg.m_52))
                v21(msg.m_data.at(40), msg.m_data.at(36));
            break;
        case 15:
            if (check085f45cc(client, 0x80000006, msg.m_52))
                v19(msg.m_data.at(40), msg.m_data.at(36));
            break;
        case 8:
            if (check085f45cc(client, 0x80000004, msg.m_52))
                v14(msg.m_data.at(36));
            break;
        case 5:
            if (check085f45cc(client, 0x80000002, msg.m_52))
                v9(msg.m_data.at(40));
            break;
        case 17:
            if (check085f45cc(client, 0x80000008, msg.m_52))
                v23(msg.m_data.at(40), msg.m_data.at(36));
            break;
        case 18:
            v11(msg.m_data.at(36));
            break;
        case 21:
            v25(msg.m_data.at(36));
            break;
        case 10:
            v16(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(72));
            break;
        case 12:
            v20(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(72));
            break;
        case 11:
            v18(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(72));
            break;
        case 9:
            v15(msg.m_data.at(36), msg.m_data.at(68));
            break;
        case 2:
            v6(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(44));
            break;
        case 4:
            v8(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 13:
            v22(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(72));
            break;
        case 20:
            v24(msg.m_data.at(40), msg.m_data.at(36));
            break;
        case 1:
            v5(msg.m_data.at(32), msg.m_data.at(36));
            break;
        case 7:
            v13(msg.m_data.at(36), msg.m_data.at(64));
            break;
        case 6:
            v10(msg.m_data.at(36), msg.m_data.at(60));
            break;
        case 19:
            v12(msg.m_data.at(36));
            break;
        }
        m_busy = 0;
    }
}

class S085f7c20 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    int check085f7bc0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_085f7bc0");
    void handle(const CStubRequest &msg) __asm__("FUN_085f7c20");
    char m_4[96];
    int m_busy;
};

void S085f7c20::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check085f7bc0(client, 0x80000002, msg.m_52))
                v8(msg.at(56));
            break;
        case 3:
            if (check085f7bc0(client, 0x80000003, msg.m_52))
                v9(msg.at(56));
            break;
        case 0:
            if (check085f7bc0(client, 0x80000000, msg.m_52))
                v6(msg.at(56));
            break;
        case 1:
            if (check085f7bc0(client, 0x80000001, msg.m_52))
                v7(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S086becf8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8();
    virtual void v9(const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    int check086bec98(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_086bec98");
    void handle(const CStubRequest &msg) __asm__("FUN_086becf8");
    char m_4[96];
    int m_busy;
};

void S086becf8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v9(msg.at(56), msg.at(72), msg.at(88));
            break;
        case 3:
            v11(msg.at(56), msg.at(104));
            break;
        case 4:
            if (check086bec98(client, 0x80000000, msg.m_52))
                v8();
            break;
        case 2:
            v10(msg.at(56), msg.at(104));
            break;
        case 0:
            v7(msg.at(56), msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S086c1458 {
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
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    int check086c13f8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_086c13f8");
    void handle(const CStubRequest &msg) __asm__("FUN_086c1458");
    char m_4[96];
    int m_busy;
};

void S086c1458::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 13:
            v29(msg.at(84));
            break;
        case 9:
            if (check086c13f8(client, 0x80000006, msg.m_52))
                v24();
            break;
        case 18:
            if (check086c13f8(client, 0x8000000a, msg.m_52))
                v33(msg.at(88));
            break;
        case 4:
            if (check086c13f8(client, 0x80000000, msg.m_52))
                v18();
            break;
        case 3:
            if (check086c13f8(client, 0x80000004, msg.m_52))
                v22(msg.at(73), msg.at(74));
            break;
        case 15:
            if (check086c13f8(client, 0x80000009, msg.m_52))
                v27();
            break;
        case 10:
            if (check086c13f8(client, 0x80000007, msg.m_52))
                v25();
            break;
        case 0:
            if (check086c13f8(client, 0x80000001, msg.m_52))
                v19(msg.at(72));
            break;
        case 2:
            if (check086c13f8(client, 0x80000003, msg.m_52))
                v21(msg.at(73), msg.at(74));
            break;
        case 19:
            if (check086c13f8(client, 0x8000000b, msg.m_52))
                v34(msg.at(88));
            break;
        case 12:
            v28(msg.at(80));
            break;
        case 1:
            if (check086c13f8(client, 0x80000002, msg.m_52))
                v20(msg.at(73), msg.at(74));
            break;
        case 11:
            if (check086c13f8(client, 0x80000008, msg.m_52))
                v26();
            break;
        case 8:
            if (check086c13f8(client, 0x80000005, msg.m_52))
                v23(msg.at(76));
            break;
        case 6:
            v16(msg.at(64));
            break;
        case 7:
            v17(msg.at(68));
            break;
        case 5:
            v15(msg.at(56), msg.at(60));
            break;
        case 20:
            v35(msg.at(84));
            break;
        case 14:
            v30();
            break;
        case 21:
            v36(msg.at(92));
            break;
        case 16:
            v31();
            break;
        case 17:
            v32();
            break;
        }
        m_busy = 0;
    }
}

class S08709394 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64(const CStubField &, const CStubField &);
    virtual void v65(const CStubField &);
    virtual void v66(const CStubField &);
    virtual void v67(const CStubField &);
    virtual void v68(const CStubField &);
    virtual void v69(const CStubField &, const CStubField &);
    virtual void v70();
    virtual void v71(const CStubField &);
    virtual void v72(const CStubField &);
    virtual void v73(const CStubField &, const CStubField &, const CStubField &);
    virtual void v74(const CStubField &, const CStubField &);
    virtual void v75();
    virtual void v76(const CStubField &);
    virtual void v77(const CStubField &);
    virtual void v78(const CStubField &, const CStubField &, const CStubField &);
    virtual void v79();
    virtual void v80(const CStubField &);
    virtual void v81(const CStubField &);
    virtual void v82(const CStubField &);
    virtual void v83();
    virtual void v84();
    virtual void v85(const CStubField &, const CStubField &);
    virtual void v86();
    virtual void v87(const CStubField &);
    virtual void v88(const CStubField &, const CStubField &);
    virtual void v89();
    virtual void v90(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v91(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v92(const CStubField &);
    virtual void v93(const CStubField &);
    virtual void v94(const CStubField &);
    virtual void v95();
    virtual void v96();
    virtual void v97(const CStubField &);
    virtual void v98();
    virtual void v99(const CStubField &);
    virtual void v100(const CStubField &, const CStubField &, const CStubField &);
    virtual void v101(const CStubField &);
    virtual void v102(const CStubField &);
    virtual void v103(const CStubField &);
    virtual void v104(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v105(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v106(const CStubField &, const CStubField &);
    virtual void v107();
    virtual void v108();
    virtual void v109(const CStubField &);
    virtual void v110(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v111(const CStubField &, const CStubField &, const CStubField &);
    virtual void v112(const CStubField &, const CStubField &);
    virtual void v113();
    virtual void v114(const CStubField &);
    virtual void v115();
    virtual void v116(const CStubField &);
    virtual void v117(const CStubField &);
    virtual void v118();
    virtual void v119(const CStubField &);
    virtual void v120(const CStubField &);
    virtual void v121();
    virtual void v122(const CStubField &, const CStubField &);
    virtual void v123(const CStubField &);
    virtual void v124(const CStubField &, const CStubField &, const CStubField &);
    virtual void v125(const CStubField &);
    virtual void v126(const CStubField &);
    virtual void v127(const CStubField &, const CStubField &);
    virtual void v128(const CStubField &);
    virtual void v129();
    virtual void v130(const CStubField &);
    virtual void v131();
    virtual void v132(const CStubField &);
    virtual void v133(const CStubField &, const CStubField &);
    virtual void v134(const CStubField &);
    virtual void v135();
    virtual void v136(const CStubField &, const CStubField &);
    virtual void v137();
    virtual void v138(const CStubField &, const CStubField &, const CStubField &);
    virtual void v139(const CStubField &, const CStubField &);
    virtual void v140(const CStubField &);
    virtual void v141(const CStubField &, const CStubField &);
    virtual void v142(const CStubField &, const CStubField &, const CStubField &);
    virtual void v143();
    virtual void v144(const CStubField &);
    virtual void v145(const CStubField &, const CStubField &);
    virtual void v146(const CStubField &, const CStubField &);
    virtual void v147(const CStubField &);
    virtual void v148(const CStubField &);
    virtual void v149(const CStubField &);
    virtual void v150(const CStubField &);
    virtual void v151(const CStubField &);
    virtual void v152(const CStubField &, const CStubField &);
    virtual void v153(const CStubField &);
    int check08709334(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08709334");
    void handle(const CStubRequest &msg) __asm__("FUN_08709394");
    char m_4[96];
    int m_busy;
};

void S08709394::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 20:
            v63();
            break;
        case 18:
            v64(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 19:
            v65(msg.m_data.at(8));
            break;
        case 58:
            v121();
            break;
        case 82:
            v145(msg.m_data.at(1364), msg.m_data.at(1368));
            break;
        case 27:
            if (check08709334(client, 0x80000003, msg.m_52))
                v69(msg.m_data.at(24), msg.m_data.at(128));
            break;
        case 29:
            if (check08709334(client, 0x80000003, msg.m_52))
                v71(msg.m_data.at(132));
            break;
        case 28:
            if (check08709334(client, 0x80000003, msg.m_52))
                v70();
            break;
        case 30:
            if (check08709334(client, 0x80000004, msg.m_52))
                v72(msg.m_data.at(136));
            break;
        case 31:
            if (check08709334(client, 0x80000003, msg.m_52))
                v73(msg.m_data.at(132), msg.m_data.at(24), msg.m_data.at(128));
            break;
        case 26:
            if (check08709334(client, 0x80000003, msg.m_52))
                v74(msg.m_data.at(140), msg.m_data.at(128));
            break;
        case 4:
            if (check08709334(client, 0x80000003, msg.m_52))
                v76(msg.m_data.at(280));
            break;
        case 5:
            if (check08709334(client, 0x80000003, msg.m_52))
                v75();
            break;
        case 1:
            if (check08709334(client, 0x80000000, msg.m_52))
                v77(msg.m_data.at(280));
            break;
        case 25:
            if (check08709334(client, 0x80000003, msg.m_52))
                v78(msg.m_data.at(280), msg.m_data.at(140), msg.m_data.at(128));
            break;
        case 87:
            v150(msg.m_data.at(1380));
            break;
        case 88:
            v151(msg.m_data.at(1380));
            break;
        case 86:
            v149(msg.m_data.at(1380));
            break;
        case 63:
            v126(msg.m_data.at(1316));
            break;
        case 16:
            v66(msg.m_data.at(12));
            break;
        case 49:
            v68(msg.m_data.at(20));
            break;
        case 24:
            v67(msg.m_data.at(16));
            break;
        case 37:
            if (check08709334(client, 0x80000008, msg.m_52))
                v103(msg.m_data.at(676));
            break;
        case 83:
            v146(msg.m_data.at(1364), msg.m_data.at(1368));
            break;
        case 85:
            v148(msg.m_data.at(1376));
            break;
        case 33:
            v98();
            break;
        case 53:
            v116(msg.m_data.at(676));
            break;
        case 21:
            if (check08709334(client, 0x80000002, msg.m_52))
                v79();
            break;
        case 22:
            if (check08709334(client, 0x80000001, msg.m_52))
                v80(msg.m_data.at(284));
            break;
        case 7:
            if (check08709334(client, 0x80000001, msg.m_52))
                v81(msg.m_data.at(300));
            break;
        case 23:
            if (check08709334(client, 0x80000001, msg.m_52))
                v90(msg.m_data.at(428), msg.m_data.at(432), msg.m_data.at(436), msg.m_data.at(440), msg.m_data.at(444));
            break;
        case 8:
            if (check08709334(client, 0x80000001, msg.m_52))
                v91(msg.m_data.at(448), msg.m_data.at(436), msg.m_data.at(440), msg.m_data.at(444));
            break;
        case 61:
            v124(msg.m_data.at(968), msg.m_data.at(972), msg.m_data.at(1308));
            break;
        case 9:
            if (check08709334(client, 0x80000001, msg.m_52))
                v82(msg.m_data.at(404));
            break;
        case 11:
            if (check08709334(client, 0x80000001, msg.m_52))
                v83();
            break;
        case 13:
            if (check08709334(client, 0x80000001, msg.m_52))
                v84();
            break;
        case 17:
            if (check08709334(client, 0x80000001, msg.m_52))
                v85(msg.m_data.at(408), msg.m_data.at(412));
            break;
        case 10:
            if (check08709334(client, 0x80000001, msg.m_52))
                v86();
            break;
        case 15:
            if (check08709334(client, 0x80000001, msg.m_52))
                v87(msg.m_data.at(416));
            break;
        case 14:
            if (check08709334(client, 0x80000001, msg.m_52))
                v88(msg.m_data.at(420), msg.m_data.at(424));
            break;
        case 12:
            if (check08709334(client, 0x80000001, msg.m_52))
                v89();
            break;
        case 36:
            if (check08709334(client, 0x80000008, msg.m_52))
                v101(msg.m_data.at(416));
            break;
        case 43:
            if (check08709334(client, 0x80000001, msg.m_52))
                v102(msg.m_data.at(416));
            break;
        case 34:
            v99(msg.m_data.at(564));
            break;
        case 56:
            v119(msg.m_data.at(876));
            break;
        case 84:
            v147(msg.m_data.at(1372));
            break;
        case 35:
            if (check08709334(client, 0x80000001, msg.m_52))
                v100(msg.m_data.at(448), msg.m_data.at(668), msg.m_data.at(672));
            break;
        case 59:
            v122(msg.m_data.at(140), msg.m_data.at(960));
            break;
        case 48:
            v115();
            break;
        case 47:
            v114(msg.m_data.at(672));
            break;
        case 6:
            v96();
            break;
        case 2:
            v92(msg.m_data.at(452));
            break;
        case 46:
            v97(msg.m_data.at(460));
            break;
        case 62:
            if (check08709334(client, 0x80000023, msg.m_52))
                v125(msg.m_data.at(1312));
            break;
        case 32:
            v93(msg.m_data.at(452));
            break;
        case 60:
            v123(msg.m_data.at(964));
            break;
        case 3:
            v94(msg.m_data.at(140));
            break;
        case 0:
            v95();
            break;
        case 54:
            v117(msg.m_data.at(140));
            break;
        case 75:
            v138(msg.m_data.at(1352), msg.m_data.at(140), msg.m_data.at(1344));
            break;
        case 76:
            v139(msg.m_data.at(1352), msg.m_data.at(1356));
            break;
        case 77:
            v140(msg.m_data.at(1352));
            break;
        case 78:
            v141(msg.m_data.at(1352), msg.m_data.at(1356));
            break;
        case 79:
            v142(msg.m_data.at(1352), msg.m_data.at(280), msg.m_data.at(1344));
            break;
        case 44:
            v112(msg.m_data.at(868), msg.m_data.at(872));
            break;
        case 65:
            v128(msg.m_data.at(1324));
            break;
        case 57:
            v120(msg.m_data.at(880));
            break;
        case 45:
            v113();
            break;
        case 66:
            v129();
            break;
        case 90:
            v153(msg.m_data.at(816));
            break;
        case 38:
            if (check08709334(client, 0x80000009, msg.m_52))
                v104(msg.m_data.at(780), msg.m_data.at(784), msg.m_data.at(800), msg.m_data.at(804), msg.m_data.at(808));
            break;
        case 39:
            v105(msg.m_data.at(812), msg.m_data.at(816), msg.m_data.at(820), msg.m_data.at(824), msg.m_data.at(804));
            break;
        case 40:
            if (check08709334(client, 0x8000000a, msg.m_52))
                v106(msg.m_data.at(816), msg.m_data.at(828));
            break;
        case 41:
            if (check08709334(client, 0x8000000b, msg.m_52))
                v107();
            break;
        case 42:
            if (check08709334(client, 0x8000000b, msg.m_52))
                v108();
            break;
        case 80:
            v143();
            break;
        case 55:
            v118();
            break;
        case 64:
            v127(msg.m_data.at(832), msg.m_data.at(1320));
            break;
        case 89:
            v152(msg.m_data.at(816), msg.m_data.at(804));
            break;
        case 51:
            if (check08709334(client, 0x8000000f, msg.m_52))
                v110(msg.m_data.at(836), msg.m_data.at(840), msg.m_data.at(844), msg.m_data.at(848), msg.m_data.at(852));
            break;
        case 52:
            if (check08709334(client, 0x80000010, msg.m_52))
                v111(msg.m_data.at(856), msg.m_data.at(860), msg.m_data.at(864));
            break;
        case 50:
            if (check08709334(client, 0x8000000e, msg.m_52))
                v109(msg.m_data.at(832));
            break;
        case 81:
            v144(msg.m_data.at(1360));
            break;
        case 72:
            v135();
            break;
        case 71:
            v134(msg.m_data.at(1348));
            break;
        case 70:
            v133(msg.m_data.at(1348), msg.m_data.at(1344));
            break;
        case 74:
            v137();
            break;
        case 73:
            v136(msg.m_data.at(1348), msg.m_data.at(452));
            break;
        case 67:
            v130(msg.m_data.at(1340));
            break;
        case 68:
            v131();
            break;
        case 69:
            v132(msg.m_data.at(1344));
            break;
        }
        m_busy = 0;
    }
}

class S0871fa80 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &);
    virtual void v20();
    int check0871fa20(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0871fa20");
    void handle(const CStubRequest &msg) __asm__("FUN_0871fa80");
    char m_4[96];
    int m_busy;
};

void S0871fa80::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 8:
            if (check0871fa20(client, 0x80000007, msg.m_52))
                v16();
            break;
        case 11:
            if (check0871fa20(client, 0x80000000, msg.m_52))
                v6();
            break;
        case 14:
            if (check0871fa20(client, 0x8000000a, msg.m_52))
                v10();
            break;
        case 13:
            if (check0871fa20(client, 0x80000009, msg.m_52))
                v19(msg.at(64));
            break;
        case 9:
            if (check0871fa20(client, 0x80000008, msg.m_52))
                v18();
            break;
        case 15:
            if (check0871fa20(client, 0x8000000b, msg.m_52))
                v20();
            break;
        case 2:
            if (check0871fa20(client, 0x80000002, msg.m_52))
                v9();
            break;
        case 1:
            if (check0871fa20(client, 0x80000001, msg.m_52))
                v8();
            break;
        case 7:
            if (check0871fa20(client, 0x80000006, msg.m_52))
                v15();
            break;
        case 6:
            if (check0871fa20(client, 0x80000005, msg.m_52))
                v14();
            break;
        case 4:
            if (check0871fa20(client, 0x80000003, msg.m_52))
                v12();
            break;
        case 5:
            if (check0871fa20(client, 0x80000004, msg.m_52))
                v13();
            break;
        case 10:
            v5(msg.at(56));
            break;
        case 0:
            v7(msg.at(60));
            break;
        case 3:
            v11(msg.at(61));
            break;
        case 12:
            if (check0871fa20(client, 0x80000007, msg.m_52))
                v17(msg.at(62));
            break;
        }
        m_busy = 0;
    }
}

class S08723190 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7();
    virtual void v8();
    virtual void v9(const CStubField &);
    int check08723130(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08723130");
    void handle(const CStubRequest &msg) __asm__("FUN_08723190");
    char m_4[96];
    int m_busy;
};

void S08723190::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            if (check08723130(client, 0x80000002, msg.m_52))
                v7();
            break;
        case 1:
            if (check08723130(client, 0x80000000, msg.m_52))
                v4();
            break;
        case 5:
            if (check08723130(client, 0x80000004, msg.m_52))
                v9(msg.at(62));
            break;
        case 4:
            if (check08723130(client, 0x80000003, msg.m_52))
                v8();
            break;
        case 2:
            v6(msg.at(60));
            break;
        case 0:
            if (check08723130(client, 0x80000001, msg.m_52))
                v5(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S087293bc {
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
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19();
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24();
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38();
    virtual void v39(const CStubField &, const CStubField &, const CStubField &);
    virtual void v40(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v41();
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &, const CStubField &, const CStubField &);
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48(const CStubField &);
    int check0872935c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0872935c");
    void handle(const CStubRequest &msg) __asm__("FUN_087293bc");
    char m_4[96];
    int m_busy;
};

void S087293bc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 28:
            if (check0872935c(client, 0x8000000f, msg.m_52))
                v45();
            break;
        case 29:
            if (check0872935c(client, 0x80000010, msg.m_52))
                v46();
            break;
        case 9:
            v31();
            break;
        case 15:
            if (check0872935c(client, 0x80000007, msg.m_52))
                v28();
            break;
        case 16:
            if (check0872935c(client, 0x80000008, msg.m_52))
                v44();
            break;
        case 23:
            if (check0872935c(client, 0x8000000b, msg.m_52))
                v40(msg.m_data.at(68), msg.m_data.at(72), msg.m_data.at(88), msg.m_data.at(92));
            break;
        case 27:
            if (check0872935c(client, 0x8000000e, msg.m_52))
                v42(msg.m_data.at(96));
            break;
        case 22:
            v30();
            break;
        case 26:
            if (check0872935c(client, 0x8000000d, msg.m_52))
                v43(msg.m_data.at(44), msg.m_data.at(48), msg.m_data.at(52));
            break;
        case 21:
            if (check0872935c(client, 0x8000000a, msg.m_52))
                v39(msg.m_data.at(44), msg.m_data.at(48), msg.m_data.at(52));
            break;
        case 20:
            v32();
            break;
        case 30:
            if (check0872935c(client, 0x80000011, msg.m_52))
                v47();
            break;
        case 7:
            if (check0872935c(client, 0x80000004, msg.m_52))
                v27();
            break;
        case 1:
            if (check0872935c(client, 0x80000000, msg.m_52))
                v19();
            break;
        case 25:
            if (check0872935c(client, 0x8000000c, msg.m_52))
                v41();
            break;
        case 4:
            v24();
            break;
        case 31:
            if (check0872935c(client, 0x80000012, msg.m_52))
                v48(msg.m_data.at(16));
            break;
        case 0:
            v18(msg.m_data.at(4));
            break;
        case 17:
            v25(msg.m_data.at(24));
            break;
        case 2:
            if (check0872935c(client, 0x80000001, msg.m_52))
                v22(msg.m_data.at(16));
            break;
        case 3:
            if (check0872935c(client, 0x80000002, msg.m_52))
                v23(msg.m_data.at(20));
            break;
        case 5:
            if (check0872935c(client, 0x80000003, msg.m_52))
                v26(msg.m_data.at(28));
            break;
        case 24:
            v17(msg.m_data.at(0));
            break;
        case 8:
            v29();
            break;
        case 14:
            v36(msg.m_data.at(40));
            break;
        case 12:
            v34(msg.m_data.at(12));
            break;
        case 11:
            v33(msg.m_data.at(32));
            break;
        case 13:
            v35(msg.m_data.at(36));
            break;
        case 19:
            v37(msg.m_data.at(12));
            break;
        case 6:
            if (check0872935c(client, 0x80000009, msg.m_52))
                v20(msg.m_data.at(8));
            break;
        case 10:
            v21(msg.m_data.at(12));
            break;
        case 18:
            v38();
            break;
        }
        m_busy = 0;
    }
}

class S0872e5d0 {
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
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14();
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17();
    void handle(const CStubRequest &msg) __asm__("FUN_0872e5d0");
    char m_4[96];
    int m_busy;
};

void S0872e5d0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v15(msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 6:
            v17();
            break;
        case 2:
            v13(msg.m_data.at(8));
            break;
        case 0:
            v11(msg.m_data.at(0));
            break;
        case 5:
            v16(msg.m_data.at(72));
            break;
        case 1:
            v12(msg.m_data.at(4));
            break;
        case 3:
            v14();
            break;
        }
        m_busy = 0;
    }
}

class S0876a570 {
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
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33();
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0876a570");
    char m_4[96];
    int m_busy;
};

void S0876a570::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 13:
            v33();
            break;
        case 11:
            v30();
            break;
        case 2:
            v21(msg.at(60));
            break;
        case 26:
            v46(msg.at(116));
            break;
        case 19:
            v39();
            break;
        case 1:
            v20(msg.at(56));
            break;
        case 5:
            v24();
            break;
        case 10:
            v29();
            break;
        case 4:
            v23();
            break;
        case 3:
            v22();
            break;
        case 9:
            v28();
            break;
        case 22:
            v42(msg.at(104));
            break;
        case 8:
            v27(msg.at(72));
            break;
        case 24:
            v43(msg.at(108));
            break;
        case 21:
            v41(msg.at(100));
            break;
        case 15:
            v36(msg.at(92));
            break;
        case 20:
            v40(msg.at(96));
            break;
        case 7:
            v26(msg.at(68));
            break;
        case 0:
            v31(msg.at(76));
            break;
        case 17:
            v35(msg.at(88));
            break;
        case 12:
            v32(msg.at(80));
            break;
        case 23:
            v44(msg.at(112));
            break;
        case 6:
            v25(msg.at(64));
            break;
        case 25:
            v45(msg.at(108));
            break;
        case 14:
            v34(msg.at(84));
            break;
        case 16:
            v37();
            break;
        case 18:
            v38();
            break;
        }
        m_busy = 0;
    }
}

class S08968e68 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &);
    int check08968e08(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08968e08");
    void handle(const CStubRequest &msg) __asm__("FUN_08968e68");
    char m_4[96];
    int m_busy;
};

void S08968e68::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            if (check08968e08(client, 0x80000004, msg.m_52))
                v8(msg.at(64));
            break;
        case 0:
            if (check08968e08(client, 0x80000000, msg.m_52))
                v5(msg.at(56));
            break;
        case 1:
            if (check08968e08(client, 0x80000001, msg.m_52))
                v6(msg.at(60));
            break;
        case 2:
            if (check08968e08(client, 0x80000002, msg.m_52))
                v7(msg.at(60), msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S089c2128 {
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
    virtual void v10();
    int check089c20c8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_089c20c8");
    void handle(const CStubRequest &msg) __asm__("FUN_089c2128");
    char m_4[96];
    int m_busy;
};

void S089c2128::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check089c20c8(client, 0x80000000, msg.m_52))
                v8(msg.at(56));
            break;
        case 2:
            if (check089c20c8(client, 0x80000003, msg.m_52))
                v10();
            break;
        case 1:
            if (check089c20c8(client, 0x80000002, msg.m_52))
                v9(msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S089cb008 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7();
    int check089cafa8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_089cafa8");
    void handle(const CStubRequest &msg) __asm__("FUN_089cb008");
    char m_4[96];
    int m_busy;
};

void S089cb008::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check089cafa8(client, 0x80000002, msg.m_52))
                v7();
            break;
        case 1:
            if (check089cafa8(client, 0x80000001, msg.m_52))
                v6(msg.at(60));
            break;
        case 0:
            if (check089cafa8(client, 0x80000000, msg.m_52))
                v5(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S089edda4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7();
    int check089edd44(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_089edd44");
    void handle(const CStubRequest &msg) __asm__("FUN_089edda4");
    char m_4[96];
    int m_busy;
};

void S089edda4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check089edd44(client, 0x80000000, msg.m_52))
                v5(msg.at(56));
            break;
        case 2:
            if (check089edd44(client, 0x80000002, msg.m_52))
                v7();
            break;
        case 1:
            if (check089edd44(client, 0x80000001, msg.m_52))
                v6(msg.at(60), msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S08c56854 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7();
    virtual void v8(const CStubField &, const CStubField &);
    int check08c567f4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08c567f4");
    void handle(const CStubRequest &msg) __asm__("FUN_08c56854");
    char m_4[96];
    int m_busy;
};

void S08c56854::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check08c567f4(client, 0x80000002, msg.m_52))
                v8(msg.at(60), msg.at(64));
            break;
        case 0:
            if (check08c567f4(client, 0x80000000, msg.m_52))
                v6(msg.at(56));
            break;
        case 1:
            if (check08c567f4(client, 0x80000001, msg.m_52))
                v7();
            break;
        }
        m_busy = 0;
    }
}

class S08d23c4c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10();
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &, const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    int check08d23bec(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08d23bec");
    void handle(const CStubRequest &msg) __asm__("FUN_08d23c4c");
    char m_4[96];
    int m_busy;
};

void S08d23c4c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 14:
            v21(msg.m_data.at(80));
            break;
        case 3:
            v11(msg.m_data.at(12));
            break;
        case 1:
            v9(msg.m_data.at(4), msg.m_data.at(8));
            break;
        case 4:
            v12(msg.m_data.at(16));
            break;
        case 6:
            v14(msg.m_data.at(28));
            break;
        case 11:
            v19(msg.m_data.at(56));
            break;
        case 10:
            v18(msg.m_data.at(52));
            break;
        case 5:
            v13(msg.m_data.at(20), msg.m_data.at(24));
            break;
        case 7:
            v15(msg.m_data.at(32), msg.m_data.at(36));
            break;
        case 15:
            v22(msg.m_data.at(84));
            break;
        case 8:
            v16(msg.m_data.at(40));
            break;
        case 12:
            v20(msg.m_data.at(60), msg.m_data.at(64), msg.m_data.at(68), msg.m_data.at(72), msg.m_data.at(76));
            break;
        case 9:
            v17(msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 2:
            v10();
            break;
        case 0:
            v8(msg.m_data.at(0));
            break;
        case 13:
            if (check08d23bec(client, 0x80000000, msg.m_52))
                v7(msg.m_data.at(0));
            break;
        }
        m_busy = 0;
    }
}

class S08d28288 {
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
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24();
    virtual void v25(const CStubField &);
    virtual void v26();
    virtual void v27();
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31();
    virtual void v32();
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v35();
    virtual void v36();
    virtual void v37(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v38(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v39();
    virtual void v40(const CStubField &, const CStubField &);
    virtual void v41(const CStubField &, const CStubField &);
    virtual void v42();
    virtual void v43(const CStubField &, const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &, const CStubField &);
    virtual void v46(const CStubField &);
    virtual void v47(const CStubField &);
    virtual void v48(const CStubField &);
    virtual void v49();
    virtual void v50(const CStubField &, const CStubField &);
    virtual void v51(const CStubField &, const CStubField &, const CStubField &);
    virtual void v52(const CStubField &);
    virtual void v53(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v54(const CStubField &, const CStubField &, const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v57(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v58(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v59(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v60(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v61();
    virtual void v62(const CStubField &);
    virtual void v63(const CStubField &);
    virtual void v64(const CStubField &);
    virtual void v65(const CStubField &, const CStubField &);
    virtual void v66(const CStubField &);
    virtual void v67(const CStubField &, const CStubField &);
    virtual void v68();
    virtual void v69(const CStubField &);
    virtual void v70(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v71(const CStubField &, const CStubField &, const CStubField &);
    virtual void v72(const CStubField &);
    virtual void v73(const CStubField &);
    virtual void v74(const CStubField &);
    virtual void v75();
    virtual void v76(const CStubField &, const CStubField &);
    virtual void v77(const CStubField &);
    virtual void v78(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v79(const CStubField &);
    virtual void v80(const CStubField &);
    virtual void v81(const CStubField &);
    virtual void v82(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v83(const CStubField &, const CStubField &);
    virtual void v84(const CStubField &);
    virtual void v85(const CStubField &);
    virtual void v86();
    virtual void v87(const CStubField &, const CStubField &);
    virtual void v88(const CStubField &, const CStubField &);
    virtual void v89();
    virtual void v90();
    virtual void v91(const CStubField &);
    int check08d28228(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08d28228");
    void handle(const CStubRequest &msg) __asm__("FUN_08d28288");
    char m_4[96];
    int m_busy;
};

void S08d28288::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 50:
            if (check08d28228(client, 0x80000008, msg.m_52))
                v68();
            break;
        case 31:
            if (check08d28228(client, 0x80000005, msg.m_52))
                v49();
            break;
        case 67:
            v85(msg.m_data.at(1036));
            break;
        case 13:
            if (check08d28228(client, 0x80000000, msg.m_52))
                v31();
            break;
        case 19:
            if (check08d28228(client, 0x80000002, msg.m_52))
                v36();
            break;
        case 20:
            if (check08d28228(client, 0x80000003, msg.m_52))
                v39();
            break;
        case 57:
            v75();
            break;
        case 41:
            v59(msg.m_data.at(536), msg.m_data.at(648), msg.m_data.at(652), msg.m_data.at(656));
            break;
        case 21:
            v37(msg.m_data.at(148), msg.m_data.at(164), msg.m_data.at(168), msg.m_data.at(170), msg.m_data.at(122), msg.m_data.at(128), msg.m_data.at(136));
            break;
        case 18:
            v38(msg.m_data.at(172), msg.m_data.at(164), msg.m_data.at(168), msg.m_data.at(170), msg.m_data.at(122), msg.m_data.at(128), msg.m_data.at(136));
            break;
        case 53:
            if (check08d28228(client, 0x80000004, msg.m_52))
                v71(msg.m_data.at(756), msg.m_data.at(748), msg.m_data.at(752));
            break;
        case 52:
            if (check08d28228(client, 0x80000001, msg.m_52))
                v70(msg.m_data.at(380), msg.m_data.at(384), msg.m_data.at(744), msg.m_data.at(748), msg.m_data.at(752));
            break;
        case 65:
            v83(msg.m_data.at(1000), msg.m_data.at(1032));
            break;
        case 64:
            v82(msg.m_data.at(380), msg.m_data.at(384), msg.m_data.at(992), msg.m_data.at(996));
            break;
        case 8:
            v26();
            break;
        case 71:
            v89();
            break;
        case 38:
            v56(msg.m_data.at(380), msg.m_data.at(384), msg.m_data.at(388), msg.m_data.at(392), msg.m_data.at(396));
            break;
        case 60:
            v78(msg.m_data.at(840), msg.m_data.at(844), msg.m_data.at(848), msg.m_data.at(856), msg.m_data.at(860), msg.m_data.at(864), msg.m_data.at(868), msg.m_data.at(872));
            break;
        case 9:
            v27();
            break;
        case 72:
            v90();
            break;
        case 32:
            v50(msg.m_data.at(292), msg.m_data.at(296));
            break;
        case 55:
            v73(msg.m_data.at(776));
            break;
        case 49:
            v67(msg.m_data.at(736), msg.m_data.at(716));
            break;
        case 12:
            v30(msg.m_data.at(96));
            break;
        case 29:
            v47(msg.m_data.at(264));
            break;
        case 27:
            v45(msg.m_data.at(240), msg.m_data.at(242));
            break;
        case 66:
            v84(msg.m_data.at(236));
            break;
        case 34:
            v52(msg.m_data.at(312));
            break;
        case 59:
            v77(msg.m_data.at(832));
            break;
        case 0:
            v18(msg.m_data.at(0));
            break;
        case 3:
            v21(msg.m_data.at(12));
            break;
        case 61:
            if (check08d28228(client, 0x8000000a, msg.m_52))
                v79(msg.m_data.at(12));
            break;
        case 35:
            v53(msg.m_data.at(328), msg.m_data.at(344), msg.m_data.at(204), msg.m_data.at(360));
            break;
        case 30:
            v48(msg.m_data.at(288));
            break;
        case 54:
            v72(msg.m_data.at(772));
            break;
        case 36:
            v54(msg.m_data.at(364), msg.m_data.at(368), msg.m_data.at(372));
            break;
        case 4:
            v22(msg.m_data.at(44));
            break;
        case 47:
            v65(msg.m_data.at(696), msg.m_data.at(716));
            break;
        case 28:
            v46(msg.m_data.at(244));
            break;
        case 7:
            v25(msg.m_data.at(60));
            break;
        case 73:
            v91(msg.m_data.at(716));
            break;
        case 37:
            v55(msg.m_data.at(376));
            break;
        case 2:
            v20(msg.m_data.at(8));
            break;
        case 39:
            v57(msg.m_data.at(400), msg.m_data.at(524), msg.m_data.at(528), msg.m_data.at(532));
            break;
        case 11:
            v29(msg.m_data.at(80));
            break;
        case 46:
            if (check08d28228(client, 0x80000007, msg.m_52))
                v64(msg.m_data.at(80));
            break;
        case 51:
            v69(msg.m_data.at(740));
            break;
        case 22:
            v40(msg.m_data.at(188), msg.m_data.at(204));
            break;
        case 70:
            v88(msg.m_data.at(696), msg.m_data.at(716));
            break;
        case 63:
            v81(msg.m_data.at(948));
            break;
        case 26:
            v44(msg.m_data.at(236));
            break;
        case 44:
            v62(msg.m_data.at(664));
            break;
        case 15:
            v33(msg.m_data.at(100));
            break;
        case 58:
            v76(msg.m_data.at(816), msg.m_data.at(824));
            break;
        case 10:
            v28(msg.m_data.at(76));
            break;
        case 45:
            if (check08d28228(client, 0x80000006, msg.m_52))
                v63(msg.m_data.at(76));
            break;
        case 48:
            v66(msg.m_data.at(720));
            break;
        case 1:
            v19(msg.m_data.at(4));
            break;
        case 23:
            v41(msg.m_data.at(208), msg.m_data.at(56));
            break;
        case 5:
            v23(msg.m_data.at(48), msg.m_data.at(56));
            break;
        case 69:
            v87(msg.m_data.at(1040), msg.m_data.at(1044));
            break;
        case 42:
            v60(msg.m_data.at(536), msg.m_data.at(648), msg.m_data.at(660), msg.m_data.at(656));
            break;
        case 16:
            v34(msg.m_data.at(120), msg.m_data.at(122), msg.m_data.at(124), msg.m_data.at(128), msg.m_data.at(136), msg.m_data.at(144));
            break;
        case 24:
            v42();
            break;
        case 6:
            v24();
            break;
        case 43:
            v61();
            break;
        case 17:
            v35();
            break;
        case 25:
            v43(msg.m_data.at(212), msg.m_data.at(216));
            break;
        case 33:
            v51(msg.m_data.at(300), msg.m_data.at(304), msg.m_data.at(308));
            break;
        case 14:
            v32();
            break;
        case 68:
            if (check08d28228(client, 0x8000000c, msg.m_52))
                v86();
            break;
        case 56:
            if (check08d28228(client, 0x80000009, msg.m_52))
                v74(msg.m_data.at(808));
            break;
        case 62:
            if (check08d28228(client, 0x8000000b, msg.m_52))
                v80(msg.m_data.at(876));
            break;
        case 40:
            v58(msg.m_data.at(400), msg.m_data.at(524), msg.m_data.at(528), msg.m_data.at(532));
            break;
        }
        m_busy = 0;
    }
}

class S08d5a8b0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10();
    virtual void v11();
    int check08d5a850(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08d5a850");
    void handle(const CStubRequest &msg) __asm__("FUN_08d5a8b0");
    char m_4[96];
    int m_busy;
};

void S08d5a8b0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 6:
            if (check08d5a850(client, 0x80000003, msg.m_52))
                v10();
            break;
        case 4:
            v8(msg.at(72));
            break;
        case 1:
            v5(msg.at(72));
            break;
        case 0:
            if (check08d5a850(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 2:
            v6(msg.at(72), msg.at(76));
            break;
        case 5:
            if (check08d5a850(client, 0x80000002, msg.m_52))
                v9(msg.at(72), msg.at(92));
            break;
        case 7:
            if (check08d5a850(client, 0x80000004, msg.m_52))
                v11();
            break;
        case 3:
            if (check08d5a850(client, 0x80000001, msg.m_52))
                v7(msg.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S08d5e4f4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    int check08d5e494(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08d5e494");
    void handle(const CStubRequest &msg) __asm__("FUN_08d5e4f4");
    char m_4[96];
    int m_busy;
};

void S08d5e4f4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check08d5e494(client, 0x80000001, msg.m_52))
                v4(msg.m_data.at(0));
            break;
        case 4:
            v8(msg.m_data.at(216));
            break;
        case 3:
            v7(msg.m_data.at(212));
            break;
        case 2:
            v6();
            break;
        case 1:
            if (check08d5e494(client, 0x80000002, msg.m_52))
                v5(msg.m_data.at(4), msg.m_data.at(200), msg.m_data.at(204), msg.m_data.at(208));
            break;
        }
        m_busy = 0;
    }
}

class S08dcd638 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    int check08dcd5d8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08dcd5d8");
    void handle(const CStubRequest &msg) __asm__("FUN_08dcd638");
    char m_4[96];
    int m_busy;
};

void S08dcd638::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v6(msg.at(88));
            break;
        case 1:
            v5(msg.at(88), msg.at(92));
            break;
        case 0:
            if (check08dcd5d8(client, 0x80000004, msg.m_52))
                v4(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S08dce734 {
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
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11();
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15();
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25();
    virtual void v26(const CStubField &, const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v29();
    virtual void v30(const CStubField &, const CStubField &, const CStubField &);
    virtual void v31(const CStubField &, const CStubField &);
    virtual void v32(const CStubField &, const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34();
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    int check08dce6d4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08dce6d4");
    void handle(const CStubRequest &msg) __asm__("FUN_08dce734");
    char m_4[96];
    int m_busy;
};

void S08dce734::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 22:
            if (check08dce6d4(client, 0x8000000a, msg.m_52))
                v34();
            break;
        case 20:
            v32(msg.m_data.at(136), msg.m_data.at(156));
            break;
        case 21:
            v31(msg.m_data.at(148), msg.m_data.at(152));
            break;
        case 25:
            v35(msg.m_data.at(164));
            break;
        case 23:
            v33(msg.m_data.at(160));
            break;
        case 26:
            if (check08dce6d4(client, 0x8000000b, msg.m_52))
                v36(msg.m_data.at(44));
            break;
        case 18:
            if (check08dce6d4(client, 0x80000008, msg.m_52))
                v11();
            break;
        case 9:
            if (check08dce6d4(client, 0x80000005, msg.m_52))
                v19(msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 17:
            if (check08dce6d4(client, 0x80000005, msg.m_52))
                v20(msg.m_data.at(68));
            break;
        case 13:
            if (check08dce6d4(client, 0x80000003, msg.m_52))
                v25();
            break;
        case 14:
            if (check08dce6d4(client, 0x80000007, msg.m_52))
                v10(msg.m_data.at(0), msg.m_data.at(32));
            break;
        case 5:
            if (check08dce6d4(client, 0x80000002, msg.m_52))
                v26(msg.m_data.at(64), msg.m_data.at(76));
            break;
        case 8:
            if (check08dce6d4(client, 0x80000004, msg.m_52))
                v29();
            break;
        case 3:
            if (check08dce6d4(client, 0x80000009, msg.m_52))
                v21(msg.m_data.at(72), msg.m_data.at(64), msg.m_data.at(68), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84));
            break;
        case 7:
            if (check08dce6d4(client, 0x80000001, msg.m_52))
                v28(msg.m_data.at(112), msg.m_data.at(116), msg.m_data.at(132), msg.m_data.at(80), msg.m_data.at(96));
            break;
        case 6:
            if (check08dce6d4(client, 0x80000000, msg.m_52))
                v27(msg.m_data.at(108));
            break;
        case 15:
            if (check08dce6d4(client, 0x80000009, msg.m_52))
                v22(msg.m_data.at(68), msg.m_data.at(76), msg.m_data.at(80));
            break;
        case 2:
            v18(msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 4:
            if (check08dce6d4(client, 0x80000003, msg.m_52))
                v23(msg.m_data.at(64), msg.m_data.at(88), msg.m_data.at(92), msg.m_data.at(80), msg.m_data.at(96), msg.m_data.at(100));
            break;
        case 16:
            if (check08dce6d4(client, 0x80000003, msg.m_52))
                v24(msg.m_data.at(104));
            break;
        case 11:
            v16(msg.m_data.at(48));
            break;
        case 19:
            v12(msg.m_data.at(36));
            break;
        case 10:
            if (check08dce6d4(client, 0x80000006, msg.m_52))
                v30(msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(144));
            break;
        case 12:
            v17(msg.m_data.at(52));
            break;
        case 24:
            v13(msg.m_data.at(40));
            break;
        case 0:
            v14(msg.m_data.at(44));
            break;
        case 1:
            v15();
            break;
        }
        m_busy = 0;
    }
}

class S08de72a8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9();
    int check08de7248(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08de7248");
    void handle(const CStubRequest &msg) __asm__("FUN_08de72a8");
    char m_4[96];
    int m_busy;
};

void S08de72a8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check08de7248(client, 0x80000002, msg.m_52))
                v8(msg.at(108), msg.at(109));
            break;
        case 3:
            if (check08de7248(client, 0x80000003, msg.m_52))
                v9();
            break;
        case 1:
            if (check08de7248(client, 0x80000001, msg.m_52))
                v7(msg.at(56));
            break;
        case 0:
            if (check08de7248(client, 0x80000000, msg.m_52))
                v6(msg.at(56), msg.at(60), msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S08de9910 {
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
    virtual void v10(const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    int check08de98b0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08de98b0");
    void handle(const CStubRequest &msg) __asm__("FUN_08de9910");
    char m_4[96];
    int m_busy;
};

void S08de9910::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check08de98b0(client, 0x80000000, msg.m_52))
                v9(msg.at(56), msg.at(60));
            break;
        case 1:
            v10(msg.at(64), msg.at(66), msg.at(68));
            break;
        case 2:
            v11(msg.at(92), msg.at(96));
            break;
        }
        m_busy = 0;
    }
}

class S08debc70 {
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
    virtual void v14(const CStubField &);
    virtual void v15();
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18();
    int check08debc10(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08debc10");
    void handle(const CStubRequest &msg) __asm__("FUN_08debc70");
    char m_4[96];
    int m_busy;
};

void S08debc70::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            if (check08debc10(client, 0x80000000, msg.m_52))
                v18();
            break;
        case 1:
            v15();
            break;
        case 2:
            v16(msg.at(60));
            break;
        case 3:
            v17(msg.at(64));
            break;
        case 0:
            v14(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S08df2140 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    int check08df20e0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08df20e0");
    void handle(const CStubRequest &msg) __asm__("FUN_08df2140");
    char m_4[96];
    int m_busy;
};

void S08df2140::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check08df20e0(client, 0x80000002, msg.m_52))
                v6();
            break;
        case 1:
            if (check08df20e0(client, 0x80000001, msg.m_52))
                v5();
            break;
        case 0:
            if (check08df20e0(client, 0x80000000, msg.m_52))
                v4();
            break;
        }
        m_busy = 0;
    }
}

class S08e44ca8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    void handle(const CStubRequest &msg) __asm__("FUN_08e44ca8");
    char m_4[96];
    int m_busy;
};

void S08e44ca8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v6();
            break;
        case 2:
            v7();
            break;
        case 0:
            v5();
            break;
        }
        m_busy = 0;
    }
}

class S08e4b234 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e4b234");
    char m_4[96];
    int m_busy;
};

void S08e4b234::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v7(msg.at(56));
            break;
        case 0:
            v8(msg.at(60));
            break;
        case 2:
            v10(msg.at(62), msg.at(80));
            break;
        case 1:
            v9(msg.at(62), msg.at(64));
            break;
        case 3:
            v11(msg.at(62), msg.at(96), msg.at(98));
            break;
        }
        m_busy = 0;
    }
}

class S08e4d00c {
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
    virtual void v9();
    virtual void v10();
    void handle(const CStubRequest &msg) __asm__("FUN_08e4d00c");
    char m_4[96];
    int m_busy;
};

void S08e4d00c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v7();
            break;
        case 3:
            v9();
            break;
        case 0:
            v6();
            break;
        case 2:
            v8(msg.at(56));
            break;
        case 4:
            v10();
            break;
        }
        m_busy = 0;
    }
}

class S08e4e780 {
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
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e4e780");
    char m_4[96];
    int m_busy;
};

void S08e4e780::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 6:
            v21(msg.at(56), msg.at(84));
            break;
        case 8:
            v23(msg.at(56), msg.at(108));
            break;
        case 3:
            v18(msg.at(80));
            break;
        case 2:
            v17(msg.at(72));
            break;
        case 7:
            v22(msg.at(88));
            break;
        case 5:
            v20(msg.at(56), msg.at(82));
            break;
        case 4:
            v19(msg.at(81));
            break;
        case 0:
            v15(msg.at(56), msg.at(68));
            break;
        case 9:
            v24(msg.at(56), msg.at(112), msg.at(114), msg.at(116));
            break;
        case 1:
            v16(msg.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S08e4fc94 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11();
    virtual void v12(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e4fc94");
    char m_4[96];
    int m_busy;
};

void S08e4fc94::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v10(msg.at(64), msg.at(77));
            break;
        case 4:
            v11();
            break;
        case 1:
            v8(msg.at(64), msg.at(56));
            break;
        case 0:
            v7(msg.at(56));
            break;
        case 2:
            v9(msg.at(76));
            break;
        case 5:
            v12(msg.at(64), msg.at(78), msg.at(80), msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S08e50ddc {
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
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e50ddc");
    char m_4[96];
    int m_busy;
};

void S08e50ddc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v27(msg.at(56), msg.at(68), msg.at(70));
            break;
        case 1:
            v26(msg.at(56), msg.at(68));
            break;
        case 0:
            v25(msg.at(56), msg.at(68));
            break;
        case 3:
            v28(msg.at(56), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S08e52768 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &, const CStubField &);
    int check08e52708(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08e52708");
    void handle(const CStubRequest &msg) __asm__("FUN_08e52768");
    char m_4[96];
    int m_busy;
};

void S08e52768::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 16:
            v23(msg.m_data.at(0), msg.m_data.at(2616));
            break;
        case 15:
            v22(msg.m_data.at(0));
            break;
        case 17:
            v24(msg.m_data.at(0), msg.m_data.at(2640), msg.m_data.at(2660));
            break;
        case 4:
            v11(msg.m_data.at(2274));
            break;
        case 2:
            v9(msg.m_data.at(0), msg.m_data.at(2272));
            break;
        case 3:
            v10(msg.m_data.at(0));
            break;
        case 13:
            v20(msg.m_data.at(0), msg.m_data.at(2272), msg.m_data.at(2304));
            break;
        case 7:
            v14(msg.m_data.at(0), msg.m_data.at(2272), msg.m_data.at(2300), msg.m_data.at(2302), msg.m_data.at(2304), msg.m_data.at(2320), msg.m_data.at(2340), msg.m_data.at(2344));
            break;
        case 9:
            v16(msg.m_data.at(0), msg.m_data.at(2272));
            break;
        case 12:
            v19(msg.m_data.at(2378), msg.m_data.at(2379));
            break;
        case 8:
            v15(msg.m_data.at(0), msg.m_data.at(2272));
            break;
        case 6:
            v13(msg.m_data.at(0), msg.m_data.at(2272), msg.m_data.at(2276));
            break;
        case 10:
            v17(msg.m_data.at(0), msg.m_data.at(2272), msg.m_data.at(2364), msg.m_data.at(2368), msg.m_data.at(2369), msg.m_data.at(2370), msg.m_data.at(2371), msg.m_data.at(2372));
            break;
        case 11:
            v18(msg.m_data.at(0), msg.m_data.at(2272), msg.m_data.at(2376));
            break;
        case 14:
            v21(msg.m_data.at(0), msg.m_data.at(2272), msg.m_data.at(2380), msg.m_data.at(2384), msg.m_data.at(2388), msg.m_data.at(2404));
            break;
        case 5:
            v12(msg.m_data.at(0), msg.m_data.at(2272));
            break;
        case 1:
            if (check08e52708(client, 0x80000001, msg.m_52))
                v8(msg.m_data.at(0), msg.m_data.at(2272));
            break;
        case 0:
            v7(msg.m_data.at(0), msg.m_data.at(12), msg.m_data.at(2212), msg.m_data.at(2216));
            break;
        }
        m_busy = 0;
    }
}

class S08e53ff4 {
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
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e53ff4");
    char m_4[96];
    int m_busy;
};

void S08e53ff4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v16(msg.at(72), msg.at(108));
            break;
        case 0:
            v13(msg.at(56));
            break;
        case 1:
            v14(msg.at(72));
            break;
        case 2:
            v15(msg.at(72), msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S08e54f14 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e54f14");
    char m_4[96];
    int m_busy;
};

void S08e54f14::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v8(msg.m_data.at(0), msg.m_data.at(72));
            break;
        case 1:
            v7(msg.m_data.at(0), msg.m_data.at(16));
            break;
        case 0:
            v6(msg.m_data.at(0), msg.m_data.at(12));
            break;
        case 7:
            v13(msg.m_data.at(0), msg.m_data.at(134), msg.m_data.at(72));
            break;
        case 12:
            v14(msg.m_data.at(0), msg.m_data.at(136), msg.m_data.at(140), msg.m_data.at(144), msg.m_data.at(148), msg.m_data.at(149), msg.m_data.at(152), msg.m_data.at(156));
            break;
        case 3:
            v9(msg.m_data.at(0), msg.m_data.at(16), msg.m_data.at(128));
            break;
        case 6:
            v12(msg.m_data.at(0), msg.m_data.at(16));
            break;
        case 4:
            v10(msg.m_data.at(0), msg.m_data.at(16), msg.m_data.at(128), msg.m_data.at(132), msg.m_data.at(133));
            break;
        case 5:
            v11(msg.m_data.at(0), msg.m_data.at(16));
            break;
        case 10:
            v17(msg.m_data.at(0), msg.m_data.at(212), msg.m_data.at(276), msg.m_data.at(280));
            break;
        case 8:
            v15(msg.m_data.at(0), msg.m_data.at(212), msg.m_data.at(268));
            break;
        case 9:
            v16(msg.m_data.at(0), msg.m_data.at(272));
            break;
        case 11:
            v18(msg.m_data.at(0), msg.m_data.at(284), msg.m_data.at(300), msg.m_data.at(304), msg.m_data.at(308));
            break;
        }
        m_busy = 0;
    }
}

class S08e56188 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e56188");
    char m_4[96];
    int m_busy;
};

void S08e56188::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v5(msg.at(56), msg.at(68), msg.at(88), msg.at(92), msg.at(96), msg.at(100), msg.at(116), msg.at(120));
        m_busy = 0;
    }
}

class S08e568c0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e568c0");
    char m_4[96];
    int m_busy;
};

void S08e568c0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v8(msg.at(56), msg.at(68), msg.at(70), msg.at(71), msg.at(72), msg.at(76));
            break;
        case 1:
            v7(msg.at(56), msg.at(68), msg.at(70), msg.at(71), msg.at(72), msg.at(76));
            break;
        case 0:
            v6(msg.at(56), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S08e57164 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e57164");
    char m_4[96];
    int m_busy;
};

void S08e57164::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v8(msg.m_data.at(0), msg.m_data.at(204));
            break;
        case 2:
            v6(msg.m_data.at(0), msg.m_data.at(204), msg.m_data.at(196));
            break;
        case 3:
            v7(msg.m_data.at(0), msg.m_data.at(204), msg.m_data.at(224));
            break;
        case 0:
            v4(msg.m_data.at(0), msg.m_data.at(12));
            break;
        case 1:
            v5(msg.m_data.at(0), msg.m_data.at(16), msg.m_data.at(20), msg.m_data.at(24), msg.m_data.at(28), msg.m_data.at(196), msg.m_data.at(204));
            break;
        }
        m_busy = 0;
    }
}

class S08e57d50 {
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
    virtual void v16(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &, const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08e57d50");
    char m_4[96];
    int m_busy;
};

void S08e57d50::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 11:
            v27(msg.m_data.at(0), msg.m_data.at(384), msg.m_data.at(392));
            break;
        case 8:
            v24(msg.m_data.at(384));
            break;
        case 7:
            v23(msg.m_data.at(384));
            break;
        case 9:
            v25(msg.m_data.at(0), msg.m_data.at(384), msg.m_data.at(388));
            break;
        case 10:
            v26(msg.m_data.at(0), msg.m_data.at(384), msg.m_data.at(0));
            break;
        case 12:
            v28(msg.m_data.at(0), msg.m_data.at(384), msg.m_data.at(448));
            break;
        case 2:
            v18(msg.m_data.at(0), msg.m_data.at(12), msg.m_data.at(16), msg.m_data.at(20), msg.m_data.at(192));
            break;
        case 0:
            v16(msg.m_data.at(0), msg.m_data.at(12), msg.m_data.at(16), msg.m_data.at(20), msg.m_data.at(24));
            break;
        case 4:
            v20(msg.m_data.at(0), msg.m_data.at(372), msg.m_data.at(0));
            break;
        case 6:
            v22(msg.m_data.at(0), msg.m_data.at(12), msg.m_data.at(16), msg.m_data.at(20), msg.m_data.at(380), msg.m_data.at(192));
            break;
        case 3:
            v19(msg.m_data.at(0), msg.m_data.at(360), msg.m_data.at(364), msg.m_data.at(368));
            break;
        case 5:
            v21(msg.m_data.at(0), msg.m_data.at(12), msg.m_data.at(16), msg.m_data.at(376));
            break;
        case 1:
            v17(msg.m_data.at(0));
            break;
        }
        m_busy = 0;
    }
}

class S08f632a8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    int check08f63248(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08f63248");
    void handle(const CStubRequest &msg) __asm__("FUN_08f632a8");
    char m_4[96];
    int m_busy;
};

void S08f632a8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 26:
            if (check08f63248(client, 0x80000008, msg.m_52))
                v30(msg.m_data.at(0));
            break;
        case 22:
            if (check08f63248(client, 0x80000007, msg.m_52))
                v4(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 13:
            if (check08f63248(client, 0x80000005, msg.m_52))
                v5(msg.m_data.at(0), msg.m_data.at(8), msg.m_data.at(12));
            break;
        case 15:
            v6(msg.m_data.at(0));
            break;
        case 0:
            if (check08f63248(client, 0x80000000, msg.m_52))
                v7(msg.m_data.at(16), msg.m_data.at(20), msg.m_data.at(24), msg.m_data.at(28), msg.m_data.at(32));
            break;
        case 8:
            if (check08f63248(client, 0x80000001, msg.m_52))
                v8(msg.m_data.at(36), msg.m_data.at(16), msg.m_data.at(20));
            break;
        case 10:
            if (check08f63248(client, 0x80000002, msg.m_52))
                v9(msg.m_data.at(40));
            break;
        case 11:
            if (check08f63248(client, 0x80000003, msg.m_52))
                v10(msg.m_data.at(40), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 21:
            if (check08f63248(client, 0x80000006, msg.m_52))
                v12(msg.m_data.at(56), msg.m_data.at(60), msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 12:
            if (check08f63248(client, 0x80000004, msg.m_52))
                v11(msg.m_data.at(40), msg.m_data.at(20), msg.m_data.at(52));
            break;
        case 1:
            v14(msg.m_data.at(80), msg.m_data.at(76));
            break;
        case 7:
            v13(msg.m_data.at(72), msg.m_data.at(76));
            break;
        case 2:
            v15(msg.m_data.at(80), msg.m_data.at(76));
            break;
        case 18:
            v16(msg.m_data.at(84), msg.m_data.at(88), msg.m_data.at(92), msg.m_data.at(96), msg.m_data.at(100), msg.m_data.at(104), msg.m_data.at(108), msg.m_data.at(76));
            break;
        case 17:
            v17(msg.m_data.at(112), msg.m_data.at(76));
            break;
        case 16:
            v18(msg.m_data.at(116), msg.m_data.at(76));
            break;
        case 9:
            v19(msg.m_data.at(120), msg.m_data.at(76));
            break;
        case 4:
            v20(msg.m_data.at(80), msg.m_data.at(76));
            break;
        case 20:
            v21(msg.m_data.at(124), msg.m_data.at(128), msg.m_data.at(132), msg.m_data.at(136), msg.m_data.at(76));
            break;
        case 23:
            v22(msg.m_data.at(0), msg.m_data.at(76));
            break;
        case 3:
            v23(msg.m_data.at(80), msg.m_data.at(76));
            break;
        case 5:
            v24(msg.m_data.at(36), msg.m_data.at(76));
            break;
        case 6:
            v25(msg.m_data.at(0), msg.m_data.at(76));
            break;
        case 25:
            v26(msg.m_data.at(116), msg.m_data.at(76));
            break;
        case 24:
            v27(msg.m_data.at(140), msg.m_data.at(144), msg.m_data.at(148), msg.m_data.at(152), msg.m_data.at(156), msg.m_data.at(76));
            break;
        case 19:
            v28(msg.m_data.at(76));
            break;
        case 14:
            v29(msg.m_data.at(76));
            break;
        }
        m_busy = 0;
    }
}

class S08f68ae0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12();
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19();
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &);
    virtual void v28(const CStubField &, const CStubField &, const CStubField &);
    virtual void v29(const CStubField &, const CStubField &, const CStubField &);
    virtual void v30(const CStubField &, const CStubField &, const CStubField &);
    virtual void v31(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &, const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36();
    virtual void v37(const CStubField &);
    virtual void v38();
    virtual void v39(const CStubField &, const CStubField &, const CStubField &);
    virtual void v40(const CStubField &, const CStubField &, const CStubField &);
    virtual void v41(const CStubField &, const CStubField &, const CStubField &);
    virtual void v42(const CStubField &, const CStubField &, const CStubField &);
    virtual void v43(const CStubField &, const CStubField &, const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &, const CStubField &, const CStubField &);
    virtual void v46(const CStubField &, const CStubField &);
    int check08f68a80(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08f68a80");
    void handle(const CStubRequest &msg) __asm__("FUN_08f68ae0");
    char m_4[96];
    int m_busy;
};

void S08f68ae0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 28:
            v8(msg.m_data.at(24));
            break;
        case 33:
            if (check08f68a80(client, 0x8000000b, msg.m_52))
                v6(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(8), msg.m_data.at(12));
            break;
        case 30:
            if (check08f68a80(client, 0x80000008, msg.m_52))
                v7(msg.m_data.at(16), msg.m_data.at(20));
            break;
        case 15:
            if (check08f68a80(client, 0x80000003, msg.m_52))
                v9(msg.m_data.at(24));
            break;
        case 16:
            v10(msg.m_data.at(24));
            break;
        case 27:
            if (check08f68a80(client, 0x80000007, msg.m_52))
                v11(msg.m_data.at(28), msg.m_data.at(32));
            break;
        case 29:
            v14();
            break;
        case 18:
            if (check08f68a80(client, 0x80000005, msg.m_52))
                v12();
            break;
        case 32:
            if (check08f68a80(client, 0x8000000a, msg.m_52))
                v13(msg.m_data.at(36), msg.m_data.at(40), msg.m_data.at(44));
            break;
        case 20:
            v15();
            break;
        case 19:
            v16();
            break;
        case 38:
            v17(msg.m_data.at(24), msg.m_data.at(48), msg.m_data.at(52));
            break;
        case 35:
            v18(msg.m_data.at(24), msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 14:
            if (check08f68a80(client, 0x80000002, msg.m_52))
                v19();
            break;
        case 25:
            v20(msg.m_data.at(24));
            break;
        case 21:
            v21(msg.m_data.at(24), msg.m_data.at(64));
            break;
        case 22:
            v22(msg.m_data.at(24), msg.m_data.at(64));
            break;
        case 3:
            v23(msg.m_data.at(24));
            break;
        case 13:
            if (check08f68a80(client, 0x80000001, msg.m_52))
                v24(msg.m_data.at(68), msg.m_data.at(72), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(548), msg.m_data.at(596), msg.m_data.at(864), msg.m_data.at(868), msg.m_data.at(872), msg.m_data.at(876), msg.m_data.at(880), msg.m_data.at(884));
            break;
        case 0:
            v25(msg.m_data.at(24), msg.m_data.at(16));
            break;
        case 31:
            if (check08f68a80(client, 0x80000009, msg.m_52))
                v26(msg.m_data.at(888), msg.m_data.at(892), msg.m_data.at(896), msg.m_data.at(900), msg.m_data.at(904), msg.m_data.at(908), msg.m_data.at(912));
            break;
        case 7:
            v27(msg.m_data.at(24), msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 5:
            v28(msg.m_data.at(24), msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 4:
            v29(msg.m_data.at(24), msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 6:
            v30(msg.m_data.at(24), msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 11:
            if (check08f68a80(client, 0x80000000, msg.m_52))
                v31(msg.m_data.at(916), msg.m_data.at(920), msg.m_data.at(924), msg.m_data.at(76), msg.m_data.at(928));
            break;
        case 23:
            v32(msg.m_data.at(24));
            break;
        case 12:
            v33(msg.m_data.at(24), msg.m_data.at(1000));
            break;
        case 24:
            v34(msg.m_data.at(24));
            break;
        case 1:
            v35(msg.m_data.at(24));
            break;
        case 34:
            if (check08f68a80(client, 0x8000000c, msg.m_52))
                v36();
            break;
        case 37:
            v37(msg.m_data.at(24));
            break;
        case 26:
            v38();
            break;
        case 9:
            v39(msg.m_data.at(24), msg.m_data.at(1004), msg.m_data.at(1008));
            break;
        case 10:
            v40(msg.m_data.at(24), msg.m_data.at(1012), msg.m_data.at(1016));
            break;
        case 39:
            if (check08f68a80(client, 0x8000000e, msg.m_52))
                v41(msg.m_data.at(24), msg.m_data.at(1020), msg.m_data.at(1024));
            break;
        case 36:
            v42(msg.m_data.at(24), msg.m_data.at(1028), msg.m_data.at(1032));
            break;
        case 8:
            if (check08f68a80(client, 0x80000006, msg.m_52))
                v43(msg.m_data.at(24), msg.m_data.at(80), msg.m_data.at(928));
            break;
        case 40:
            v46(msg.m_data.at(1044), msg.m_data.at(1048));
            break;
        case 2:
            v44(msg.m_data.at(24));
            break;
        case 17:
            v45(msg.m_data.at(24), msg.m_data.at(1036), msg.m_data.at(1040));
            break;
        }
        m_busy = 0;
    }
}

class S08f807e4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08f807e4");
    char m_4[96];
    int m_busy;
};

void S08f807e4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v8(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 2:
            v6(msg.at(56), msg.at(60));
            break;
        case 1:
            v5(msg.at(56), msg.at(60));
            break;
        case 0:
            v4(msg.at(56), msg.at(60));
            break;
        case 3:
            v7(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S08fb024c {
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
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21();
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &, const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &);
    virtual void v27(const CStubField &, const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &, const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &, const CStubField &);
    virtual void v37();
    virtual void v38(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v39(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v40(const CStubField &, const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42();
    int check08fb01ec(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08fb01ec");
    void handle(const CStubRequest &msg) __asm__("FUN_08fb024c");
    char m_4[96];
    int m_busy;
};

void S08fb024c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 4:
            v28(msg.m_data.at(92));
            break;
        case 23:
            v21();
            break;
        case 19:
            if (check08fb01ec(client, 0x8000000c, msg.m_52))
                v38(msg.m_data.at(156), msg.m_data.at(176), msg.m_data.at(180), msg.m_data.at(184));
            break;
        case 17:
            if (check08fb01ec(client, 0x80000009, msg.m_52))
                v22(msg.m_data.at(32));
            break;
        case 24:
            if (check08fb01ec(client, 0x80000010, msg.m_52))
                v17();
            break;
        case 1:
            if (check08fb01ec(client, 0x80000000, msg.m_52))
                v24(msg.m_data.at(4), msg.m_data.at(72), msg.m_data.at(76));
            break;
        case 20:
            if (check08fb01ec(client, 0x8000000d, msg.m_52))
                v39(msg.m_data.at(4), msg.m_data.at(188), msg.m_data.at(72), msg.m_data.at(76));
            break;
        case 15:
            if (check08fb01ec(client, 0x80000003, msg.m_52))
                v25(msg.m_data.at(80), msg.m_data.at(76));
            break;
        case 21:
            if (check08fb01ec(client, 0x8000000e, msg.m_52))
                v40(msg.m_data.at(80), msg.m_data.at(76));
            break;
        case 14:
            if (check08fb01ec(client, 0x80000006, msg.m_52))
                v18(msg.m_data.at(0));
            break;
        case 25:
            if (check08fb01ec(client, 0x80000011, msg.m_52))
                v42();
            break;
        case 22:
            if (check08fb01ec(client, 0x8000000f, msg.m_52))
                v41(msg.m_data.at(4));
            break;
        case 12:
            if (check08fb01ec(client, 0x80000002, msg.m_52))
                v20(msg.m_data.at(4));
            break;
        case 16:
            if (check08fb01ec(client, 0x80000008, msg.m_52))
                v23(msg.m_data.at(52));
            break;
        case 7:
            v31(msg.m_data.at(104));
            break;
        case 13:
            v35(msg.m_data.at(148));
            break;
        case 10:
            v34(msg.m_data.at(144));
            break;
        case 18:
            if (check08fb01ec(client, 0x8000000a, msg.m_52))
                v36(msg.m_data.at(4), msg.m_data.at(152));
            break;
        case 2:
            if (check08fb01ec(client, 0x80000007, msg.m_52))
                v26(msg.m_data.at(4), msg.m_data.at(84));
            break;
        case 6:
            v30(msg.m_data.at(100));
            break;
        case 9:
            v33(msg.m_data.at(112), msg.m_data.at(128));
            break;
        case 0:
            if (check08fb01ec(client, 0x80000002, msg.m_52))
                v19(msg.m_data.at(4), msg.m_data.at(24), msg.m_data.at(28));
            break;
        case 8:
            v32(msg.m_data.at(108));
            break;
        case 5:
            v29(msg.m_data.at(96));
            break;
        case 3:
            if (check08fb01ec(client, 0x80000001, msg.m_52))
                v27(msg.m_data.at(88), msg.m_data.at(90));
            break;
        case 11:
            if (check08fb01ec(client, 0x80000004, msg.m_52))
                v37();
            break;
        }
        m_busy = 0;
    }
}

class S08fb56c8 {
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
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08fb56c8");
    char m_4[96];
    int m_busy;
};

void S08fb56c8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v11(msg.at(64));
            break;
        case 0:
            v10(msg.at(60));
            break;
        case 2:
            v9(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S08fbaf48 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &, const CStubField &, const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_08fbaf48");
    char m_4[96];
    int m_busy;
};

void S08fbaf48::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 6:
            v8(msg.at(56), msg.at(57), msg.at(64));
            break;
        case 8:
            v10(msg.at(56), msg.at(57), msg.at(64));
            break;
        case 4:
            v9(msg.at(56), msg.at(57), msg.at(64));
            break;
        case 1:
            v5(msg.at(56), msg.at(57));
            break;
        case 7:
            v16(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 9:
            v18(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 5:
            v17(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 11:
            v19(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 3:
            v7(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 13:
            v20(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 15:
            v21(msg.at(56), msg.at(57), msg.at(60));
            break;
        case 17:
            v22(msg.at(80), msg.at(81), msg.at(82), msg.at(60));
            break;
        case 0:
            v4(msg.at(56), msg.at(57));
            break;
        case 2:
            v6(msg.at(56), msg.at(57));
            break;
        case 10:
            v11(msg.at(56), msg.at(57), msg.at(64));
            break;
        case 12:
            v12(msg.at(56), msg.at(57), msg.at(68));
            break;
        case 14:
            v13(msg.at(56), msg.at(57), msg.at(72), msg.at(74), msg.at(76), msg.at(78));
            break;
        case 18:
            v15(msg.at(80), msg.at(81), msg.at(82), msg.at(88));
            break;
        case 16:
            v14(msg.at(80), msg.at(81), msg.at(82), msg.at(84), msg.at(72), msg.at(74));
            break;
        }
        m_busy = 0;
    }
}

class S08fd1f74 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    int check08fd1f14(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_08fd1f14");
    void handle(const CStubRequest &msg) __asm__("FUN_08fd1f74");
    char m_4[96];
    int m_busy;
};

void S08fd1f74::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check08fd1f14(client, 0x80000004, msg.m_52))
                v6(msg.m_data.at(48));
            break;
        case 3:
            if (check08fd1f14(client, 0x80000005, msg.m_52))
                v7(msg.m_data.at(72));
            break;
        case 1:
            if (check08fd1f14(client, 0x80000003, msg.m_52))
                v5(msg.m_data.at(24));
            break;
        case 0:
            if (check08fd1f14(client, 0x80000002, msg.m_52))
                v4(msg.m_data.at(0));
            break;
        }
        m_busy = 0;
    }
}

class S09029f58 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09029f58");
    char m_4[96];
    int m_busy;
};

void S09029f58::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v6(msg.at(72));
            break;
        case 1:
            v5(msg.at(56), msg.at(72));
            break;
        case 0:
            v7(msg.at(76), msg.at(80), msg.at(84));
            break;
        case 2:
            v8(msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S0902bb8c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13();
    int check0902bb2c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0902bb2c");
    void handle(const CStubRequest &msg) __asm__("FUN_0902bb8c");
    char m_4[96];
    int m_busy;
};

void S0902bb8c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 7:
            if (check0902bb2c(client, 0x80000005, msg.m_52))
                v8(msg.at(116));
            break;
        case 2:
            v5(msg.at(56), msg.at(72), msg.at(92), msg.at(80), msg.at(84), msg.at(88));
            break;
        case 6:
            if (check0902bb2c(client, 0x80000004, msg.m_52))
                v11(msg.at(116));
            break;
        case 5:
            if (check0902bb2c(client, 0x80000003, msg.m_52))
                v10(msg.at(116));
            break;
        case 4:
            if (check0902bb2c(client, 0x80000001, msg.m_52))
                v13();
            break;
        case 1:
            if (check0902bb2c(client, 0x80000002, msg.m_52))
                v6(msg.at(96), msg.at(72), msg.at(76), msg.at(100), msg.at(104), msg.at(88));
            break;
        case 0:
            v4(msg.at(56), msg.at(72), msg.at(76), msg.at(80), msg.at(84), msg.at(88));
            break;
        case 9:
            if (check0902bb2c(client, 0x80000007, msg.m_52))
                v9(msg.at(56), msg.at(88));
            break;
        case 8:
            if (check0902bb2c(client, 0x80000006, msg.m_52))
                v7(msg.at(96), msg.at(108), msg.at(112), msg.at(88));
            break;
        case 3:
            if (check0902bb2c(client, 0x80000000, msg.m_52))
                v12();
            break;
        }
        m_busy = 0;
    }
}

class S0902eb98 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0902eb98");
    char m_4[96];
    int m_busy;
};

void S0902eb98::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v4(msg.at(56), msg.at(60), msg.at(64), msg.at(68));
        m_busy = 0;
    }
}

class S090325c8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    int check09032568(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09032568");
    void handle(const CStubRequest &msg) __asm__("FUN_090325c8");
    char m_4[96];
    int m_busy;
};

void S090325c8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            if (check09032568(client, 0x80000001, msg.m_52))
                v6();
            break;
        case 0:
            if (check09032568(client, 0x80000000, msg.m_52))
                v4();
            break;
        case 2:
            v5();
            break;
        }
        m_busy = 0;
    }
}

class S0905e71c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    int check0905e6bc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0905e6bc");
    void handle(const CStubRequest &msg) __asm__("FUN_0905e71c");
    char m_4[96];
    int m_busy;
};

void S0905e71c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check0905e6bc(client, 0x80000002, msg.m_52))
                v6(msg.at(72), msg.at(76));
            break;
        case 1:
            if (check0905e6bc(client, 0x80000001, msg.m_52))
                v5(msg.at(64), msg.at(68));
            break;
        case 0:
            if (check0905e6bc(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S0905fea0 {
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
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0905fea0");
    char m_4[96];
    int m_busy;
};

void S0905fea0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            v15(msg.at(64));
            break;
        case 2:
            v12(msg.at(60));
            break;
        case 3:
            v13(msg.at(60));
            break;
        case 4:
            v14(msg.at(60));
            break;
        case 1:
            v11(msg.at(58));
            break;
        case 0:
            v10(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S09061e9c {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(const CStubField &, const CStubField &);
    virtual void v35(const CStubField &, const CStubField &);
    virtual void v36(const CStubField &, const CStubField &);
    virtual void v37();
    virtual void v38();
    virtual void v39(const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &, const CStubField &, const CStubField &);
    virtual void v44();
    virtual void v45();
    virtual void v46(const CStubField &, const CStubField &);
    virtual void v47(const CStubField &);
    virtual void v48(const CStubField &, const CStubField &);
    virtual void v49(const CStubField &, const CStubField &);
    virtual void v50(const CStubField &, const CStubField &);
    virtual void v51(const CStubField &);
    virtual void v52(const CStubField &, const CStubField &, const CStubField &);
    virtual void v53(const CStubField &);
    virtual void v54();
    virtual void v55();
    virtual void v56(const CStubField &);
    virtual void v57();
    virtual void v58(const CStubField &);
    virtual void v59(const CStubField &);
    virtual void v60(const CStubField &);
    virtual void v61(const CStubField &);
    virtual void v62(const CStubField &);
    virtual void v63(const CStubField &);
    virtual void v64(const CStubField &);
    virtual void v65(const CStubField &, const CStubField &);
    virtual void v66();
    virtual void v67(const CStubField &);
    virtual void v68();
    virtual void v69();
    virtual void v70(const CStubField &);
    virtual void v71(const CStubField &, const CStubField &);
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75(const CStubField &, const CStubField &);
    virtual void v76();
    virtual void v77(const CStubField &);
    virtual void v78();
    virtual void v79();
    virtual void v80(const CStubField &, const CStubField &);
    virtual void v81(const CStubField &);
    virtual void v82();
    virtual void v83(const CStubField &);
    virtual void v84(const CStubField &);
    virtual void v85(const CStubField &);
    virtual void v86(const CStubField &);
    virtual void v87(const CStubField &, const CStubField &, const CStubField &);
    int check09061e3c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09061e3c");
    void handle(const CStubRequest &msg) __asm__("FUN_09061e9c");
    char m_4[96];
    int m_busy;
};

void S09061e9c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 25:
            v61(msg.m_data.at(436));
            break;
        case 44:
            if (check09061e3c(client, 0x80000002, msg.m_52))
                v80(msg.m_data.at(492), msg.m_data.at(496));
            break;
        case 11:
            v64(msg.m_data.at(444));
            break;
        case 23:
            v58(msg.m_data.at(408));
            break;
        case 46:
            if (check09061e3c(client, 0x80000004, msg.m_52))
                v82();
            break;
        case 41:
            if (check09061e3c(client, 0x80000001, msg.m_52))
                v76();
            break;
        case 28:
            v60(msg.m_data.at(432));
            break;
        case 43:
            v79();
            break;
        case 39:
            v66();
            break;
        case 26:
            v62(msg.m_data.at(436));
            break;
        case 32:
            v78();
            break;
        case 38:
            v73();
            break;
        case 35:
            v70(msg.m_data.at(456));
            break;
        case 33:
            v68();
            break;
        case 34:
            v69();
            break;
        case 48:
            v84(msg.m_data.at(544));
            break;
        case 36:
            v71(msg.m_data.at(460), msg.m_data.at(464));
            break;
        case 37:
            v72();
            break;
        case 42:
            v74();
            break;
        case 53:
            v87(msg.m_data.at(552), msg.m_data.at(556), msg.m_data.at(560));
            break;
        case 29:
            v65(msg.m_data.at(448), msg.m_data.at(20));
            break;
        case 4:
            v54();
            break;
        case 5:
            v55();
            break;
        case 13:
            v39(msg.m_data.at(0));
            break;
        case 22:
            v53(msg.m_data.at(396));
            break;
        case 16:
            v37();
            break;
        case 30:
            v67(msg.m_data.at(452));
            break;
        case 18:
            v50(msg.m_data.at(284), msg.m_data.at(288));
            break;
        case 19:
            v51(msg.m_data.at(292));
            break;
        case 51:
            v52(msg.m_data.at(292), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 3:
            v42(msg.m_data.at(36));
            break;
        case 50:
            v43(msg.m_data.at(36), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 21:
            v49(msg.m_data.at(76), msg.m_data.at(180));
            break;
        case 12:
            v41(msg.m_data.at(32));
            break;
        case 17:
            v38();
            break;
        case 2:
            v48(msg.m_data.at(64), msg.m_data.at(68));
            break;
        case 1:
            v47(msg.m_data.at(60));
            break;
        case 10:
            v63(msg.m_data.at(440));
            break;
        case 27:
            v40(msg.m_data.at(28));
            break;
        case 45:
            v81(msg.m_data.at(524));
            break;
        case 0:
            v46(msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 40:
            v75(msg.m_data.at(468), msg.m_data.at(476));
            break;
        case 47:
            v83(msg.m_data.at(540));
            break;
        case 24:
            v59(msg.m_data.at(428));
            break;
        case 8:
            v56(msg.m_data.at(404));
            break;
        case 9:
            v57();
            break;
        case 31:
            if (check09061e3c(client, 0x80000000, msg.m_52))
                v77(msg.m_data.at(484));
            break;
        case 20:
            v36(msg.m_data.at(0), msg.m_data.at(24));
            break;
        case 7:
            v34(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 6:
            v35(msg.m_data.at(0), msg.m_data.at(20));
            break;
        case 15:
            v44();
            break;
        case 14:
            v45();
            break;
        case 52:
            v86(msg.m_data.at(548));
            break;
        case 49:
            v85(msg.m_data.at(20));
            break;
        }
        m_busy = 0;
    }
}

class S0906a48c {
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
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &);
    int check0906a42c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0906a42c");
    void handle(const CStubRequest &msg) __asm__("FUN_0906a48c");
    char m_4[96];
    int m_busy;
};

void S0906a48c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check0906a42c(client, 0x80000001, msg.m_52))
                v12(msg.at(56));
            break;
        case 1:
            if (check0906a42c(client, 0x80000002, msg.m_52))
                v13(msg.at(60), msg.at(64), msg.at(68));
            break;
        case 3:
            if (check0906a42c(client, 0x80000004, msg.m_52))
                v15(msg.at(60), msg.at(64), msg.at(68));
            break;
        case 2:
            if (check0906a42c(client, 0x80000003, msg.m_52))
                v14(msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S0906d134 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6();
    void handle(const CStubRequest &msg) __asm__("FUN_0906d134");
    char m_4[96];
    int m_busy;
};

void S0906d134::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v6();
            break;
        case 0:
            v4(msg.at(56));
            break;
        case 1:
            v5(msg.at(60), msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S09071958 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    int check090718f8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_090718f8");
    void handle(const CStubRequest &msg) __asm__("FUN_09071958");
    char m_4[96];
    int m_busy;
};

void S09071958::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0) {
            if (check090718f8(client, 0x80000000, msg.m_52))
                v4(msg.at(56), msg.at(60), msg.at(64), msg.at(80));
        }
        m_busy = 0;
    }
}

class S090838dc {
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
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19();
    virtual void v20(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v21(const CStubField &, const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23();
    virtual void v24(const CStubField &, const CStubField &);
    int check0908387c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0908387c");
    void handle(const CStubRequest &msg) __asm__("FUN_090838dc");
    char m_4[96];
    int m_busy;
};

void S090838dc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 7:
            v24(msg.at(100), msg.at(104));
            break;
        case 6:
            if (check0908387c(client, 0x80000006, msg.m_52))
                v23();
            break;
        case 0:
            if (check0908387c(client, 0x80000000, msg.m_52))
                v17(msg.at(56));
            break;
        case 3:
            v20(msg.at(64), msg.at(68), msg.at(72), msg.at(76));
            break;
        case 4:
            if (check0908387c(client, 0x80000004, msg.m_52))
                v21(msg.at(80), msg.at(96));
            break;
        case 1:
            if (check0908387c(client, 0x80000001, msg.m_52))
                v18(msg.at(60));
            break;
        case 5:
            if (check0908387c(client, 0x80000005, msg.m_52))
                v22(msg.at(80), msg.at(96));
            break;
        case 2:
            if (check0908387c(client, 0x80000002, msg.m_52))
                v19();
            break;
        }
        m_busy = 0;
    }
}

class S09086f08 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5();
    virtual void v6(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    int check09086ea8(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09086ea8");
    void handle(const CStubRequest &msg) __asm__("FUN_09086f08");
    char m_4[96];
    int m_busy;
};

void S09086f08::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            if (check09086ea8(client, 0x80000005, msg.m_52))
                v9();
            break;
        case 4:
            if (check09086ea8(client, 0x80000004, msg.m_52))
                v8();
            break;
        case 3:
            if (check09086ea8(client, 0x80000003, msg.m_52))
                v7();
            break;
        case 7:
            if (check09086ea8(client, 0x80000007, msg.m_52))
                v11();
            break;
        case 6:
            if (check09086ea8(client, 0x80000006, msg.m_52))
                v10();
            break;
        case 2:
            v6(msg.at(60), msg.at(64), msg.at(68), msg.at(72));
            break;
        case 0:
            if (check09086ea8(client, 0x80000000, msg.m_52))
                v4(msg.at(56));
            break;
        case 1:
            if (check09086ea8(client, 0x80000001, msg.m_52))
                v5();
            break;
        }
        m_busy = 0;
    }
}

class S09123960 {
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
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13();
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19();
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26(const CStubField &, const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37();
    int check09123900(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09123900");
    void handle(const CStubRequest &msg) __asm__("FUN_09123960");
    char m_4[96];
    int m_busy;
};

void S09123960::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check09123900(client, 0x80000000, msg.m_52))
                v13();
            break;
        case 4:
            if (check09123900(client, 0x80000004, msg.m_52))
                v12(msg.m_data.at(336));
            break;
        case 2:
            if (check09123900(client, 0x80000002, msg.m_52))
                v10(msg.m_data.at(336));
            break;
        case 1:
            if (check09123900(client, 0x80000001, msg.m_52))
                v9(msg.m_data.at(0));
            break;
        case 14:
            if (check09123900(client, 0x8000000c, msg.m_52))
                v23(msg.m_data.at(408));
            break;
        case 7:
            if (check09123900(client, 0x80000005, msg.m_52))
                v17(msg.m_data.at(364));
            break;
        case 18:
            if (check09123900(client, 0x8000000e, msg.m_52))
                v27(msg.m_data.at(364));
            break;
        case 8:
            if (check09123900(client, 0x80000005, msg.m_52))
                v18();
            break;
        case 19:
            if (check09123900(client, 0x8000000e, msg.m_52))
                v28();
            break;
        case 6:
            if (check09123900(client, 0x80000005, msg.m_52))
                v16(msg.m_data.at(348), msg.m_data.at(360));
            break;
        case 17:
            if (check09123900(client, 0x8000000e, msg.m_52))
                v26(msg.m_data.at(348), msg.m_data.at(360));
            break;
        case 9:
            if (check09123900(client, 0x80000006, msg.m_52))
                v14(msg.m_data.at(348), msg.m_data.at(352));
            break;
        case 15:
            if (check09123900(client, 0x8000000d, msg.m_52))
                v24(msg.m_data.at(348), msg.m_data.at(352));
            break;
        case 3:
            if (check09123900(client, 0x80000003, msg.m_52))
                v11(msg.m_data.at(0), msg.m_data.at(344));
            break;
        case 5:
            if (check09123900(client, 0x80000006, msg.m_52))
                v15(msg.m_data.at(336), msg.m_data.at(356));
            break;
        case 16:
            if (check09123900(client, 0x8000000d, msg.m_52))
                v25(msg.m_data.at(336), msg.m_data.at(356));
            break;
        case 23:
            if (check09123900(client, 0x80000012, msg.m_52))
                v32(msg.m_data.at(428));
            break;
        case 28:
            if (check09123900(client, 0x80000016, msg.m_52))
                v37();
            break;
        case 20:
            if (check09123900(client, 0x8000000f, msg.m_52))
                v29();
            break;
        case 11:
            if (check09123900(client, 0x80000009, msg.m_52))
                v20(msg.m_data.at(368));
            break;
        case 10:
            if (check09123900(client, 0x80000008, msg.m_52))
                v19();
            break;
        case 27:
            if (check09123900(client, 0x80000015, msg.m_52))
                v36(msg.m_data.at(388));
            break;
        case 13:
            if (check09123900(client, 0x8000000b, msg.m_52))
                v22(msg.m_data.at(388));
            break;
        case 26:
            if (check09123900(client, 0x80000014, msg.m_52))
                v35(msg.m_data.at(348));
            break;
        case 24:
            if (check09123900(client, 0x80000013, msg.m_52))
                v33(msg.m_data.at(432));
            break;
        case 12:
            if (check09123900(client, 0x8000000a, msg.m_52))
                v21(msg.m_data.at(384));
            break;
        case 21:
            if (check09123900(client, 0x80000010, msg.m_52))
                v30();
            break;
        case 25:
            v34(msg.m_data.at(436));
            break;
        case 22:
            if (check09123900(client, 0x80000011, msg.m_52))
                v31(msg.m_data.at(424));
            break;
        }
        m_busy = 0;
    }
}

class S0912891c {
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
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0912891c");
    char m_4[96];
    int m_busy;
};

void S0912891c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v14(msg.at(60));
            break;
        case 2:
            v15(msg.at(60));
            break;
        case 3:
            v16(msg.at(60));
            break;
        case 4:
            v17(msg.at(60));
            break;
        case 0:
            v13(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S0912a524 {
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
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0912a524");
    char m_4[96];
    int m_busy;
};

void S0912a524::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v21(msg.at(76));
            break;
        case 8:
            v25(msg.at(92));
            break;
        case 1:
            v20(msg.at(72));
            break;
        case 0:
            v19(msg.at(64), msg.at(68));
            break;
        case 9:
            v26(msg.at(64), msg.at(96), msg.at(68));
            break;
        case 10:
            v27(msg.at(100));
            break;
        case 3:
            v22(msg.at(80));
            break;
        case 7:
            v24(msg.at(88));
            break;
        case 6:
            v23(msg.at(84));
            break;
        case 5:
            v18(msg.at(60));
            break;
        case 4:
            v17(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S0912dc94 {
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
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &, const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &, const CStubField &, const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38();
    virtual void v39(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0912dc94");
    char m_4[96];
    int m_busy;
};

void S0912dc94::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v33(msg.at(92));
            break;
        case 9:
            v36(msg.at(60));
            break;
        case 8:
            v35(msg.at(100));
            break;
        case 5:
            v30(msg.at(68), msg.at(72));
            break;
        case 12:
            v39(msg.at(116));
            break;
        case 10:
            v37(msg.at(116));
            break;
        case 3:
            v28(msg.at(60));
            break;
        case 7:
            v31(msg.at(76));
            break;
        case 2:
            v27(msg.at(56));
            break;
        case 1:
            v34(msg.at(96));
            break;
        case 4:
            v29(msg.at(64));
            break;
        case 6:
            v32(msg.at(80), msg.at(84), msg.at(88));
            break;
        case 11:
            v38();
            break;
        }
        m_busy = 0;
    }
}

class S09131440 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09131440");
    char m_4[96];
    int m_busy;
};

void S09131440::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v7(msg.at(56));
            break;
        case 1:
            v6(msg.at(56));
            break;
        case 3:
            v8(msg.at(60));
            break;
        case 4:
            v9(msg.at(60));
            break;
        case 0:
            v5(msg.at(56));
            break;
        case 5:
            v10(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S09134064 {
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
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &, const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &, const CStubField &, const CStubField &);
    virtual void v23();
    virtual void v24(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(const CStubField &, const CStubField &, const CStubField &);
    virtual void v32(const CStubField &);
    int check09134004(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09134004");
    void handle(const CStubRequest &msg) __asm__("FUN_09134064");
    char m_4[96];
    int m_busy;
};

void S09134064::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 14:
            if (check09134004(client, 0x8000000c, msg.m_52))
                v31(msg.at(60), msg.at(64), msg.at(100));
            break;
        case 3:
            if (check09134004(client, 0x80000001, msg.m_52))
                v18(msg.at(60), msg.at(64));
            break;
        case 4:
            if (check09134004(client, 0x80000002, msg.m_52))
                v20(msg.at(60), msg.at(64));
            break;
        case 2:
            if (check09134004(client, 0x80000005, msg.m_52))
                v21(msg.at(60));
            break;
        case 0:
            if (check09134004(client, 0x80000004, msg.m_52))
                v22(msg.at(68), msg.at(72), msg.at(76));
            break;
        case 5:
            if (check09134004(client, 0x80000000, msg.m_52))
                v24(msg.at(80), msg.at(60), msg.at(84), msg.at(88));
            break;
        case 12:
            if (check09134004(client, 0x8000000a, msg.m_52))
                v28();
            break;
        case 11:
            if (check09134004(client, 0x80000009, msg.m_52))
                v29();
            break;
        case 1:
            if (check09134004(client, 0x80000003, msg.m_52))
                v25(msg.at(60));
            break;
        case 13:
            if (check09134004(client, 0x8000000b, msg.m_52))
                v30();
            break;
        case 15:
            if (check09134004(client, 0x8000000d, msg.m_52))
                v32(msg.at(104));
            break;
        case 10:
            if (check09134004(client, 0x80000008, msg.m_52))
                v27(msg.at(96));
            break;
        case 8:
            if (check09134004(client, 0x80000006, msg.m_52))
                v19(msg.at(60));
            break;
        case 9:
            if (check09134004(client, 0x80000007, msg.m_52))
                v23();
            break;
        case 6:
            v17(msg.at(56));
            break;
        case 7:
            v26(msg.at(92));
            break;
        }
        m_busy = 0;
    }
}

class S09138b04 {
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
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15();
    virtual void v16();
    virtual void v17(const CStubField &);
    int check09138aa4(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09138aa4");
    void handle(const CStubRequest &msg) __asm__("FUN_09138b04");
    char m_4[96];
    int m_busy;
};

void S09138b04::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check09138aa4(client, 0x80000000, msg.m_52))
                v7();
            break;
        case 8:
            v15();
            break;
        case 7:
            if (check09138aa4(client, 0x80000006, msg.m_52))
                v14(msg.at(72));
            break;
        case 10:
            v17(msg.at(76));
            break;
        case 9:
            if (check09138aa4(client, 0x80000007, msg.m_52))
                v16();
            break;
        case 3:
            if (check09138aa4(client, 0x80000003, msg.m_52))
                v10(msg.at(56));
            break;
        case 6:
            if (check09138aa4(client, 0x80000005, msg.m_52))
                v13(msg.at(68));
            break;
        case 1:
            if (check09138aa4(client, 0x80000001, msg.m_52))
                v8();
            break;
        case 5:
            if (check09138aa4(client, 0x80000004, msg.m_52))
                v12(msg.at(64));
            break;
        case 2:
            if (check09138aa4(client, 0x80000002, msg.m_52))
                v9();
            break;
        case 4:
            v11(msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S0913cf70 {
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
    virtual void v14();
    virtual void v15();
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &);
    virtual void v20();
    virtual void v21(const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23();
    virtual void v24(const CStubField &);
    virtual void v25();
    virtual void v26();
    virtual void v27(const CStubField &);
    virtual void v28();
    virtual void v29(const CStubField &);
    int check0913cf10(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0913cf10");
    void handle(const CStubRequest &msg) __asm__("FUN_0913cf70");
    char m_4[96];
    int m_busy;
};

void S0913cf70::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 3:
            v10();
            break;
        case 18:
            v28();
            break;
        case 8:
            v11();
            break;
        case 14:
            if (check0913cf10(client, 0x80000000, msg.m_52))
                v12(msg.at(56));
            break;
        case 0:
            v13();
            break;
        case 1:
            v14();
            break;
        case 4:
            v15();
            break;
        case 13:
            v16(msg.at(60));
            break;
        case 5:
            v17(msg.at(64));
            break;
        case 6:
            v18(msg.at(64));
            break;
        case 2:
            v20();
            break;
        case 16:
            v26();
            break;
        case 7:
            v19(msg.at(68), msg.at(64));
            break;
        case 17:
            v27(msg.at(88));
            break;
        case 19:
            v29(msg.at(92));
            break;
        case 10:
            v21(msg.at(56), msg.at(72), msg.at(76));
            break;
        case 11:
            v22(msg.at(80));
            break;
        case 12:
            v23();
            break;
        case 15:
            v25();
            break;
        case 9:
            v24(msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S09141d38 {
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
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09141d38");
    char m_4[96];
    int m_busy;
};

void S09141d38::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v14(msg.at(56));
            break;
        case 2:
            v15(msg.at(60), msg.at(64));
            break;
        case 0:
            v13();
            break;
        case 3:
            v16(msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S09145350 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49(const CStubField &);
    virtual void v50(const CStubField &);
    virtual void v51(const CStubField &);
    virtual void v52(const CStubField &);
    virtual void v53(const CStubField &);
    virtual void v54(const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56(const CStubField &);
    virtual void v57(const CStubField &);
    virtual void v58(const CStubField &);
    virtual void v59(const CStubField &);
    virtual void v60(const CStubField &);
    virtual void v61(const CStubField &);
    virtual void v62(const CStubField &);
    virtual void v63(const CStubField &);
    virtual void v64(const CStubField &);
    virtual void v65(const CStubField &);
    virtual void v66(const CStubField &);
    virtual void v67(const CStubField &);
    virtual void v68(const CStubField &);
    virtual void v69(const CStubField &);
    virtual void v70(const CStubField &);
    virtual void v71(const CStubField &);
    virtual void v72(const CStubField &);
    virtual void v73(const CStubField &);
    virtual void v74(const CStubField &);
    virtual void v75(const CStubField &, const CStubField &);
    virtual void v76(const CStubField &);
    virtual void v77(const CStubField &);
    virtual void v78(const CStubField &);
    virtual void v79(const CStubField &);
    virtual void v80(const CStubField &);
    virtual void v81(const CStubField &);
    virtual void v82(const CStubField &);
    virtual void v83(const CStubField &);
    virtual void v84(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v85(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v86(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v87(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v88(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v89(const CStubField &);
    virtual void v90(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09145350");
    char m_4[96];
    int m_busy;
};

void S09145350::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 40:
            v89(msg.m_data.at(92));
            break;
        case 33:
            v85(msg.m_data.at(72), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84));
            break;
        case 39:
            v88(msg.m_data.at(72), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84), msg.m_data.at(88));
            break;
        case 22:
            v74(msg.m_data.at(48));
            break;
        case 34:
            v86(msg.m_data.at(72), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84));
            break;
        case 38:
            v87(msg.m_data.at(72), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84));
            break;
        case 1:
            v53(msg.m_data.at(4));
            break;
        case 6:
            v54(msg.m_data.at(8));
            break;
        case 7:
            v55(msg.m_data.at(8));
            break;
        case 8:
            v56(msg.m_data.at(8));
            break;
        case 2:
            v57(msg.m_data.at(12));
            break;
        case 9:
            v58(msg.m_data.at(12));
            break;
        case 10:
            v59(msg.m_data.at(12));
            break;
        case 11:
            v60(msg.m_data.at(12));
            break;
        case 15:
            v64(msg.m_data.at(28));
            break;
        case 14:
            v63(msg.m_data.at(24));
            break;
        case 0:
            v49(msg.m_data.at(0));
            break;
        case 3:
            v50(msg.m_data.at(0));
            break;
        case 4:
            v51(msg.m_data.at(0));
            break;
        case 5:
            v52(msg.m_data.at(0));
            break;
        case 20:
            v72(msg.m_data.at(40));
            break;
        case 23:
            v75(msg.m_data.at(48), msg.m_data.at(52));
            break;
        case 41:
            v90(msg.m_data.at(96));
            break;
        case 24:
            v76(msg.m_data.at(28));
            break;
        case 25:
            v77(msg.m_data.at(28));
            break;
        case 26:
            v78(msg.m_data.at(28));
            break;
        case 27:
            v79(msg.m_data.at(28));
            break;
        case 28:
            v80(msg.m_data.at(28));
            break;
        case 29:
            v81(msg.m_data.at(28));
            break;
        case 30:
            v82(msg.m_data.at(28));
            break;
        case 31:
            v83(msg.m_data.at(28));
            break;
        case 32:
            v84(msg.m_data.at(72), msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84));
            break;
        case 13:
            v62(msg.m_data.at(20));
            break;
        case 12:
            v61(msg.m_data.at(16));
            break;
        case 16:
            v65(msg.m_data.at(32));
            break;
        case 17:
            v66(msg.m_data.at(32));
            break;
        case 35:
            v67(msg.m_data.at(32));
            break;
        case 37:
            v71(msg.m_data.at(32));
            break;
        case 18:
            v69(msg.m_data.at(36));
            break;
        case 19:
            v70(msg.m_data.at(36));
            break;
        case 21:
            v73(msg.m_data.at(44));
            break;
        case 36:
            v68(msg.m_data.at(32));
            break;
        }
        m_busy = 0;
    }
}

class S0914c5f0 {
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
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46(const CStubField &);
    virtual void v47(const CStubField &);
    virtual void v48(const CStubField &);
    virtual void v49(const CStubField &);
    virtual void v50();
    virtual void v51();
    virtual void v52(const CStubField &);
    virtual void v53(const CStubField &);
    virtual void v54(const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56(const CStubField &);
    virtual void v57(const CStubField &);
    virtual void v58(const CStubField &);
    virtual void v59(const CStubField &);
    virtual void v60(const CStubField &);
    virtual void v61(const CStubField &);
    virtual void v62(const CStubField &);
    virtual void v63(const CStubField &);
    virtual void v64(const CStubField &);
    virtual void v65(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0914c5f0");
    char m_4[96];
    int m_busy;
};

void S0914c5f0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 9:
            v50();
            break;
        case 10:
            v51();
            break;
        case 14:
            v55(msg.at(60));
            break;
        case 18:
            v59(msg.at(92));
            break;
        case 15:
            v56(msg.at(76));
            break;
        case 13:
            v54(msg.at(60));
            break;
        case 16:
            v57(msg.at(60));
            break;
        case 12:
            v53(msg.at(60));
            break;
        case 17:
            v58(msg.at(60));
            break;
        case 11:
            v52(msg.at(60));
            break;
        case 8:
            v49(msg.at(72));
            break;
        case 1:
            v42(msg.at(60));
            break;
        case 2:
            v43(msg.at(60));
            break;
        case 3:
            v44(msg.at(60));
            break;
        case 7:
            v48(msg.at(72));
            break;
        case 6:
            v47(msg.at(72));
            break;
        case 4:
            v45(msg.at(64));
            break;
        case 5:
            v46(msg.at(68));
            break;
        case 0:
            v41(msg.at(56));
            break;
        case 23:
            v64(msg.at(116));
            break;
        case 24:
            v65(msg.at(120));
            break;
        case 22:
            v63(msg.at(112));
            break;
        case 19:
            v60(msg.at(100));
            break;
        case 21:
            v62(msg.at(108));
            break;
        case 20:
            v61(msg.at(104));
            break;
        }
        m_busy = 0;
    }
}

class S09151138 {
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
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09151138");
    char m_4[96];
    int m_busy;
};

void S09151138::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v35(msg.at(96));
            break;
        case 0:
            v33(msg.at(88));
            break;
        case 1:
            v34(msg.at(92));
            break;
        case 7:
            v36(msg.at(100));
            break;
        case 8:
            v37(msg.at(104));
            break;
        case 13:
            v28(msg.at(72));
            break;
        case 12:
            v27(msg.at(68));
            break;
        case 6:
            v26(msg.at(64));
            break;
        case 11:
            v24(msg.at(56));
            break;
        case 5:
            v25(msg.at(60));
            break;
        case 14:
            v38(msg.at(68));
            break;
        case 4:
            v30(msg.at(76));
            break;
        case 10:
            v32(msg.at(84));
            break;
        case 9:
            v29(msg.at(56));
            break;
        case 3:
            v31(msg.at(80));
            break;
        }
        m_busy = 0;
    }
}

class S0915603c {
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
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39(const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0915603c");
    char m_4[96];
    int m_busy;
};

void S0915603c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v27(msg.m_data.at(0));
            break;
        case 5:
            v32(msg.m_data.at(96));
            break;
        case 4:
            v31(msg.m_data.at(32));
            break;
        case 17:
            v44(msg.m_data.at(196));
            break;
        case 1:
            v28(msg.m_data.at(16));
            break;
        case 15:
            v42(msg.m_data.at(188));
            break;
        case 3:
            v30(msg.m_data.at(28));
            break;
        case 2:
            v29(msg.m_data.at(20));
            break;
        case 14:
            v41(msg.m_data.at(184));
            break;
        case 16:
            v43(msg.m_data.at(192));
            break;
        case 13:
            v40(msg.m_data.at(180));
            break;
        case 12:
            v39(msg.m_data.at(176));
            break;
        case 7:
            v35(msg.m_data.at(160));
            break;
        case 9:
            v36(msg.m_data.at(164));
            break;
        case 8:
            v34(msg.m_data.at(156));
            break;
        case 11:
            v38(msg.m_data.at(172));
            break;
        case 10:
            v37(msg.m_data.at(168));
            break;
        case 6:
            v33(msg.m_data.at(144));
            break;
        }
        m_busy = 0;
    }
}

class S0915a178 {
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
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0915a178");
    char m_4[96];
    int m_busy;
};

void S0915a178::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 11:
            v20(msg.at(56));
            break;
        case 0:
            v22(msg.at(64));
            break;
        case 13:
            v26(msg.at(68));
            break;
        case 9:
            v32(msg.at(72));
            break;
        case 10:
            v33(msg.at(72));
            break;
        case 6:
            v29(msg.at(72));
            break;
        case 7:
            v30(msg.at(72));
            break;
        case 8:
            v31(msg.at(72));
            break;
        case 5:
            v28(msg.at(72));
            break;
        case 12:
            v27(msg.at(72));
            break;
        case 3:
            v24(msg.at(60));
            break;
        case 2:
            v23(msg.at(60));
            break;
        case 1:
            v21(msg.at(60));
            break;
        case 4:
            v25(msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S0915ce84 {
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
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &, const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0915ce84");
    char m_4[96];
    int m_busy;
};

void S0915ce84::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 10:
            v30(msg.at(80), msg.at(84));
            break;
        case 13:
            v33(msg.at(88), msg.at(84));
            break;
        case 6:
            v29(msg.at(80));
            break;
        case 12:
            v32(msg.at(88));
            break;
        case 0:
            v20(msg.at(56));
            break;
        case 1:
            v22(msg.at(64));
            break;
        case 2:
            v23(msg.at(64));
            break;
        case 7:
            v21(msg.at(60));
            break;
        case 3:
            v24(msg.at(68));
            break;
        case 4:
            v25(msg.at(68));
            break;
        case 9:
            v27(msg.at(76));
            break;
        case 8:
            v26(msg.at(72));
            break;
        case 5:
            v28(msg.at(80));
            break;
        case 11:
            v31(msg.at(88));
            break;
        }
        m_busy = 0;
    }
}

class S09163b0c {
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
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &);
    virtual void v29(const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09163b0c");
    char m_4[96];
    int m_busy;
};

void S09163b0c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            v36(msg.at(60));
            break;
        case 6:
            v37(msg.at(64));
            break;
        case 8:
            v39(msg.at(64));
            break;
        case 7:
            v38(msg.at(64));
            break;
        case 14:
            v34(msg.at(56));
            break;
        case 4:
            v35(msg.at(56));
            break;
        case 10:
            v30(msg.at(56));
            break;
        case 9:
            v29(msg.at(56));
            break;
        case 13:
            v33(msg.at(56));
            break;
        case 0:
            v25(msg.at(56));
            break;
        case 3:
            v28(msg.at(56));
            break;
        case 12:
            v32(msg.at(56));
            break;
        case 1:
            v26(msg.at(56));
            break;
        case 11:
            v31(msg.at(56));
            break;
        case 2:
            v27(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S091681e8 {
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
    virtual void v26(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v29(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091681e8");
    char m_4[96];
    int m_busy;
};

void S091681e8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 10:
            v30(msg.at(88));
            break;
        case 8:
            v36(msg.at(112));
            break;
        case 1:
            v27(msg.at(72));
            break;
        case 3:
            v29(msg.at(64), msg.at(66), msg.at(60), msg.at(68));
            break;
        case 0:
            v26(msg.at(56), msg.at(60), msg.at(64), msg.at(66), msg.at(68), msg.at(70));
            break;
        case 7:
            v35(msg.at(108));
            break;
        case 4:
            v31(msg.at(92));
            break;
        case 6:
            v34(msg.at(104));
            break;
        case 5:
            v32(msg.at(96));
            break;
        case 9:
            v33(msg.at(100));
            break;
        case 2:
            v28(msg.at(76), msg.at(64), msg.at(66), msg.at(80), msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S0916cc18 {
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
    virtual void v29();
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &, const CStubField &, const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &, const CStubField &);
    virtual void v34(const CStubField &, const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &, const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39(const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0916cc18");
    char m_4[96];
    int m_busy;
};

void S0916cc18::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v40(msg.at(94));
            break;
        case 8:
            v34(msg.at(76), msg.at(80));
            break;
        case 2:
            v42(msg.at(98));
            break;
        case 3:
            v37(msg.at(88), msg.at(80));
            break;
        case 10:
            v36(msg.at(84));
            break;
        case 9:
            v35(msg.at(72));
            break;
        case 12:
            v39(msg.at(92));
            break;
        case 7:
            v33(msg.at(76), msg.at(80));
            break;
        case 11:
            v38(msg.at(72));
            break;
        case 4:
            v30(msg.at(56));
            break;
        case 1:
            v41(msg.at(96));
            break;
        case 6:
            v32(msg.at(72));
            break;
        case 5:
            v31(msg.at(60), msg.at(64), msg.at(68));
            break;
        }
        m_busy = 0;
    }
}

class S09176be8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &);
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15();
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    int check09176b88(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_09176b88");
    void handle(const CStubRequest &msg) __asm__("FUN_09176be8");
    char m_4[96];
    int m_busy;
};

void S09176be8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v5(msg.at(60));
            break;
        case 9:
            if (check09176b88(client, 0x80000002, msg.m_52))
                v22();
            break;
        case 8:
            v7(msg.at(68));
            break;
        case 6:
            v19(msg.at(92));
            break;
        case 2:
            v6(msg.at(64));
            break;
        case 7:
            v16(msg.at(88));
            break;
        case 20:
            v24();
            break;
        case 19:
            v23();
            break;
        case 3:
            v13(msg.at(84));
            break;
        case 14:
            v8(msg.at(72));
            break;
        case 4:
            v10(msg.at(80));
            break;
        case 5:
            v9(msg.at(76));
            break;
        case 16:
            if (check09176b88(client, 0x80000008, msg.m_52))
                v20(msg.at(92));
            break;
        case 15:
            if (check09176b88(client, 0x80000007, msg.m_52))
                v17(msg.at(88));
            break;
        case 12:
            if (check09176b88(client, 0x80000005, msg.m_52))
                v14(msg.at(84));
            break;
        case 10:
            if (check09176b88(client, 0x80000006, msg.m_52))
                v11(msg.at(80));
            break;
        case 18:
            if (check09176b88(client, 0x80000004, msg.m_52))
                v21();
            break;
        case 17:
            if (check09176b88(client, 0x80000003, msg.m_52))
                v18();
            break;
        case 13:
            if (check09176b88(client, 0x80000001, msg.m_52))
                v15();
            break;
        case 11:
            if (check09176b88(client, 0x80000000, msg.m_52))
                v12();
            break;
        case 0:
            v4(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S0917a668 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const CStubField &);
    virtual void v5(const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &, const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &);
    int check0917a608(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0917a608");
    void handle(const CStubRequest &msg) __asm__("FUN_0917a668");
    char m_4[96];
    int m_busy;
};

void S0917a668::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v4(msg.m_data.at(0));
            break;
        case 3:
            v7(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 14:
            if (check0917a608(client, 0x80000005, msg.m_52))
                v17(msg.m_data.at(40));
            break;
        case 16:
            if (check0917a608(client, 0x80000007, msg.m_52))
                v21(msg.m_data.at(40));
            break;
        case 15:
            if (check0917a608(client, 0x80000006, msg.m_52))
                v19(msg.m_data.at(40));
            break;
        case 8:
            if (check0917a608(client, 0x80000004, msg.m_52))
                v14(msg.m_data.at(36));
            break;
        case 5:
            if (check0917a608(client, 0x80000002, msg.m_52))
                v9(msg.m_data.at(40));
            break;
        case 17:
            if (check0917a608(client, 0x80000008, msg.m_52))
                v23(msg.m_data.at(40));
            break;
        case 18:
            v11(msg.m_data.at(36));
            break;
        case 10:
            v16(msg.m_data.at(40), msg.m_data.at(72));
            break;
        case 12:
            v20(msg.m_data.at(40), msg.m_data.at(72));
            break;
        case 11:
            v18(msg.m_data.at(40), msg.m_data.at(72));
            break;
        case 9:
            v15(msg.m_data.at(36), msg.m_data.at(68));
            break;
        case 2:
            v6(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(44));
            break;
        case 4:
            v8(msg.m_data.at(40), msg.m_data.at(36), msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 13:
            v22(msg.m_data.at(40), msg.m_data.at(72));
            break;
        case 1:
            v5(msg.m_data.at(32), msg.m_data.at(36));
            break;
        case 7:
            v13(msg.m_data.at(36), msg.m_data.at(64));
            break;
        case 6:
            v10(msg.m_data.at(36), msg.m_data.at(60));
            break;
        case 19:
            v12(msg.m_data.at(36));
            break;
        }
        m_busy = 0;
    }
}

class S0917dad4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &, const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0917dad4");
    char m_4[96];
    int m_busy;
};

void S0917dad4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v7(msg.m_data.at(4), msg.m_data.at(5), msg.m_data.at(6), msg.m_data.at(7), msg.m_data.at(8));
            break;
        case 13:
            v19(msg.m_data.at(64));
            break;
        case 14:
            v20(msg.m_data.at(68), msg.m_data.at(64));
            break;
        case 2:
            v8(msg.m_data.at(12), msg.m_data.at(16), msg.m_data.at(20));
            break;
        case 16:
            v22(msg.m_data.at(72));
            break;
        case 15:
            v21(msg.m_data.at(72));
            break;
        case 0:
            v6(msg.m_data.at(0));
            break;
        case 4:
            v10(msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 8:
            v14(msg.m_data.at(60));
            break;
        case 6:
            v12(msg.m_data.at(60));
            break;
        case 7:
            v13(msg.m_data.at(60));
            break;
        case 12:
            v15(msg.m_data.at(60));
            break;
        case 11:
            v18(msg.m_data.at(60));
            break;
        case 10:
            v17(msg.m_data.at(60));
            break;
        case 9:
            v16(msg.m_data.at(60));
            break;
        case 5:
            v11(msg.m_data.at(60));
            break;
        case 3:
            v9(msg.m_data.at(24), msg.m_data.at(28), msg.m_data.at(32), msg.m_data.at(36), msg.m_data.at(40), msg.m_data.at(44), msg.m_data.at(48));
            break;
        }
        m_busy = 0;
    }
}

class S09180d28 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09180d28");
    char m_4[96];
    int m_busy;
};

void S09180d28::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        if (msg.m_id == 0)
            v5(msg.at(56), msg.at(57), msg.at(58), msg.at(60));
        m_busy = 0;
    }
}

class S09182810 {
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
    virtual void v29();
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &, const CStubField &);
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37(const CStubField &, const CStubField &);
    virtual void v38(const CStubField &);
    virtual void v39(const CStubField &, const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46(const CStubField &, const CStubField &);
    virtual void v47(const CStubField &, const CStubField &);
    virtual void v48(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v49(const CStubField &);
    virtual void v50(const CStubField &);
    virtual void v51(const CStubField &);
    virtual void v52(const CStubField &, const CStubField &);
    virtual void v53(const CStubField &);
    virtual void v54(const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56(const CStubField &);
    virtual void v57();
    virtual void v58();
    virtual void v59(const CStubField &);
    int check091827b0(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091827b0");
    void handle(const CStubRequest &msg) __asm__("FUN_09182810");
    char m_4[96];
    int m_busy;
};

void S09182810::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 17:
            v54(msg.m_data.at(8));
            break;
        case 26:
            if (check091827b0(client, 0x80000002, msg.m_52))
                v56(msg.m_data.at(8));
            break;
        case 12:
            if (check091827b0(client, 0x80000000, msg.m_52))
                v48(msg.m_data.at(8), msg.m_data.at(104), msg.m_data.at(108), msg.m_data.at(112));
            break;
        case 14:
            v45(msg.m_data.at(64));
            break;
        case 28:
            v58();
            break;
        case 4:
            v47(msg.m_data.at(32), msg.m_data.at(40));
            break;
        case 19:
            v31(msg.m_data.at(4));
            break;
        case 7:
            v49(msg.m_data.at(116));
            break;
        case 27:
            v57();
            break;
        case 3:
            v46(msg.m_data.at(32), msg.m_data.at(40));
            break;
        case 2:
            v35();
            break;
        case 18:
            v33();
            break;
        case 29:
            if (check091827b0(client, 0x80000006, msg.m_52))
                v59(msg.m_data.at(140));
            break;
        case 5:
            v34();
            break;
        case 6:
            v37(msg.m_data.at(20), msg.m_data.at(24));
            break;
        case 16:
            v39(msg.m_data.at(32), msg.m_data.at(40));
            break;
        case 9:
            v42(msg.m_data.at(52));
            break;
        case 15:
            v30(msg.m_data.at(0));
            break;
        case 0:
            v32(msg.m_data.at(8), msg.m_data.at(16));
            break;
        case 25:
            v53(msg.m_data.at(132));
            break;
        case 21:
            v40(msg.m_data.at(44));
            break;
        case 22:
            v44(msg.m_data.at(60));
            break;
        case 24:
            if (check091827b0(client, 0x80000004, msg.m_52))
                v52(msg.m_data.at(8), msg.m_data.at(128));
            break;
        case 11:
            v43(msg.m_data.at(56));
            break;
        case 8:
            v41(msg.m_data.at(48));
            break;
        case 10:
            v51(msg.m_data.at(124));
            break;
        case 23:
            v50(msg.m_data.at(120));
            break;
        case 13:
            v38(msg.m_data.at(28));
            break;
        case 20:
            v55(msg.m_data.at(136));
            break;
        case 1:
            v36();
            break;
        }
        m_busy = 0;
    }
}

class S09188658 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9();
    void handle(const CStubRequest &msg) __asm__("FUN_09188658");
    char m_4[96];
    int m_busy;
};

void S09188658::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v8(msg.at(60));
            break;
        case 2:
            v9();
            break;
        case 0:
            v7(msg.at(56), msg.at(60));
            break;
        }
        m_busy = 0;
    }
}

class S0918c8ac {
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
    virtual void v10(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &);
    virtual void v12(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0918c8ac");
    char m_4[96];
    int m_busy;
};

void S0918c8ac::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v9(msg.at(56));
            break;
        case 3:
            v12(msg.at(68));
            break;
        case 2:
            v11(msg.at(88), msg.at(96));
            break;
        case 1:
            v10(msg.at(60), msg.at(68), msg.at(76), msg.at(80), msg.at(84));
            break;
        }
        m_busy = 0;
    }
}

class S0918f368 {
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
    virtual void v22(const CStubField &, const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v25(const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(const CStubField &, const CStubField &, const CStubField &);
    virtual void v35(const CStubField &, const CStubField &);
    virtual void v36();
    virtual void v37();
    virtual void v38(const CStubField &);
    int check0918f308(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0918f308");
    void handle(const CStubRequest &msg) __asm__("FUN_0918f368");
    char m_4[96];
    int m_busy;
};

void S0918f368::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check0918f308(client, 0x80000000, msg.m_52))
                v24(msg.m_data.at(16), msg.m_data.at(24), msg.m_data.at(28), msg.m_data.at(32));
            break;
        case 11:
            v33();
            break;
        case 9:
            v31();
            break;
        case 5:
            v27(msg.m_data.at(76), msg.m_data.at(80), msg.m_data.at(84), msg.m_data.at(16), msg.m_data.at(24));
            break;
        case 1:
            v25(msg.m_data.at(36));
            break;
        case 3:
            v23(msg.m_data.at(12));
            break;
        case 4:
            v26(msg.m_data.at(12));
            break;
        case 12:
            v34(msg.m_data.at(0), msg.m_data.at(8), msg.m_data.at(88));
            break;
        case 7:
            v29();
            break;
        case 2:
            v22(msg.m_data.at(0), msg.m_data.at(8));
            break;
        case 16:
            v38(msg.m_data.at(92));
            break;
        case 13:
            v35(msg.m_data.at(0), msg.m_data.at(8));
            break;
        case 10:
            v32();
            break;
        case 8:
            v30();
            break;
        case 14:
            v36();
            break;
        case 15:
            v37();
            break;
        case 6:
            v28();
            break;
        }
        m_busy = 0;
    }
}

class S0919477c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0919477c");
    char m_4[96];
    int m_busy;
};

void S0919477c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v8(msg.at(64));
            break;
        case 0:
            v7(msg.at(56), msg.at(60));
            break;
        case 2:
            v9(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S09199d44 {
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
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09199d44");
    char m_4[96];
    int m_busy;
};

void S09199d44::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 1:
            v10();
            break;
        case 0:
            v9();
            break;
        case 3:
            v12(msg.at(60));
            break;
        case 2:
            v11(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S0919b7e8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    virtual void v6(const CStubField &, const CStubField &);
    virtual void v7(const CStubField &, const CStubField &, const CStubField &);
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &, const CStubField &, const CStubField &);
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19();
    virtual void v20();
    virtual void v21(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_0919b7e8");
    char m_4[96];
    int m_busy;
};

void S0919b7e8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 12:
            v17(msg.m_data.at(88));
            break;
        case 13:
            v18(msg.m_data.at(88));
            break;
        case 15:
            v20();
            break;
        case 14:
            v19();
            break;
        case 7:
            v12(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 3:
            v8(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 1:
            v6(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 9:
            v14(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(52));
            break;
        case 5:
            v10(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 11:
            v16(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(52));
            break;
        case 16:
            v21(msg.m_data.at(92));
            break;
        case 6:
            v11(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(36));
            break;
        case 2:
            v7(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(16));
            break;
        case 0:
            v5(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(12));
            break;
        case 8:
            v13(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(52), msg.m_data.at(56));
            break;
        case 4:
            v9(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(32));
            break;
        case 10:
            v15(msg.m_data.at(0), msg.m_data.at(4), msg.m_data.at(52), msg.m_data.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S0919cdbc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    void handle(const CStubRequest &msg) __asm__("FUN_0919cdbc");
    char m_4[96];
    int m_busy;
};

void S0919cdbc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v7();
            break;
        case 1:
            v6();
            break;
        case 0:
            v5();
            break;
        }
        m_busy = 0;
    }
}

class S0919eba4 {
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
    virtual void v14(const CStubField &);
    virtual void v15();
    virtual void v16(const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &, const CStubField &, const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &, const CStubField &);
    virtual void v24();
    virtual void v25();
    int check0919eb44(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_0919eb44");
    void handle(const CStubRequest &msg) __asm__("FUN_0919eba4");
    char m_4[96];
    int m_busy;
};

void S0919eba4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 6:
            if (check0919eb44(client, 0x80000008, msg.m_52))
                v20(msg.at(68));
            break;
        case 0:
            if (check0919eb44(client, 0x80000007, msg.m_52))
                v14(msg.at(56));
            break;
        case 11:
            v25();
            break;
        case 9:
            if (check0919eb44(client, 0x8000000b, msg.m_52))
                v24();
            break;
        case 8:
            if (check0919eb44(client, 0x8000000a, msg.m_52))
                v23(msg.at(100), msg.at(104), msg.at(108));
            break;
        case 7:
            if (check0919eb44(client, 0x80000009, msg.m_52))
                v15();
            break;
        case 3:
            if (check0919eb44(client, 0x80000005, msg.m_52))
                v18();
            break;
        case 2:
            if (check0919eb44(client, 0x80000003, msg.m_52))
                v16(msg.at(56));
            break;
        case 10:
            v22(msg.at(96));
            break;
        case 5:
            v21(msg.at(84), msg.at(88), msg.at(92));
            break;
        case 1:
            if (check0919eb44(client, 0x80000004, msg.m_52))
                v17(msg.at(60));
            break;
        case 4:
            if (check0919eb44(client, 0x80000006, msg.m_52))
                v19(msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S091a2bec {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(const CStubField &, const CStubField &);
    virtual void v9(const CStubField &, const CStubField &, const CStubField &);
    virtual void v10(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091a2bec");
    char m_4[96];
    int m_busy;
};

void S091a2bec::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v8(msg.at(56), msg.at(60));
            break;
        case 1:
            v9(msg.at(64), msg.at(68), msg.at(70));
            break;
        case 2:
            v10(msg.at(72), msg.at(76), msg.at(80));
            break;
        }
        m_busy = 0;
    }
}

class S091a6bc8 {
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
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    virtual void v13(const CStubField &, const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &, const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &);
    virtual void v17(const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    int check091a6b68(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091a6b68");
    void handle(const CStubRequest &msg) __asm__("FUN_091a6bc8");
    char m_4[96];
    int m_busy;
};

void S091a6bc8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            if (check091a6b68(client, 0x80000005, msg.m_52))
                v16(msg.at(72), msg.at(76));
            break;
        case 4:
            if (check091a6b68(client, 0x80000004, msg.m_52))
                v15(msg.at(56));
            break;
        case 0:
            if (check091a6b68(client, 0x80000000, msg.m_52))
                v11(msg.at(56));
            break;
        case 10:
            if (check091a6b68(client, 0x8000000a, msg.m_52))
                v21(msg.at(96));
            break;
        case 2:
            if (check091a6b68(client, 0x80000002, msg.m_52))
                v13(msg.at(60), msg.at(64), msg.at(68));
            break;
        case 6:
            if (check091a6b68(client, 0x80000006, msg.m_52))
                v17(msg.at(80));
            break;
        case 8:
            if (check091a6b68(client, 0x80000008, msg.m_52))
                v19(msg.at(88));
            break;
        case 1:
            if (check091a6b68(client, 0x80000001, msg.m_52))
                v12(msg.at(56));
            break;
        case 9:
            if (check091a6b68(client, 0x80000009, msg.m_52))
                v20(msg.at(92));
            break;
        case 7:
            if (check091a6b68(client, 0x80000007, msg.m_52))
                v18(msg.at(84));
            break;
        case 3:
            if (check091a6b68(client, 0x80000003, msg.m_52))
                v14(msg.at(60), msg.at(64), msg.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S091b21d8 {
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
    virtual void v25(const CStubField &, const CStubField &);
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(const CStubField &, const CStubField &);
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34();
    virtual void v35();
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &, const CStubField &, const CStubField &);
    virtual void v39(const CStubField &, const CStubField &, const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41();
    virtual void v42(const CStubField &, const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46(const CStubField &);
    virtual void v47();
    virtual void v48();
    virtual void v49(const CStubField &);
    virtual void v50(const CStubField &);
    int check091b2178(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091b2178");
    void handle(const CStubRequest &msg) __asm__("FUN_091b21d8");
    char m_4[96];
    int m_busy;
};

void S091b21d8::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 24:
            if (check091b2178(client, 0x80000013, msg.m_52))
                v26();
            break;
        case 11:
            if (check091b2178(client, 0x80000008, msg.m_52))
                v28();
            break;
        case 3:
            if (check091b2178(client, 0x80000005, msg.m_52))
                v30(msg.m_data.at(16));
            break;
        case 19:
            v45(msg.m_data.at(120));
            break;
        case 17:
            v43(msg.m_data.at(64));
            break;
        case 16:
            v42(msg.m_data.at(56), msg.m_data.at(60));
            break;
        case 15:
            if (check091b2178(client, 0x8000000c, msg.m_52))
                v39(msg.m_data.at(40), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 0:
            if (check091b2178(client, 0x80000000, msg.m_52))
                v29(msg.m_data.at(8), msg.m_data.at(12));
            break;
        case 21:
            if (check091b2178(client, 0x80000011, msg.m_52))
                v47();
            break;
        case 18:
            v44(msg.m_data.at(92));
            break;
        case 4:
            if (check091b2178(client, 0x80000004, msg.m_52))
                v31(msg.m_data.at(20));
            break;
        case 6:
            if (check091b2178(client, 0x80000002, msg.m_52))
                v35();
            break;
        case 23:
            v49(msg.m_data.at(128));
            break;
        case 9:
            if (check091b2178(client, 0x80000006, msg.m_52))
                v25(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 10:
            if (check091b2178(client, 0x80000007, msg.m_52))
                v27();
            break;
        case 12:
            if (check091b2178(client, 0x80000009, msg.m_52))
                v38(msg.m_data.at(40), msg.m_data.at(44), msg.m_data.at(48));
            break;
        case 13:
            if (check091b2178(client, 0x8000000a, msg.m_52))
                v41();
            break;
        case 8:
            v37(msg.m_data.at(36));
            break;
        case 22:
            if (check091b2178(client, 0x80000012, msg.m_52))
                v48();
            break;
        case 25:
            v50(msg.m_data.at(132));
            break;
        case 7:
            if (check091b2178(client, 0x80000001, msg.m_52))
                v36(msg.m_data.at(32));
            break;
        case 5:
            if (check091b2178(client, 0x80000003, msg.m_52))
                v34();
            break;
        case 14:
            if (check091b2178(client, 0x8000000b, msg.m_52))
                v46(msg.m_data.at(124));
            break;
        case 1:
            v32(msg.m_data.at(24));
            break;
        case 2:
            v33(msg.m_data.at(28));
            break;
        case 20:
            v40(msg.m_data.at(52));
            break;
        }
        m_busy = 0;
    }
}

class S091b8004 {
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
    virtual void v10(const CStubField &, const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091b8004");
    char m_4[96];
    int m_busy;
};

void S091b8004::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v10(msg.at(56), msg.at(60));
            break;
        case 2:
            v12(msg.at(72));
            break;
        case 1:
            v11(msg.at(64));
            break;
        }
        m_busy = 0;
    }
}

class S091bbd60 {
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
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &);
    virtual void v24(const CStubField &);
    int check091bbd00(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091bbd00");
    void handle(const CStubRequest &msg) __asm__("FUN_091bbd60");
    char m_4[96];
    int m_busy;
};

void S091bbd60::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check091bbd00(client, 0x80000000, msg.m_52))
                v19(msg.at(60), msg.at(64), msg.at(68), msg.at(72), msg.at(76));
            break;
        case 1:
            if (check091bbd00(client, 0x80000004, msg.m_52))
                v20(msg.at(80));
            break;
        case 5:
            if (check091bbd00(client, 0x80000005, msg.m_52))
                v24(msg.at(96));
            break;
        case 6:
            if (check091bbd00(client, 0x80000006, msg.m_52))
                v18(msg.at(56));
            break;
        case 2:
            if (check091bbd00(client, 0x80000001, msg.m_52))
                v23(msg.at(92));
            break;
        case 4:
            if (check091bbd00(client, 0x80000003, msg.m_52))
                v21(msg.at(84));
            break;
        case 3:
            if (check091bbd00(client, 0x80000002, msg.m_52))
                v22(msg.at(88));
            break;
        }
        m_busy = 0;
    }
}

class S091beb60 {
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
    virtual void v29();
    virtual void v30(const CStubField &, const CStubField &);
    virtual void v31(const CStubField &, const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34(const CStubField &);
    virtual void v35(const CStubField &);
    virtual void v36(const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &, const CStubField &);
    virtual void v39(const CStubField &);
    virtual void v40(const CStubField &, const CStubField &);
    virtual void v41(const CStubField &);
    virtual void v42(const CStubField &, const CStubField &);
    virtual void v43(const CStubField &);
    virtual void v44(const CStubField &, const CStubField &);
    virtual void v45(const CStubField &);
    virtual void v46();
    virtual void v47();
    void handle(const CStubRequest &msg) __asm__("FUN_091beb60");
    char m_4[96];
    int m_busy;
};

void S091beb60::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 5:
            v36(msg.m_data.at(32));
            break;
        case 6:
            v37(msg.m_data.at(36));
            break;
        case 15:
            v45(msg.m_data.at(36));
            break;
        case 11:
            v42(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 13:
            v43(msg.m_data.at(72));
            break;
        case 14:
            v44(msg.m_data.at(76), msg.m_data.at(80));
            break;
        case 1:
            v31(msg.m_data.at(8), msg.m_data.at(12));
            break;
        case 0:
            v30(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 9:
            v40(msg.m_data.at(16), msg.m_data.at(64));
            break;
        case 3:
            v33(msg.m_data.at(20));
            break;
        case 10:
            v41(msg.m_data.at(68));
            break;
        case 4:
            v35(msg.m_data.at(28));
            break;
        case 8:
            v39(msg.m_data.at(48));
            break;
        case 7:
            v38(msg.m_data.at(40), msg.m_data.at(44));
            break;
        case 12:
            v34(msg.m_data.at(24));
            break;
        case 16:
            v46();
            break;
        case 17:
            v47();
            break;
        case 2:
            v32(msg.m_data.at(16));
            break;
        }
        m_busy = 0;
    }
}

class S091c3880 {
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
    virtual void v12(const CStubField &, const CStubField &);
    virtual void v13(const CStubField &, const CStubField &);
    virtual void v14(const CStubField &, const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16();
    virtual void v17(const CStubField &, const CStubField &, const CStubField &);
    virtual void v18();
    virtual void v19(const CStubField &, const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v20();
    virtual void v21(const CStubField &);
    int check091c3820(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091c3820");
    void handle(const CStubRequest &msg) __asm__("FUN_091c3880");
    char m_4[96];
    int m_busy;
};

void S091c3880::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 8:
            v20();
            break;
        case 6:
            v18();
            break;
        case 7:
            if (check091c3820(client, 0x80000004, msg.m_52))
                v19(msg.at(112), msg.at(116), msg.at(120), msg.at(88), msg.at(92));
            break;
        case 5:
            if (check091c3820(client, 0x80000003, msg.m_52))
                v17(msg.at(84), msg.at(88), msg.at(92));
            break;
        case 9:
            if (check091c3820(client, 0x80000005, msg.m_52))
                v21(msg.at(124));
            break;
        case 2:
            if (check091c3820(client, 0x80000000, msg.m_52))
                v15(msg.at(80));
            break;
        case 3:
            if (check091c3820(client, 0x80000000, msg.m_52))
                v16();
            break;
        case 1:
            if (check091c3820(client, 0x80000000, msg.m_52))
                v14(msg.at(56), msg.at(76));
            break;
        case 4:
            if (check091c3820(client, 0x80000001, msg.m_52))
                v12(msg.at(56), msg.at(60));
            break;
        case 0:
            if (check091c3820(client, 0x80000001, msg.m_52))
                v13(msg.at(64), msg.at(72));
            break;
        }
        m_busy = 0;
    }
}

class S091c61b0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const CStubField &);
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_091c61b0");
    char m_4[96];
    int m_busy;
};

void S091c61b0::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            v7(msg.at(60));
            break;
        case 2:
            v8(msg.at(60));
            break;
        case 1:
            v6(msg.at(56));
            break;
        }
        m_busy = 0;
    }
}

class S091cad5c {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(const CStubField &, const CStubField &, const CStubField &);
    virtual void v9(const CStubField &);
    int check091cacfc(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091cacfc");
    void handle(const CStubRequest &msg) __asm__("FUN_091cad5c");
    char m_4[96];
    int m_busy;
};

void S091cad5c::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            if (check091cacfc(client, 0x80000004, msg.m_52))
                v8(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 3:
            v9(msg.at(68));
            break;
        case 1:
            if (check091cacfc(client, 0x80000000, msg.m_52))
                v6();
            break;
        case 0:
            if (check091cacfc(client, 0x80000001, msg.m_52))
                v7();
            break;
        }
        m_busy = 0;
    }
}

class S091ccda4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const CStubField &, const CStubField &, const CStubField &);
    virtual void v6();
    virtual void v7(const CStubField &, const CStubField &);
    virtual void v8();
    virtual void v9();
    int check091ccd44(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091ccd44");
    void handle(const CStubRequest &msg) __asm__("FUN_091ccda4");
    char m_4[96];
    int m_busy;
};

void S091ccda4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check091ccd44(client, 0x80000000, msg.m_52))
                v5(msg.at(56), msg.at(60), msg.at(64));
            break;
        case 2:
            if (check091ccd44(client, 0x80000002, msg.m_52))
                v8();
            break;
        case 1:
            if (check091ccd44(client, 0x80000001, msg.m_52))
                v7(msg.at(68), msg.at(72));
            break;
        case 3:
            if (check091ccd44(client, 0x80000003, msg.m_52))
                v6();
            break;
        case 4:
            if (check091ccd44(client, 0x80000004, msg.m_52))
                v9();
            break;
        }
        m_busy = 0;
    }
}

class S091cf0c4 {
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
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13();
    int check091cf064(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_091cf064");
    void handle(const CStubRequest &msg) __asm__("FUN_091cf0c4");
    char m_4[96];
    int m_busy;
};

void S091cf0c4::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 0:
            if (check091cf064(client, 0x80000002, msg.m_52))
                v10();
            break;
        case 3:
            if (check091cf064(client, 0x80000005, msg.m_52))
                v13();
            break;
        case 1:
            v11(msg.at(56));
            break;
        case 2:
            v12();
            break;
        }
        m_busy = 0;
    }
}

class S09217768 {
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
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &);
    void handle(const CStubRequest &msg) __asm__("FUN_09217768");
    char m_4[96];
    int m_busy;
};

void S09217768::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 2:
            v13();
            break;
        case 5:
            v14(msg.at(60));
            break;
        case 1:
            v12(msg.at(56));
            break;
        case 3:
            v15(msg.at(64));
            break;
        case 4:
            v16(msg.at(68), msg.at(72), msg.at(76));
            break;
        case 0:
            v11();
            break;
        }
        m_busy = 0;
    }
}

class S084c55fc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const CStubField &);
    virtual void v8(const CStubField &);
    virtual void v9(const CStubField &, const CStubField &);
    virtual void v10(const CStubField &);
    virtual void v11(const CStubField &);
    virtual void v12();
    virtual void v13(const CStubField &);
    virtual void v14(const CStubField &);
    virtual void v15(const CStubField &);
    virtual void v16(const CStubField &, const CStubField &, const CStubField &);
    virtual void v17(const CStubField &, const CStubField &, const CStubField &);
    virtual void v18(const CStubField &);
    virtual void v19(const CStubField &);
    virtual void v20(const CStubField &);
    virtual void v21(const CStubField &);
    virtual void v22(const CStubField &);
    virtual void v23(const CStubField &, const CStubField &);
    virtual void v24(const CStubField &, const CStubField &);
    virtual void v25(const CStubField &, const CStubField &, const CStubField &);
    virtual void v26(const CStubField &);
    virtual void v27(const CStubField &);
    virtual void v28();
    virtual void v29();
    virtual void v30(const CStubField &);
    virtual void v31(const CStubField &, const CStubField &);
    virtual void v32(const CStubField &);
    virtual void v33(const CStubField &);
    virtual void v34();
    virtual void v35(const CStubField &, const CStubField &);
    virtual void v36(const CStubField &, const CStubField &);
    virtual void v37(const CStubField &);
    virtual void v38(const CStubField &, const CStubField &, const CStubField &);
    virtual void v39(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v40(const CStubField &);
    virtual void v41(const CStubField &, const CStubField &);
    virtual void v42(const CStubField &);
    virtual void v43(const CStubField &, const CStubField &, const CStubField &);
    virtual void v44();
    virtual void v45();
    virtual void v46(const CStubField &);
    virtual void v47(const CStubField &, const CStubField &);
    virtual void v48(const CStubField &, const CStubField &);
    virtual void v49(const CStubField &, const CStubField &);
    virtual void v50(const CStubField &, const CStubField &, const CStubField &);
    virtual void v51(const CStubField &, const CStubField &, const CStubField &, const CStubField &);
    virtual void v52(const CStubField &, const CStubField &, const CStubField &);
    virtual void v53(const CStubField &, const CStubField &);
    virtual void v54(const CStubField &, const CStubField &);
    virtual void v55(const CStubField &);
    virtual void v56(const CStubField &);
    virtual void v57(const CStubField &, const CStubField &);
    virtual void v58(const CStubField &, const CStubField &, const CStubField &);
    virtual void v59();
    int check084c559c(const CHBStubClient &client, unsigned id, int n) __asm__("FUN_084c559c");
    void handle(const CStubRequest &msg) __asm__("FUN_084c55fc");
    char m_4[96];
    int m_busy;
};

void S084c55fc::handle(const CStubRequest &msg)
{
    CHBStubClient client(msg.m_id, 0, msg.sender());
    if (msg.m_kind == 0x100) {
        switch (msg.m_id) {
        case 49:
            if (check084c559c(client, 0x80000031, msg.m_52))
                v45();
            break;
        case 12:
            if (check084c559c(client, 0x8000000c, msg.m_52))
                v44();
            break;
        case 38:
            if (check084c559c(client, 0x80000026, msg.m_52))
                v46(msg.m_data.at(68));
            break;
        case 54:
            if (check084c559c(client, 0x80000036, msg.m_52))
                v59();
            break;
        case 5:
            if (check084c559c(client, 0x80000005, msg.m_52))
                v10(msg.m_data.at(4));
            break;
        case 6:
            if (check084c559c(client, 0x80000006, msg.m_52))
                v11(msg.m_data.at(0));
            break;
        case 7:
            if (check084c559c(client, 0x80000007, msg.m_52))
                v12();
            break;
        case 2:
            if (check084c559c(client, 0x80000002, msg.m_52))
                v7(msg.m_data.at(0));
            break;
        case 0:
            if (check084c559c(client, 0x80000000, msg.m_52))
                v5();
            break;
        case 3:
            if (check084c559c(client, 0x80000003, msg.m_52))
                v8(msg.m_data.at(4));
            break;
        case 1:
            if (check084c559c(client, 0x80000001, msg.m_52))
                v6();
            break;
        case 4:
            if (check084c559c(client, 0x80000004, msg.m_52))
                v9(msg.m_data.at(0), msg.m_data.at(4));
            break;
        case 23:
            if (check084c559c(client, 0x80000017, msg.m_52))
                v25(msg.m_data.at(8), msg.m_data.at(24), msg.m_data.at(28));
            break;
        case 24:
            if (check084c559c(client, 0x80000018, msg.m_52))
                v26(msg.m_data.at(20));
            break;
        case 25:
            if (check084c559c(client, 0x80000019, msg.m_52))
                v27(msg.m_data.at(8));
            break;
        case 21:
            if (check084c559c(client, 0x80000015, msg.m_52))
                v22(msg.m_data.at(20));
            break;
        case 9:
            if (check084c559c(client, 0x80000009, msg.m_52))
                v20(msg.m_data.at(8));
            break;
        case 20:
            if (check084c559c(client, 0x80000014, msg.m_52))
                v21(msg.m_data.at(8));
            break;
        case 53:
            if (check084c559c(client, 0x80000035, msg.m_52))
                v23(msg.m_data.at(8), msg.m_data.at(24));
            break;
        case 22:
            if (check084c559c(client, 0x80000016, msg.m_52))
                v24(msg.m_data.at(20), msg.m_data.at(28));
            break;
        case 17:
            if (check084c559c(client, 0x80000011, msg.m_52))
                v17(msg.m_data.at(0), msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 18:
            if (check084c559c(client, 0x80000012, msg.m_52))
                v18(msg.m_data.at(8));
            break;
        case 19:
            if (check084c559c(client, 0x80000013, msg.m_52))
                v19(msg.m_data.at(0));
            break;
        case 15:
            if (check084c559c(client, 0x8000000f, msg.m_52))
                v15(msg.m_data.at(8));
            break;
        case 8:
            if (check084c559c(client, 0x80000008, msg.m_52))
                v13(msg.m_data.at(0));
            break;
        case 14:
            if (check084c559c(client, 0x8000000e, msg.m_52))
                v14(msg.m_data.at(0));
            break;
        case 16:
            if (check084c559c(client, 0x80000010, msg.m_52))
                v16(msg.m_data.at(8), msg.m_data.at(12), msg.m_data.at(16));
            break;
        case 43:
            if (check084c559c(client, 0x8000002b, msg.m_52))
                v52(msg.m_data.at(40), msg.m_data.at(68), msg.m_data.at(76));
            break;
        case 44:
            if (check084c559c(client, 0x8000002c, msg.m_52))
                v53(msg.m_data.at(72), msg.m_data.at(68));
            break;
        case 45:
            if (check084c559c(client, 0x8000002d, msg.m_52))
                v55(msg.m_data.at(40));
            break;
        case 52:
            if (check084c559c(client, 0x80000034, msg.m_52))
                v54(msg.m_data.at(40), msg.m_data.at(68));
            break;
        case 40:
            if (check084c559c(client, 0x80000028, msg.m_52))
                v49(msg.m_data.at(72), msg.m_data.at(68));
            break;
        case 46:
            if (check084c559c(client, 0x8000002e, msg.m_52))
                v56(msg.m_data.at(40));
            break;
        case 13:
            if (check084c559c(client, 0x8000000d, msg.m_52))
                v47(msg.m_data.at(40), msg.m_data.at(68));
            break;
        case 47:
            if (check084c559c(client, 0x8000002f, msg.m_52))
                v57(msg.m_data.at(40), msg.m_data.at(68));
            break;
        case 48:
            if (check084c559c(client, 0x80000030, msg.m_52))
                v58(msg.m_data.at(40), msg.m_data.at(68), msg.m_data.at(76));
            break;
        case 39:
            if (check084c559c(client, 0x80000027, msg.m_52))
                v48(msg.m_data.at(40), msg.m_data.at(68));
            break;
        case 41:
            if (check084c559c(client, 0x80000029, msg.m_52))
                v50(msg.m_data.at(72), msg.m_data.at(68), msg.m_data.at(76));
            break;
        case 42:
            if (check084c559c(client, 0x8000002a, msg.m_52))
                v51(msg.m_data.at(72), msg.m_data.at(68), msg.m_data.at(92), msg.m_data.at(96));
            break;
        case 29:
            if (check084c559c(client, 0x8000001d, msg.m_52))
                v32(msg.m_data.at(36));
            break;
        case 30:
            if (check084c559c(client, 0x8000001e, msg.m_52))
                v33(msg.m_data.at(32));
            break;
        case 31:
            if (check084c559c(client, 0x8000001f, msg.m_52))
                v34();
            break;
        case 27:
            if (check084c559c(client, 0x8000001b, msg.m_52))
                v30(msg.m_data.at(32));
            break;
        case 10:
            if (check084c559c(client, 0x8000000a, msg.m_52))
                v28();
            break;
        case 26:
            if (check084c559c(client, 0x8000001a, msg.m_52))
                v29();
            break;
        case 28:
            if (check084c559c(client, 0x8000001c, msg.m_52))
                v31(msg.m_data.at(32), msg.m_data.at(36));
            break;
        case 35:
            if (check084c559c(client, 0x80000023, msg.m_52))
                v39(msg.m_data.at(8), msg.m_data.at(32), msg.m_data.at(16), msg.m_data.at(44));
            break;
        case 50:
            if (check084c559c(client, 0x80000032, msg.m_52))
                v42(msg.m_data.at(40));
            break;
        case 36:
            if (check084c559c(client, 0x80000024, msg.m_52))
                v40(msg.m_data.at(40));
            break;
        case 37:
            if (check084c559c(client, 0x80000025, msg.m_52))
                v41(msg.m_data.at(8), msg.m_data.at(32));
            break;
        case 33:
            if (check084c559c(client, 0x80000021, msg.m_52))
                v37(msg.m_data.at(40));
            break;
        case 11:
            if (check084c559c(client, 0x8000000b, msg.m_52))
                v35(msg.m_data.at(8), msg.m_data.at(32));
            break;
        case 32:
            if (check084c559c(client, 0x80000020, msg.m_52))
                v36(msg.m_data.at(8), msg.m_data.at(32));
            break;
        case 51:
            if (check084c559c(client, 0x80000033, msg.m_52))
                v43(msg.m_data.at(44), msg.m_data.at(48), msg.m_data.at(52));
            break;
        case 34:
            if (check084c559c(client, 0x80000022, msg.m_52))
                v38(msg.m_data.at(40), msg.m_data.at(16), msg.m_data.at(44));
            break;
        }
        m_busy = 0;
    }
}

