/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09a18994");

enum EMap2DState {
    Map2DStateMax = 0x7fffffff
};

struct CMap2DValue100 {
    int m_0;
};

struct CMap2DValue104 {
    int m_0;
};

struct CMap2DValue108 {
    int m_0;
};

struct CMap2DValue112 {
    int m_0;
};

struct CMap2DValue116 {
    int m_0;
};

struct CMap2DValue120 {
    int m_0;
};

struct CMap2DValue124 {
    int m_0[4];
};

struct CMap2DValue140 {
    int m_0[9];
};

struct CMap2DValue176 {
    int m_0[32];
};

struct CMap2DValue304 {
    int m_0;
};

struct CMap2DValue308 {
    int m_0[8];
};

struct CMap2DValue340 {
    int m_0[13];
};

struct CMap2DValue392 {
    int m_0[32];
};

struct CMap2DValue520 {
    int m_0[8];
};

struct CMap2DValue640 {
    int m_0[8];
};

struct CMap2DValue672 {
    int m_0[32];
};

struct CMap2DValue800 {
    int m_0[32];
};

struct CMap2DValue928 {
    int m_0[4];
};

struct CMap2DValue944 {
    int m_0[8];
};

struct CMap2DValue984 {
    int m_0;
};

class CGMap2DBroker {
public:
    char m_0[100];
    CMap2DValue100 m_100;
    CMap2DValue104 m_104;
    CMap2DValue108 m_108;
    CMap2DValue112 m_112;
    CMap2DValue116 m_116;
    CMap2DValue120 m_120;
    CMap2DValue124 m_124;
    CMap2DValue140 m_140;
    CMap2DValue176 m_176;
    CMap2DValue304 m_304;
    CMap2DValue308 m_308;
    CMap2DValue340 m_340;
    CMap2DValue392 m_392;
    CMap2DValue520 m_520;
    int m_states[14];
    int m_responseStates[8];
    CMap2DValue640 m_640;
    CMap2DValue672 m_672;
    CMap2DValue800 m_800;
    CMap2DValue928 m_928;
    CMap2DValue944 m_944;
    int m_976;
    int m_980;
    CMap2DValue984 m_984;
};

class CGMap2DClientBase {
public:
    virtual ~CGMap2DClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09370178");
    virtual void onValue100(const CMap2DValue100 &value, const EMap2DState &state);
    virtual void onValue104(const CMap2DValue104 &value, const EMap2DState &state);
    virtual void onValue108(const CMap2DValue108 &value, const EMap2DState &state);
    virtual void onValue112(const CMap2DValue112 &value, const EMap2DState &state);
    virtual void onValue116(const CMap2DValue116 &value, const EMap2DState &state);
    virtual void onValue120(const CMap2DValue120 &value, const EMap2DState &state);
    virtual void onValue124(const CMap2DValue124 &value, const EMap2DState &state);
    virtual void onValue140(const CMap2DValue140 &value, const EMap2DState &state);
    virtual void onValue176(const CMap2DValue176 &value, const EMap2DState &state);
    virtual void onValue304(const CMap2DValue304 &value, const EMap2DState &state);
    virtual void onValue308(const CMap2DValue308 &value, const EMap2DState &state);
    virtual void onValue340(const CMap2DValue340 &value, const EMap2DState &state);
    virtual void onValue392(const CMap2DValue392 &value, const EMap2DState &state);
    virtual void onValue520(const CMap2DValue520 &value, const EMap2DState &state);
    virtual void onCommand0(int id);
    virtual void onCommand1(int id);
    virtual void onCommand2(int id);
    virtual void onCommand3(int id);
    virtual void onCommand4(int id);
    virtual void onCommand5(int id);
    virtual void onCommand6(int id);
    virtual void onCommand7(int id);
    virtual void onCommand8(int id);
    virtual void onCommand9(int id);
    virtual void onCommand10(int id);
    virtual void onCommand11(int id);
    virtual void onCommand12(int id);
    virtual void onCommand13(int id);
    virtual void onResponse0(const CMap2DValue640 &result);
    virtual void onCommand14(int id);
    virtual void onCommand15(int id);
    virtual void onResponse1(const CMap2DValue672 &result);
    virtual void onResponse4(const CMap2DValue800 &result);
    virtual void onCommand16(int id);
    virtual void onCommand17(int id);
    virtual void onCommand19(int id);
    virtual void onResponse2(const CMap2DValue928 &result);
    virtual void onCommand21(int id);
    virtual void onCommand18(int id);
    virtual void onResponse3(const CMap2DValue944 &result);
    virtual void onCommand20(int id);
    virtual void onCommand22(int id);
    virtual void onCommand23(int id);
    virtual void onCommand24(int id);
    virtual void onCommand25(int id);
    virtual void onCommand26(int id);
    virtual void onCommand27(int id);
    virtual void onCommand28(int id);
    virtual void onCommand29(int id);
    virtual void onCommand30(int id);
    virtual void onResponse5(const CMap2DValue672 &result);
    virtual void onCommand31(int id);
    virtual void onCommand32(int id);
    virtual void onCommand33(int id);
    virtual void onCommand34(int id);
    virtual void onCommand35(int id);
    virtual void onCommand36(int id);
    virtual void onCommand37(int id);
    virtual void onCommand38(int id);
    virtual void onCommand39(int id);
    virtual void onCommand40(int id);
    virtual void onCommand41(int id);
    virtual void onCommand42(int id);
    virtual void onCommand43(int id);
    virtual void onCommand44(int id);
    virtual void onCommand45(int id);
    virtual void onResponse6();
    virtual void onCommand46(int id);
    virtual void onResponse7();
    virtual void onCommand47(int id);
    virtual void onCommand48(int id);
    virtual void onCommand49(int id);
    virtual void onCommand50(int id);
    virtual void onResponse8(int result);
    virtual void onCommand51(int id);
    virtual void onCommand52(int id);
    virtual void onCommand53(int id);
    virtual void onCommand54(int id);
    virtual void onCommand55(int id);
    virtual void onResponse9(int result);
    virtual void onCommand56(int id);
    virtual void onCommand57(int id);
    virtual void onCommand58(int id);
    virtual void onCommand59(int id);
    virtual void onCommand60(int id);
    virtual void onResponse10();
    virtual void onCommand61(int id);
    virtual void onResponse11(const CMap2DValue984 &result);
    virtual void onCommand62(int id);
    virtual void onCommand63(int id);
    virtual void onCommand64(int id);
    virtual void onCommand65(int id);
    virtual void onCommand66(int id);
    virtual void onCommand67(int id);
    virtual void onCommand68(int id);
    virtual void onResponse12();
    virtual void onCommand69(int id);
    virtual void onCommand70(int id);
    virtual void onCommand71(int id);
    virtual void onCommand72(int id);
    virtual void onCommand73(int id);
    virtual void responseInvalid(int code);

private:
    int m_4[4];
    CGMap2DBroker *m_broker;
    int m_24;
};

