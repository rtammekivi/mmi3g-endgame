/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09851920");

enum CSGMapAppState {
    MapAppStateMax = 0x7fffffff
};

struct CMapAppValue100 {
    int m_0;
};

struct CMapAppValue104 {
    int m_0;
};

struct CMapAppValue108 {
    int m_0;
};

struct CMapAppValue112 {
    int m_0;
};

struct CMapAppValue116 {
    int m_0[5];
};

struct CMapAppValue136 {
    int m_0[7];
};

struct CMapAppValue164 {
    int m_0[4];
};

struct CMapAppValue180 {
    int m_0[4];
};

struct CMapAppValue196 {
    int m_0;
};

struct CMapAppValue200 {
    int m_0;
};

struct CMapAppValue204 {
    int m_0;
};

struct CMapAppValue208 {
    int m_0[4];
};

struct CMapAppValue224 {
    int m_0[4];
};

struct CMapAppValue240 {
    int m_0;
};

struct CMapAppValue244 {
    int m_0;
};

struct CMapAppValue248 {
    int m_0;
};

struct CMapAppValue252 {
    int m_0[2];
};

struct CMapAppValue260 {
    int m_0[2];
};

struct CMapAppValue268 {
    int m_0;
};

struct CMapAppValue272 {
    int m_0;
};

struct CMapAppValue276 {
    int m_0[5];
};

struct CMapAppValue296 {
    int m_0[42];
};

struct CMapAppValue464 {
    int m_0;
};

struct CMapAppValue468 {
    int m_0[5];
};

struct CMapAppValue488 {
    int m_0[5];
};

struct CMapAppValue508 {
    int m_0;
};

struct CMapAppValue512 {
    int m_0[22];
};

struct CMapAppValue600 {
    int m_0;
};

struct CMapAppValue604 {
    int m_0;
};

struct CMapAppValue608 {
    int m_0;
};

struct CMapAppValue612 {
    int m_0[5];
};

struct CMapAppValue632 {
    int m_0[6];
};

struct CMapAppValue656 {
    int m_0;
};

struct CMapAppValue660 {
    int m_0;
};

struct CMapAppValue664 {
    int m_0[13];
};

struct CMapAppValue716 {
    int m_0[6];
};

struct CMapAppValue912 {
    int m_0[8];
};

struct CMapAppValue944 {
    int m_0[8];
};

struct CMapAppValue976 {
    int m_0[45];
};

struct CMapAppValue1160 {
    int m_0[4];
};

struct CMapAppPosition {
    int m_longitude;
    int m_latitude;
};

class CSGMapAppBroker {
public:
    int m_0[25];
    CMapAppValue100 m_100;
    CMapAppValue104 m_104;
    CMapAppValue108 m_108;
    CMapAppValue112 m_112;
    CMapAppValue116 m_116;
    CMapAppValue136 m_136;
    CMapAppValue164 m_164;
    CMapAppValue180 m_180;
    CMapAppValue196 m_196;
    CMapAppValue200 m_200;
    CMapAppValue204 m_204;
    CMapAppValue208 m_208;
    CMapAppValue224 m_224;
    CMapAppValue240 m_240;
    CMapAppValue244 m_244;
    CMapAppValue248 m_248;
    CMapAppValue252 m_252;
    CMapAppValue260 m_260;
    CMapAppValue268 m_268;
    CMapAppValue272 m_272;
    CMapAppValue276 m_276;
    CMapAppValue296 m_296;
    CMapAppValue464 m_464;
    CMapAppValue468 m_468;
    CMapAppValue488 m_488;
    CMapAppValue508 m_508;
    CMapAppValue512 m_512;
    CMapAppValue600 m_600;
    CMapAppValue604 m_604;
    CMapAppValue608 m_608;
    CMapAppValue612 m_612;
    CMapAppValue632 m_632;
    CMapAppValue656 m_656;
    CMapAppValue660 m_660;
    CMapAppValue664 m_664;
    CMapAppValue716 m_716;
    int m_states[36];
    int m_responseStates[7];
    CMapAppValue912 m_912;
    CMapAppValue944 m_944;
    CMapAppValue976 m_976;
    int m_1156;
    CMapAppValue1160 m_1160;
    CMapAppPosition m_position;
    float m_scale;
};

