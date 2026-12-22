/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09952550");

enum CSGTelephonyState {
    TelephonyStateMax = 0x7fffffff
};

struct CTelephonyValue100 {
    int m_0[4];
};

struct CTelephonyValue116 {
    int m_0;
};

struct CTelephonyValue120 {
    int m_0;
};

struct CTelephonyValue124 {
    int m_0;
};

struct CTelephonyValue128 {
    int m_0;
};

struct CTelephonyValue132 {
    int m_0;
};

struct CTelephonyValue136 {
    int m_0;
};

struct CTelephonyValue140 {
    int m_0;
};

struct CTelephonyValue144 {
    int m_0;
};

struct CTelephonyValue148 {
    int m_0;
};

struct CTelephonyValue152 {
    int m_0;
};

struct CTelephonyValue156 {
    int m_0;
};

struct CTelephonyValue160 {
    int m_0;
};

struct CTelephonyValue164 {
    int m_0[11];
};

struct CTelephonyValue208 {
    int m_0[11];
};

struct CTelephonyValue252 {
    int m_0[11];
};

struct CTelephonyValue296 {
    int m_0[11];
};

struct CTelephonyValue340 {
    int m_0[11];
};

struct CTelephonyValue384 {
    int m_0[11];
};

struct CTelephonyValue428 {
    int m_0[4];
};

struct CTelephonyValue444 {
    int m_0[4];
};

struct CTelephonyValue460 {
    int m_0[2];
};

struct CTelephonyValue468 {
    int m_0[4];
};

struct CTelephonyValue484 {
    int m_0[3];
};

struct CTelephonyValue496 {
    int m_0;
};

struct CTelephonyValue500 {
    int m_0[2];
};

struct CTelephonyValue508 {
    int m_0;
};

struct CTelephonyValue512 {
    int m_0;
};

struct CTelephonyValue516 {
    int m_0[6];
};

struct CTelephonyValue540 {
    int m_0[4];
};

struct CTelephonyValue556 {
    int m_0;
};

struct CTelephonyValue560 {
    int m_0;
};

struct CTelephonyValue564 {
    int m_0;
};

struct CTelephonyValue568 {
    int m_0;
};

class CSGTelephonyBroker {
public:
    int m_0[25];
    CTelephonyValue100 m_100;
    CTelephonyValue116 m_116;
    CTelephonyValue120 m_120;
    CTelephonyValue124 m_124;
    CTelephonyValue128 m_128;
    CTelephonyValue132 m_132;
    CTelephonyValue136 m_136;
    CTelephonyValue140 m_140;
    CTelephonyValue144 m_144;
    CTelephonyValue148 m_148;
    CTelephonyValue152 m_152;
    CTelephonyValue156 m_156;
    CTelephonyValue160 m_160;
    CTelephonyValue164 m_164;
    CTelephonyValue208 m_208;
    CTelephonyValue252 m_252;
    CTelephonyValue296 m_296;
    CTelephonyValue340 m_340;
    CTelephonyValue384 m_384;
    CTelephonyValue428 m_428;
    CTelephonyValue444 m_444;
    CTelephonyValue460 m_460;
    CTelephonyValue468 m_468;
    CTelephonyValue484 m_484;
    CTelephonyValue496 m_496;
    CTelephonyValue500 m_500;
    CTelephonyValue508 m_508;
    CTelephonyValue512 m_512;
    CTelephonyValue516 m_516;
    CTelephonyValue540 m_540;
    CTelephonyValue556 m_556;
    CTelephonyValue560 m_560;
    CTelephonyValue564 m_564;
    CTelephonyValue568 m_568;
    int m_states[34];
    int m_responseStates[19];
    int m_results[4];
    bool m_flag;
    int m_804[14];
};