void CGMap2DClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(731, sourceFile);
        return;
    }
    int id = msg->m_id;
    unsigned code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    EMap2DState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch (code) {
        case 0xc0000000:
            value = (EMap2DState)m_broker->m_states[0];
            onValue100(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (EMap2DState)m_broker->m_states[1];
            onValue104(m_broker->m_104, value);
            break;
        case 0xc0000002:
            value = (EMap2DState)m_broker->m_states[2];
            onValue108(m_broker->m_108, value);
            break;
        case 0xc0000003:
            value = (EMap2DState)m_broker->m_states[3];
            onValue112(m_broker->m_112, value);
            break;
        case 0xc0000004:
            value = (EMap2DState)m_broker->m_states[4];
            onValue116(m_broker->m_116, value);
            break;
        case 0xc0000005:
            value = (EMap2DState)m_broker->m_states[5];
            onValue120(m_broker->m_120, value);
            break;
        case 0xc0000006:
            value = (EMap2DState)m_broker->m_states[6];
            onValue124(m_broker->m_124, value);
            break;
        case 0xc0000007:
            value = (EMap2DState)m_broker->m_states[7];
            onValue140(m_broker->m_140, value);
            break;
        case 0xc0000008:
            value = (EMap2DState)m_broker->m_states[8];
            onValue176(m_broker->m_176, value);
            break;
        case 0xc0000009:
            value = (EMap2DState)m_broker->m_states[9];
            onValue304(m_broker->m_304, value);
            break;
        case 0xc000000a:
            value = (EMap2DState)m_broker->m_states[10];
            onValue308(m_broker->m_308, value);
            break;
        case 0xc000000b:
            value = (EMap2DState)m_broker->m_states[11];
            onValue340(m_broker->m_340, value);
            break;
        case 0xc000000c:
            value = (EMap2DState)m_broker->m_states[12];
            onValue392(m_broker->m_392, value);
            break;
        case 0xc000000d:
            value = (EMap2DState)m_broker->m_states[13];
            onValue520(m_broker->m_520, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (code) {
        case 50:
            onCommand50(id);
            break;
        case 31:
            onCommand31(id);
            break;
        case 67:
            onCommand67(id);
            break;
        case 13:
            onCommand13(id);
            break;
        case 19:
            onCommand19(id);
            break;
        case 20:
            onCommand20(id);
            break;
        case 57:
            onCommand57(id);
            break;
        case 41:
            onCommand41(id);
            break;
        case 21:
            onCommand21(id);
            break;
        case 18:
            onCommand18(id);
            break;
        case 53:
            onCommand53(id);
            break;
        case 52:
            onCommand52(id);
            break;
        case 65:
            onCommand65(id);
            break;
        case 64:
            onCommand64(id);
            break;
        case 8:
            onCommand8(id);
            break;
        case 71:
            onCommand71(id);
            break;
        case 38:
            onCommand38(id);
            break;
        case 60:
            onCommand60(id);
            break;
        case 9:
            onCommand9(id);
            break;
        case 72:
            onCommand72(id);
            break;
        case 32:
            onCommand32(id);
            break;
        case 55:
            onCommand55(id);
            break;
        case 49:
            onCommand49(id);
            break;
        case 12:
            onCommand12(id);
            break;
        case 29:
            onCommand29(id);
            break;
        case 27:
            onCommand27(id);
            break;
        case 66:
            onCommand66(id);
            break;
        case 34:
            onCommand34(id);
            break;
        case 59:
            onCommand59(id);
            break;
        case 0:
            onCommand0(id);
            break;
        case 3:
            onCommand3(id);
            break;
        case 61:
            onCommand61(id);
            break;
        case 35:
            onCommand35(id);
            break;
        case 30:
            onCommand30(id);
            break;
        case 54:
            onCommand54(id);
            break;
        case 36:
            onCommand36(id);
            break;
        case 4:
            onCommand4(id);
            break;
        case 47:
            onCommand47(id);
            break;
        case 28:
            onCommand28(id);
            break;
        case 7:
            onCommand7(id);
            break;
        case 73:
            onCommand73(id);
            break;
        case 37:
            onCommand37(id);
            break;
        case 2:
            onCommand2(id);
            break;
        case 39:
            onCommand39(id);
            break;
        case 11:
            onCommand11(id);
            break;
        case 46:
            onCommand46(id);
            break;
        case 51:
            onCommand51(id);
            break;
        case 22:
            onCommand22(id);
            break;
        case 70:
            onCommand70(id);
            break;
        case 63:
            onCommand63(id);
            break;
        case 26:
            onCommand26(id);
            break;
        case 44:
            onCommand44(id);
            break;
        case 15:
            onCommand15(id);
            break;
        case 58:
            onCommand58(id);
            break;
        case 10:
            onCommand10(id);
            break;
        case 45:
            onCommand45(id);
            break;
        case 48:
            onCommand48(id);
            break;
        case 1:
            onCommand1(id);
            break;
        case 23:
            onCommand23(id);
            break;
        case 5:
            onCommand5(id);
            break;
        case 69:
            onCommand69(id);
            break;
        case 42:
            onCommand42(id);
            break;
        case 16:
            onCommand16(id);
            break;
        case 24:
            onCommand24(id);
            break;
        case 6:
            onCommand6(id);
            break;
        case 43:
            onCommand43(id);
            break;
        case 17:
            onCommand17(id);
            break;
        case 25:
            onCommand25(id);
            break;
        case 33:
            onCommand33(id);
            break;
        case 14:
            onCommand14(id);
            break;
        case 68:
            onCommand68(id);
            break;
        case 56:
            onCommand56(id);
            break;
        case 62:
            onCommand62(id);
            break;
        case 40:
            onCommand40(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        switch (code) {
        case 0x80000008:
            if (id == 0x200) {
                const int &result = m_broker->m_976;
                if (m_broker->m_responseStates[5] == 2) {
                    onResponse8(result);
                    return;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                const CMap2DValue800 &result = m_broker->m_800;
                if (m_broker->m_responseStates[3] == 2) {
                    onResponse4(result);
                    return;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                const CMap2DValue672 &result = m_broker->m_672;
                if (m_broker->m_responseStates[4] == 2) {
                    onResponse1(result);
                    return;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                const CMap2DValue672 &result = m_broker->m_672;
                if (m_broker->m_responseStates[4] == 2) {
                    onResponse5(result);
                    return;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                const CMap2DValue640 &result = m_broker->m_640;
                if (m_broker->m_responseStates[0] == 2) {
                    onResponse0(result);
                    return;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                const CMap2DValue928 &result = m_broker->m_928;
                if (m_broker->m_responseStates[1] == 2) {
                    onResponse2(result);
                    return;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                const CMap2DValue944 &result = m_broker->m_944;
                if (m_broker->m_responseStates[2] == 2) {
                    onResponse3(result);
                    return;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                onResponse10();
                return;
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                onResponse7();
                return;
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                onResponse6();
                return;
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                onResponse12();
                return;
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                const int &result = m_broker->m_980;
                if (m_broker->m_responseStates[6] == 2) {
                    onResponse9(result);
                    return;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                const CMap2DValue984 &result = m_broker->m_984;
                if (m_broker->m_responseStates[7] == 2) {
                    onResponse11(result);
                    return;
                }
            }
            break;
        }
        responseInvalid(code);
        break;
    }
}