class CSGMapAppClientBase {
public:
    virtual ~CSGMapAppClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08dc9d20");
    virtual void onValue100(const CMapAppValue100 &value, const CSGMapAppState &state);
    virtual void onValue104(const CMapAppValue104 &value, const CSGMapAppState &state);
    virtual void onValue108(const CMapAppValue108 &value, const CSGMapAppState &state);
    virtual void onValue112(const CMapAppValue112 &value, const CSGMapAppState &state);
    virtual void onValue116(const CMapAppValue116 &value, const CSGMapAppState &state);
    virtual void onValue136(const CMapAppValue136 &value, const CSGMapAppState &state);
    virtual void onValue164(const CMapAppValue164 &value, const CSGMapAppState &state);
    virtual void onValue180(const CMapAppValue180 &value, const CSGMapAppState &state);
    virtual void onValue196(const CMapAppValue196 &value, const CSGMapAppState &state);
    virtual void onValue200(const CMapAppValue200 &value, const CSGMapAppState &state);
    virtual void onValue204(const CMapAppValue204 &value, const CSGMapAppState &state);
    virtual void onValue208(const CMapAppValue208 &value, const CSGMapAppState &state);
    virtual void onValue224(const CMapAppValue224 &value, const CSGMapAppState &state);
    virtual void onValue240(const CMapAppValue240 &value, const CSGMapAppState &state);
    virtual void onValue244(const CMapAppValue244 &value, const CSGMapAppState &state);
    virtual void onValue248(const CMapAppValue248 &value, const CSGMapAppState &state);
    virtual void onValue252(const CMapAppValue252 &value, const CSGMapAppState &state);
    virtual void onValue260(const CMapAppValue260 &value, const CSGMapAppState &state);
    virtual void onValue268(const CMapAppValue268 &value, const CSGMapAppState &state);
    virtual void onValue272(const CMapAppValue272 &value, const CSGMapAppState &state);
    virtual void onValue276(const CMapAppValue276 &value, const CSGMapAppState &state);
    virtual void onValue296(const CMapAppValue296 &value, const CSGMapAppState &state);
    virtual void onValue464(const CMapAppValue464 &value, const CSGMapAppState &state);
    virtual void onValue468(const CMapAppValue468 &value, const CSGMapAppState &state);
    virtual void onValue488(const CMapAppValue488 &value, const CSGMapAppState &state);
    virtual void onValue508(const CMapAppValue508 &value, const CSGMapAppState &state);
    virtual void onValue512(const CMapAppValue512 &value, const CSGMapAppState &state);
    virtual void onValue600(const CMapAppValue600 &value, const CSGMapAppState &state);
    virtual void onValue604(const CMapAppValue604 &value, const CSGMapAppState &state);
    virtual void onValue608(const CMapAppValue608 &value, const CSGMapAppState &state);
    virtual void onValue612(const CMapAppValue612 &value, const CSGMapAppState &state);
    virtual void onValue632(const CMapAppValue632 &value, const CSGMapAppState &state);
    virtual void onValue656(const CMapAppValue656 &value, const CSGMapAppState &state);
    virtual void onValue660(const CMapAppValue660 &value, const CSGMapAppState &state);
    virtual void onValue664(const CMapAppValue664 &value, const CSGMapAppState &state);
    virtual void onValue716(const CMapAppValue716 &value, const CSGMapAppState &state);
    virtual void onRequest11Failed(int event);
    virtual void onRequest10Failed(int event);
    virtual void onRequest27Failed(int event);
    virtual void onRequest60Failed(int event);
    virtual void onRequest22Failed(int event);
    virtual void onRequest23Failed(int event);
    virtual void onRequest16Failed(int event);
    virtual void onRequest63Failed(int event);
    virtual void onRequest19Failed(int event);
    virtual void onRequest50Failed(int event);
    virtual void onRequest2Failed(int event);
    virtual void onRequest18Failed(int event);
    virtual void onRequest46Failed(int event);
    virtual void onRequest38Failed(int event);
    virtual void onRequest6Failed(int event);
    virtual void onRequest41Failed(int event);
    virtual void onRequest21Failed(int event);
    virtual void onRequest20Failed(int event);
    virtual void onRequest0Failed(int event);
    virtual void onRequest25Failed(int event);
    virtual void onRequest28Failed(int event);
    virtual void onRequest1Failed(int event);
    virtual void onRequest3Failed(int event);
    virtual void onRequest24Failed(int event);
    virtual void onRequest26Failed(int event);
    virtual void onRequest30Failed(int event);
    virtual void onRequest51Failed(int event);
    virtual void onRequest9Failed(int event);
    virtual void onResponse0(const CMapAppValue912 &first, const CMapAppValue944 &second);
    virtual void onRequest12Failed(int event);
    virtual void onResponse1(const CMapAppValue976 &result);
    virtual void onRequest62Failed(int event);
    virtual void onRequest52Failed(int event);
    virtual void onRequest59Failed(int event);
    virtual void onRequest7Failed(int event);
    virtual void onRequest8Failed(int event);
    virtual void onRequest56Failed(int event);
    virtual void onResponse2(int result);
    virtual void onRequest39Failed(int event);
    virtual void onRequest4Failed(int event);
    virtual void onRequest5Failed(int event);
    virtual void onRequest13Failed(int event);
    virtual void onRequest42Failed(int event);
    virtual void onRequest14Failed(int event);
    virtual void onRequest36Failed(int event);
    virtual void onRequest37Failed(int event);
    virtual void onRequest43Failed(int event);
    virtual void onRequest44Failed(int event);
    virtual void onRequest48Failed(int event);
    virtual void onRequest31Failed(int event);
    virtual void onRequest49Failed(int event);
    virtual void onResponse3(const CMapAppValue1160 &result);
    virtual void onRequest61Failed(int event);
    virtual void onRequest64Failed(int event);
    virtual void onRequest29Failed(int event);
    virtual void onRequest55Failed(int event);
    virtual void onRequest40Failed(int event);
    virtual void onRequest32Failed(int event);
    virtual void onRequest35Failed(int event);
    virtual void onRequest33Failed(int event);
    virtual void onRequest34Failed(int event);
    virtual void onRequest45Failed(int event);
    virtual void onRequest15Failed(int event);
    virtual void onRequest17Failed(int event);
    virtual void onRequest57Failed(int event);
    virtual void onRequest54Failed(int event);
    virtual void onRequest53Failed(int event);
    virtual void onResponse4(CMapAppPosition position, float scale);
    virtual void onRequest47Failed(int event);
    virtual void onRequest66Failed(int event);
    virtual void onRequest65Failed(int event);
    virtual void onRequest58Failed(int event);
    virtual void responseInvalid(int code);

private:
    int m_4[4];
    CSGMapAppBroker *m_broker;
    int m_24;
};

void CSGMapAppClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(795, sourceFile);
        return;
    }
    int id = msg->m_id;
    unsigned code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSGMapAppState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch (code) {
        case 0xc0000000:
            value = (CSGMapAppState)m_broker->m_states[0];
            onValue100(m_broker->m_100, value);
            break;
        case 0xc0000003:
            value = (CSGMapAppState)m_broker->m_states[3];
            onValue104(m_broker->m_104, value);
            break;
        case 0xc0000013:
            value = (CSGMapAppState)m_broker->m_states[19];
            onValue108(m_broker->m_108, value);
            break;
        case 0xc0000004:
            value = (CSGMapAppState)m_broker->m_states[4];
            onValue112(m_broker->m_112, value);
            break;
        case 0xc000001b:
            value = (CSGMapAppState)m_broker->m_states[27];
            onValue116(m_broker->m_116, value);
            break;
        case 0xc0000006:
            value = (CSGMapAppState)m_broker->m_states[6];
            onValue136(m_broker->m_136, value);
            break;
        case 0xc0000017:
            value = (CSGMapAppState)m_broker->m_states[23];
            onValue164(m_broker->m_164, value);
            break;
        case 0xc0000002:
            value = (CSGMapAppState)m_broker->m_states[2];
            onValue180(m_broker->m_180, value);
            break;
        case 0xc0000021:
            value = (CSGMapAppState)m_broker->m_states[33];
            onValue196(m_broker->m_196, value);
            break;
        case 0xc000001c:
            value = (CSGMapAppState)m_broker->m_states[28];
            onValue200(m_broker->m_200, value);
            break;
        case 0xc000001a:
            value = (CSGMapAppState)m_broker->m_states[26];
            onValue204(m_broker->m_204, value);
            break;
        case 0xc0000007:
            value = (CSGMapAppState)m_broker->m_states[7];
            onValue208(m_broker->m_208, value);
            break;
        case 0xc0000009:
            value = (CSGMapAppState)m_broker->m_states[9];
            onValue224(m_broker->m_224, value);
            break;
        case 0xc0000008:
            value = (CSGMapAppState)m_broker->m_states[8];
            onValue240(m_broker->m_240, value);
            break;
        case 0xc0000001:
            value = (CSGMapAppState)m_broker->m_states[1];
            onValue244(m_broker->m_244, value);
            break;
        case 0xc0000020:
            value = (CSGMapAppState)m_broker->m_states[32];
            onValue248(m_broker->m_248, value);
            break;
        case 0xc000000c:
            value = (CSGMapAppState)m_broker->m_states[12];
            onValue252(m_broker->m_252, value);
            break;
        case 0xc000001d:
            value = (CSGMapAppState)m_broker->m_states[29];
            onValue260(m_broker->m_260, value);
            break;
        case 0xc000001f:
            value = (CSGMapAppState)m_broker->m_states[31];
            onValue268(m_broker->m_268, value);
            break;
        case 0xc000000a:
            value = (CSGMapAppState)m_broker->m_states[10];
            onValue272(m_broker->m_272, value);
            break;
        case 0xc000000b:
            value = (CSGMapAppState)m_broker->m_states[11];
            onValue276(m_broker->m_276, value);
            break;
        case 0xc0000018:
            value = (CSGMapAppState)m_broker->m_states[24];
            onValue296(m_broker->m_296, value);
            break;
        case 0xc0000010:
            value = (CSGMapAppState)m_broker->m_states[16];
            onValue464(m_broker->m_464, value);
            break;
        case 0xc000000d:
            value = (CSGMapAppState)m_broker->m_states[13];
            onValue468(m_broker->m_468, value);
            break;
        case 0xc0000012:
            value = (CSGMapAppState)m_broker->m_states[18];
            onValue488(m_broker->m_488, value);
            break;
        case 0xc000000f:
            value = (CSGMapAppState)m_broker->m_states[15];
            onValue508(m_broker->m_508, value);
            break;
        case 0xc000000e:
            value = (CSGMapAppState)m_broker->m_states[14];
            onValue512(m_broker->m_512, value);
            break;
        case 0xc0000011:
            value = (CSGMapAppState)m_broker->m_states[17];
            onValue600(m_broker->m_600, value);
            break;
        case 0xc0000016:
            value = (CSGMapAppState)m_broker->m_states[22];
            onValue604(m_broker->m_604, value);
            break;
        case 0xc0000015:
            value = (CSGMapAppState)m_broker->m_states[21];
            onValue608(m_broker->m_608, value);
            break;
        case 0xc0000019:
            value = (CSGMapAppState)m_broker->m_states[25];
            onValue612(m_broker->m_612, value);
            break;
        case 0xc0000005:
            value = (CSGMapAppState)m_broker->m_states[5];
            onValue632(m_broker->m_632, value);
            break;
        case 0xc0000014:
            value = (CSGMapAppState)m_broker->m_states[20];
            onValue656(m_broker->m_656, value);
            break;
        case 0xc000001e:
            value = (CSGMapAppState)m_broker->m_states[30];
            onValue660(m_broker->m_660, value);
            break;
        case 0xc0000022:
            value = (CSGMapAppState)m_broker->m_states[34];
            onValue664(m_broker->m_664, value);
            break;
        case 0xc0000023:
            value = (CSGMapAppState)m_broker->m_states[35];
            onValue716(m_broker->m_716, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (code) {
        case 17:
            onRequest17Failed(id);
            break;
        case 57:
            onRequest57Failed(id);
            break;
        case 54:
            onRequest54Failed(id);
            break;
        case 53:
            onRequest53Failed(id);
            break;
        case 15:
            onRequest15Failed(id);
            break;
        case 32:
            onRequest32Failed(id);
            break;
        case 35:
            onRequest35Failed(id);
            break;
        case 48:
            onRequest48Failed(id);
            break;
        case 49:
            onRequest49Failed(id);
            break;
        case 64:
            onRequest64Failed(id);
            break;
        case 61:
            onRequest61Failed(id);
            break;
        case 31:
            onRequest31Failed(id);
            break;
        case 41:
            onRequest41Failed(id);
            break;
        case 44:
            onRequest44Failed(id);
            break;
        case 12:
            onRequest12Failed(id);
            break;
        case 9:
            onRequest9Failed(id);
            break;
        case 40:
            onRequest40Failed(id);
            break;
        case 33:
            onRequest33Failed(id);
            break;
        case 34:
            onRequest34Failed(id);
            break;
        case 43:
            onRequest43Failed(id);
            break;
        case 45:
            onRequest45Failed(id);
            break;
        case 7:
            onRequest7Failed(id);
            break;
        case 62:
            onRequest62Failed(id);
            break;
        case 52:
            onRequest52Failed(id);
            break;
        case 59:
            onRequest59Failed(id);
            break;
        case 56:
            onRequest56Failed(id);
            break;
        case 8:
            onRequest8Failed(id);
            break;
        case 19:
            onRequest19Failed(id);
            break;
        case 30:
            onRequest30Failed(id);
            break;
        case 24:
            onRequest24Failed(id);
            break;
        case 26:
            onRequest26Failed(id);
            break;
        case 28:
            onRequest28Failed(id);
            break;
        case 18:
            onRequest18Failed(id);
            break;
        case 46:
            onRequest46Failed(id);
            break;
        case 3:
            onRequest3Failed(id);
            break;
        case 6:
            onRequest6Failed(id);
            break;
        case 50:
            onRequest50Failed(id);
            break;
        case 1:
            onRequest1Failed(id);
            break;
        case 39:
            onRequest39Failed(id);
            break;
        case 2:
            onRequest2Failed(id);
            break;
        case 51:
            onRequest51Failed(id);
            break;
        case 38:
            onRequest38Failed(id);
            break;
        case 55:
            onRequest55Failed(id);
            break;
        case 0:
            onRequest0Failed(id);
            break;
        case 25:
            onRequest25Failed(id);
            break;
        case 29:
            onRequest29Failed(id);
            break;
        case 36:
            onRequest36Failed(id);
            break;
        case 13:
            onRequest13Failed(id);
            break;
        case 42:
            onRequest42Failed(id);
            break;
        case 4:
            onRequest4Failed(id);
            break;
        case 37:
            onRequest37Failed(id);
            break;
        case 14:
            onRequest14Failed(id);
            break;
        case 5:
            onRequest5Failed(id);
            break;
        case 21:
            onRequest21Failed(id);
            break;
        case 20:
            onRequest20Failed(id);
            break;
        case 66:
            onRequest66Failed(id);
            break;
        case 47:
            onRequest47Failed(id);
            break;
        case 65:
            onRequest65Failed(id);
            break;
        case 58:
            onRequest58Failed(id);
            break;
        case 27:
            onRequest27Failed(id);
            break;
        case 60:
            onRequest60Failed(id);
            break;
        case 16:
            onRequest16Failed(id);
            break;
        case 22:
            onRequest22Failed(id);
            break;
        case 63:
            onRequest63Failed(id);
            break;
        case 23:
            onRequest23Failed(id);
            break;
        case 11:
            onRequest11Failed(id);
            break;
        case 10:
            onRequest10Failed(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        switch (code) {
        case 0x80000004:
            if (id == 0x200) {
                const CMapAppPosition &first = m_broker->m_position;
                bool valid = false;
                if (m_broker->m_responseStates[5] == 2)
                    valid = true;
                const float &second = m_broker->m_scale;
                int secondState = m_broker->m_responseStates[6];
                if (valid && secondState == 2) {
                    onResponse4(first, second);
                    return;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                const CMapAppValue1160 &result = m_broker->m_1160;
                if (m_broker->m_responseStates[4] == 2) {
                    onResponse3(result);
                    return;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                const CMapAppValue976 &result = m_broker->m_976;
                if (m_broker->m_responseStates[2] == 2) {
                    onResponse1(result);
                    return;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                const CMapAppValue912 &first = m_broker->m_912;
                bool valid = false;
                if (m_broker->m_responseStates[0] == 2)
                    valid = true;
                const CMapAppValue944 &second = m_broker->m_944;
                int secondState = m_broker->m_responseStates[1];
                if (valid && secondState == 2) {
                    onResponse0(first, second);
                    return;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                const int &result = m_broker->m_1156;
                if (m_broker->m_responseStates[3] == 2) {
                    onResponse2(result);
                    return;
                }
            }
            break;
        }
        responseInvalid(code);
        break;
    }
}