class CSGTelephonyClientBase {
public:
    virtual ~CSGTelephonyClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fb886c");
    virtual void onValue100(const CTelephonyValue100 &value, const CSGTelephonyState &state);
    virtual void onValue116(const CTelephonyValue116 &value, const CSGTelephonyState &state);
    virtual void onValue120(const CTelephonyValue120 &value, const CSGTelephonyState &state);
    virtual void onValue124(const CTelephonyValue124 &value, const CSGTelephonyState &state);
    virtual void onValue128(const CTelephonyValue128 &value, const CSGTelephonyState &state);
    virtual void onValue132(const CTelephonyValue132 &value, const CSGTelephonyState &state);
    virtual void onValue136(const CTelephonyValue136 &value, const CSGTelephonyState &state);
    virtual void onValue140(const CTelephonyValue140 &value, const CSGTelephonyState &state);
    virtual void onValue144(const CTelephonyValue144 &value, const CSGTelephonyState &state);
    virtual void onValue148(const CTelephonyValue148 &value, const CSGTelephonyState &state);
    virtual void onValue152(const CTelephonyValue152 &value, const CSGTelephonyState &state);
    virtual void onValue156(const CTelephonyValue156 &value, const CSGTelephonyState &state);
    virtual void onValue160(const CTelephonyValue160 &value, const CSGTelephonyState &state);
    virtual void onValue164(const CTelephonyValue164 &value, const CSGTelephonyState &state);
    virtual void onValue208(const CTelephonyValue208 &value, const CSGTelephonyState &state);
    virtual void onValue252(const CTelephonyValue252 &value, const CSGTelephonyState &state);
    virtual void onValue296(const CTelephonyValue296 &value, const CSGTelephonyState &state);
    virtual void onValue340(const CTelephonyValue340 &value, const CSGTelephonyState &state);
    virtual void onValue384(const CTelephonyValue384 &value, const CSGTelephonyState &state);
    virtual void onValue428(const CTelephonyValue428 &value, const CSGTelephonyState &state);
    virtual void onValue444(const CTelephonyValue444 &value, const CSGTelephonyState &state);
    virtual void onValue460(const CTelephonyValue460 &value, const CSGTelephonyState &state);
    virtual void onValue468(const CTelephonyValue468 &value, const CSGTelephonyState &state);
    virtual void onValue484(const CTelephonyValue484 &value, const CSGTelephonyState &state);
    virtual void onValue496(const CTelephonyValue496 &value, const CSGTelephonyState &state);
    virtual void onValue500(const CTelephonyValue500 &value, const CSGTelephonyState &state);
    virtual void onValue508(const CTelephonyValue508 &value, const CSGTelephonyState &state);
    virtual void onValue512(const CTelephonyValue512 &value, const CSGTelephonyState &state);
    virtual void onValue516(const CTelephonyValue516 &value, const CSGTelephonyState &state);
    virtual void onValue540(const CTelephonyValue540 &value, const CSGTelephonyState &state);
    virtual void onValue556(const CTelephonyValue556 &value, const CSGTelephonyState &state);
    virtual void onValue560(const CTelephonyValue560 &value, const CSGTelephonyState &state);
    virtual void onValue564(const CTelephonyValue564 &value, const CSGTelephonyState &state);
    virtual void onValue568(const CTelephonyValue568 &value, const CSGTelephonyState &state);
    virtual void onRequest18Failed(int event);
    virtual void onRequest19Failed(int event);
    virtual void onRequest21Failed(int event);
    virtual void onRequest22Failed(int event);
    virtual void onRequest0Failed(int event);
    virtual void onResponse0(const int &result);
    virtual void onRequest17Failed(int event);
    virtual void onResponse1(const int &result);
    virtual void onRequest25Failed(int event);
    virtual void onResponse13(const int &result);
    virtual void onRequest1Failed(int event);
    virtual void onRequest2Failed(int event);
    virtual void onRequest3Failed(int event);
    virtual void onRequest20Failed(int event);
    virtual void onRequest31Failed(int event);
    virtual void onRequest4Failed(int event);
    virtual void onRequest5Failed(int event);
    virtual void onRequest6Failed(int event);
    virtual void onResponse2(const int &result, bool flag);
    virtual void onRequest7Failed(int event);
    virtual void onRequest8Failed(int event);
    virtual void onRequest9Failed(int event);
    virtual void onResponse8(const int &result);
    virtual void onRequest28Failed(int event);
    virtual void onResponse15(const int &result);
    virtual void onRequest10Failed(int event);
    virtual void onResponse7(const int &result);
    virtual void onRequest11Failed(int event);
    virtual void onResponse9(const int &result);
    virtual void onRequest12Failed(int event);
    virtual void onResponse10(const int &result);
    virtual void onRequest13Failed(int event);
    virtual void onResponse6(const int &result);
    virtual void onRequest14Failed(int event);
    virtual void onResponse5(const int &result);
    virtual void onRequest15Failed(int event);
    virtual void onResponse4(const int &result);
    virtual void onRequest16Failed(int event);
    virtual void onRequest26Failed(int event);
    virtual void onResponse3(const int &result);
    virtual void onRequest23Failed(int event);
    virtual void onResponse11(const int &result);
    virtual void onRequest24Failed(int event);
    virtual void onResponse12(const int &result);
    virtual void onRequest27Failed(int event);
    virtual void onResponse14(const int &result);
    virtual void onRequest29Failed(int event);
    virtual void onResponse16(const int &result);
    virtual void onRequest30Failed(int event);
    virtual void onResponse17(const int &result);
    virtual void responseInvalid(int code);

private:
    int m_4[4];
    CSGTelephonyBroker *m_broker;
    int m_24;
};

void CSGTelephonyClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(649, sourceFile);
        return;
    }
    int id = msg->m_id;
    unsigned code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGTelephonyState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch (code) {
        case 0xc0000013:
            value = (CSGTelephonyState)m_broker->m_states[19];
            onValue100(m_broker->m_100, value);
            break;
        case 0xc0000011:
            value = (CSGTelephonyState)m_broker->m_states[17];
            onValue116(m_broker->m_116, value);
            break;
        case 0xc0000000:
            value = (CSGTelephonyState)m_broker->m_states[0];
            onValue120(m_broker->m_120, value);
            break;
        case 0xc0000012:
            value = (CSGTelephonyState)m_broker->m_states[18];
            onValue124(m_broker->m_124, value);
            break;
        case 0xc0000001:
            value = (CSGTelephonyState)m_broker->m_states[1];
            onValue128(m_broker->m_128, value);
            break;
        case 0xc0000002:
            value = (CSGTelephonyState)m_broker->m_states[2];
            onValue132(m_broker->m_132, value);
            break;
        case 0xc0000003:
            value = (CSGTelephonyState)m_broker->m_states[3];
            onValue136(m_broker->m_136, value);
            break;
        case 0xc0000005:
            value = (CSGTelephonyState)m_broker->m_states[5];
            onValue140(m_broker->m_140, value);
            break;
        case 0xc0000006:
            value = (CSGTelephonyState)m_broker->m_states[6];
            onValue144(m_broker->m_144, value);
            break;
        case 0xc0000007:
            value = (CSGTelephonyState)m_broker->m_states[7];
            onValue148(m_broker->m_148, value);
            break;
        case 0xc0000008:
            value = (CSGTelephonyState)m_broker->m_states[8];
            onValue152(m_broker->m_152, value);
            break;
        case 0xc0000009:
            value = (CSGTelephonyState)m_broker->m_states[9];
            onValue156(m_broker->m_156, value);
            break;
        case 0xc0000004:
            value = (CSGTelephonyState)m_broker->m_states[4];
            onValue160(m_broker->m_160, value);
            break;
        case 0xc000000a:
            value = (CSGTelephonyState)m_broker->m_states[10];
            onValue164(m_broker->m_164, value);
            break;
        case 0xc0000016:
            value = (CSGTelephonyState)m_broker->m_states[22];
            onValue208(m_broker->m_208, value);
            break;
        case 0xc000000b:
            value = (CSGTelephonyState)m_broker->m_states[11];
            onValue252(m_broker->m_252, value);
            break;
        case 0xc000000c:
            value = (CSGTelephonyState)m_broker->m_states[12];
            onValue296(m_broker->m_296, value);
            break;
        case 0xc000000d:
            value = (CSGTelephonyState)m_broker->m_states[13];
            onValue340(m_broker->m_340, value);
            break;
        case 0xc000000e:
            value = (CSGTelephonyState)m_broker->m_states[14];
            onValue384(m_broker->m_384, value);
            break;
        case 0xc000000f:
            value = (CSGTelephonyState)m_broker->m_states[15];
            onValue428(m_broker->m_428, value);
            break;
        case 0xc0000010:
            value = (CSGTelephonyState)m_broker->m_states[16];
            onValue444(m_broker->m_444, value);
            break;
        case 0xc0000014:
            value = (CSGTelephonyState)m_broker->m_states[20];
            onValue460(m_broker->m_460, value);
            break;
        case 0xc0000015:
            value = (CSGTelephonyState)m_broker->m_states[21];
            onValue468(m_broker->m_468, value);
            break;
        case 0xc0000017:
            value = (CSGTelephonyState)m_broker->m_states[23];
            onValue484(m_broker->m_484, value);
            break;
        case 0xc000001d:
            value = (CSGTelephonyState)m_broker->m_states[29];
            onValue496(m_broker->m_496, value);
            break;
        case 0xc0000018:
            value = (CSGTelephonyState)m_broker->m_states[24];
            onValue500(m_broker->m_500, value);
            break;
        case 0xc0000019:
            value = (CSGTelephonyState)m_broker->m_states[25];
            onValue508(m_broker->m_508, value);
            break;
        case 0xc000001a:
            value = (CSGTelephonyState)m_broker->m_states[26];
            onValue512(m_broker->m_512, value);
            break;
        case 0xc000001b:
            value = (CSGTelephonyState)m_broker->m_states[27];
            onValue516(m_broker->m_516, value);
            break;
        case 0xc000001c:
            value = (CSGTelephonyState)m_broker->m_states[28];
            onValue540(m_broker->m_540, value);
            break;
        case 0xc000001e:
            value = (CSGTelephonyState)m_broker->m_states[30];
            onValue556(m_broker->m_556, value);
            break;
        case 0xc000001f:
            value = (CSGTelephonyState)m_broker->m_states[31];
            onValue560(m_broker->m_560, value);
            break;
        case 0xc0000020:
            value = (CSGTelephonyState)m_broker->m_states[32];
            onValue564(m_broker->m_564, value);
            break;
        case 0xc0000021:
            value = (CSGTelephonyState)m_broker->m_states[33];
            onValue568(m_broker->m_568, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (code) {
        case 9:
            onRequest9Failed(id);
            break;
        case 26:
            onRequest26Failed(id);
            break;
        case 24:
            onRequest24Failed(id);
            break;
        case 29:
            onRequest29Failed(id);
            break;
        case 27:
            onRequest27Failed(id);
            break;
        case 5:
            onRequest5Failed(id);
            break;
        case 23:
            onRequest23Failed(id);
            break;
        case 25:
            onRequest25Failed(id);
            break;
        case 18:
            onRequest18Failed(id);
            break;
        case 28:
            onRequest28Failed(id);
            break;
        case 31:
            onRequest31Failed(id);
            break;
        case 3:
            onRequest3Failed(id);
            break;
        case 20:
            onRequest20Failed(id);
            break;
        case 19:
            onRequest19Failed(id);
            break;
        case 10:
            onRequest10Failed(id);
            break;
        case 2:
            onRequest2Failed(id);
            break;
        case 14:
            onRequest14Failed(id);
            break;
        case 17:
            onRequest17Failed(id);
            break;
        case 11:
            onRequest11Failed(id);
            break;
        case 21:
            onRequest21Failed(id);
            break;
        case 30:
            onRequest30Failed(id);
            break;
        case 12:
            onRequest12Failed(id);
            break;
        case 16:
            onRequest16Failed(id);
            break;
        case 1:
            onRequest1Failed(id);
            break;
        case 4:
            onRequest4Failed(id);
            break;
        case 6:
            onRequest6Failed(id);
            break;
        case 15:
            onRequest15Failed(id);
            break;
        case 13:
            onRequest13Failed(id);
            break;
        case 7:
            onRequest7Failed(id);
            break;
        case 8:
            onRequest8Failed(id);
            break;
        case 0:
            onRequest0Failed(id);
            break;
        case 22:
            onRequest22Failed(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        switch (code) {
        case 0x80000008:
            if (id == 0x200) {
                const int &result = m_broker->m_804[0];
                if (m_broker->m_responseStates[10] == 2) {
                    onResponse8(result);
                    return;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                const int &result = m_broker->m_804[10];
                if (m_broker->m_responseStates[13] == 2) {
                    onResponse12(result);
                    return;
                }
            }
            break;
        case 0x80000010:
            if (id == 0x200) {
                const int &result = m_broker->m_804[12];
                if (m_broker->m_responseStates[17] == 2) {
                    onResponse16(result);
                    return;
                }
            }
            break;
        case 0x8000000e:
            if (id == 0x200) {
                const int &result = m_broker->m_804[11];
                if (m_broker->m_responseStates[15] == 2) {
                    onResponse14(result);
                    return;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                const int &result = m_broker->m_804[9];
                if (m_broker->m_responseStates[12] == 2) {
                    onResponse11(result);
                    return;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                const int &result = m_broker->m_results[2];
                if (m_broker->m_responseStates[14] == 2) {
                    onResponse13(result);
                    return;
                }
            }
            break;
        case 0x8000000f:
            if (id == 0x200) {
                const int &result = m_broker->m_804[1];
                if (m_broker->m_responseStates[16] == 2) {
                    onResponse15(result);
                    return;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                const int &result = m_broker->m_results[3];
                bool valid = false;
                if (m_broker->m_responseStates[2] == 2)
                    valid = true;
                const bool &flag = m_broker->m_flag;
                int flagState = m_broker->m_responseStates[11];
                if (valid && flagState == 2) {
                    onResponse2(result, flag);
                    return;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                const int &result = m_broker->m_804[2];
                if (m_broker->m_responseStates[3] == 2) {
                    onResponse7(result);
                    return;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                const int &result = m_broker->m_804[6];
                if (m_broker->m_responseStates[7] == 2) {
                    onResponse5(result);
                    return;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                const int &result = m_broker->m_results[1];
                if (m_broker->m_responseStates[1] == 2) {
                    onResponse1(result);
                    return;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                const int &result = m_broker->m_804[3];
                if (m_broker->m_responseStates[4] == 2) {
                    onResponse9(result);
                    return;
                }
            }
            break;
        case 0x80000011:
            if (id == 0x200) {
                const int &result = m_broker->m_804[13];
                if (m_broker->m_responseStates[18] == 2) {
                    onResponse17(result);
                    return;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                const int &result = m_broker->m_804[4];
                if (m_broker->m_responseStates[5] == 2) {
                    onResponse10(result);
                    return;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                const int &result = m_broker->m_804[8];
                if (m_broker->m_responseStates[9] == 2) {
                    onResponse3(result);
                    return;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                const int &result = m_broker->m_804[7];
                if (m_broker->m_responseStates[8] == 2) {
                    onResponse4(result);
                    return;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                const int &result = m_broker->m_804[5];
                if (m_broker->m_responseStates[6] == 2) {
                    onResponse6(result);
                    return;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                const int &result = m_broker->m_results[0];
                if (m_broker->m_responseStates[0] == 2) {
                    onResponse0(result);
                    return;
                }
            }
            break;
        }
        responseInvalid(code);
        break;
    }
}
