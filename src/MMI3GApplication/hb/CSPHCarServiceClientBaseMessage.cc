/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d4ae4");

struct CSPHCarServiceValue100 {
    int m_0;
};

struct CSPHCarServiceValue104 {
    int m_0;
};

struct CSPHCarServiceValue108 {
    int m_0[4];
};

struct CSPHCarServiceValue124 {
    int m_0[14];
};

struct CSPHCarServiceValue180 {
    int m_0;
};

struct CSPHCarServiceValue184 {
    int m_0;
};

struct CSPHCarServiceValue188 {
    int m_0[4];
};

struct CSPHCarServiceValue204 {
    int m_0;
};

struct CSPHCarServiceValue208 {
    int m_0;
};

struct CSPHCarServiceValue212 {
    int m_0;
};

struct CSPHCarServiceValue216 {
    short m_0;
};

struct CSPHCarServiceValue218 {
    short m_0;
};

struct CSPHCarServiceValue220 {
    int m_0;
};

struct CSPHCarServiceValue224 {
    int m_0[5];
};

struct CSPHCarServiceValue244 {
    int m_0;
};

struct CSPHCarServiceValue248 {
    int m_0;
};

struct CSPHCarServiceValue252 {
    int m_0;
};

struct CSPHCarServiceValue256 {
    int m_0;
};

struct CSPHCarServiceValue260 {
    int m_0;
};

struct CSPHCarServiceValue264 {
    int m_0;
};

struct CSPHCarServiceValue268 {
    int m_0;
};

struct CSPHCarServiceValue272 {
    int m_0;
};

struct CSPHCarServiceValue276 {
    int m_0;
};

struct CSPHCarServiceValue280 {
    int m_0;
};

struct CSPHCarServiceValue284 {
    int m_0;
};

enum CSPHCarServiceState {
    cSPHCarServiceStateMax = 0x7fffffff
};

class CSPHCarServiceClientBaseBroker {
public:
    int m_0[25];
    CSPHCarServiceValue100 m_100;
    CSPHCarServiceValue104 m_104;
    CSPHCarServiceValue108 m_108;
    CSPHCarServiceValue124 m_124;
    CSPHCarServiceValue180 m_180;
    CSPHCarServiceValue184 m_184;
    CSPHCarServiceValue188 m_188;
    CSPHCarServiceValue204 m_204;
    CSPHCarServiceValue208 m_208;
    CSPHCarServiceValue212 m_212;
    CSPHCarServiceValue216 m_216;
    CSPHCarServiceValue218 m_218;
    CSPHCarServiceValue220 m_220;
    CSPHCarServiceValue224 m_224;
    CSPHCarServiceValue244 m_244;
    CSPHCarServiceValue248 m_248;
    CSPHCarServiceValue252 m_252;
    CSPHCarServiceValue256 m_256;
    CSPHCarServiceValue260 m_260;
    CSPHCarServiceValue264 m_264;
    CSPHCarServiceValue268 m_268;
    CSPHCarServiceValue272 m_272;
    CSPHCarServiceValue276 m_276;
    CSPHCarServiceValue280 m_280;
    CSPHCarServiceValue284 m_284;
    int m_288;
    int m_292;
    int m_296;
    int m_300;
    int m_304;
    int m_308;
    int m_312;
    int m_316;
    int m_320;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    int m_356;
    int m_360;
    int m_364;
    int m_368;
    int m_372;
    int m_376;
    int m_380;
    int m_384;
};

class CSPHCarServiceClientBase {
public:
    virtual ~CSPHCarServiceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091605b0");
    virtual void vf3(const CSPHCarServiceValue100 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf4(const CSPHCarServiceValue104 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf5(const CSPHCarServiceValue108 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf6(const CSPHCarServiceValue124 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf7(const CSPHCarServiceValue180 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf8(const CSPHCarServiceValue184 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf9(const CSPHCarServiceValue188 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf10(const CSPHCarServiceValue204 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf11(const CSPHCarServiceValue208 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf12(const CSPHCarServiceValue212 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf13(const CSPHCarServiceValue216 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf14(const CSPHCarServiceValue218 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf15(const CSPHCarServiceValue220 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf16(const CSPHCarServiceValue224 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf17(const CSPHCarServiceValue244 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf18(const CSPHCarServiceValue248 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf19(const CSPHCarServiceValue252 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf20(const CSPHCarServiceValue256 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf21(const CSPHCarServiceValue260 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf22(const CSPHCarServiceValue264 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf23(const CSPHCarServiceValue268 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf24(const CSPHCarServiceValue272 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf25(const CSPHCarServiceValue276 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf26(const CSPHCarServiceValue280 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf27(const CSPHCarServiceValue284 &value1, const CSPHCarServiceState &state, int value3);
    virtual void vf28(int id);

private:
    int m_4[4];
    CSPHCarServiceClientBaseBroker *m_broker;
    int m_24;
};

void CSPHCarServiceClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(292, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHCarServiceState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHCarServiceState)m_broker->m_288;
            vf3(m_broker->m_100, value, code);
            break;
        case 0xc0000008:
            value = (CSPHCarServiceState)m_broker->m_320;
            vf4(m_broker->m_104, value, code);
            break;
        case 0xc0000001:
            value = (CSPHCarServiceState)m_broker->m_292;
            vf5(m_broker->m_108, value, code);
            break;
        case 0xc0000002:
            value = (CSPHCarServiceState)m_broker->m_296;
            vf6(m_broker->m_124, value, code);
            break;
        case 0xc0000009:
            value = (CSPHCarServiceState)m_broker->m_324;
            vf7(m_broker->m_180, value, code);
            break;
        case 0xc000000a:
            value = (CSPHCarServiceState)m_broker->m_328;
            vf8(m_broker->m_184, value, code);
            break;
        case 0xc0000003:
            value = (CSPHCarServiceState)m_broker->m_300;
            vf9(m_broker->m_188, value, code);
            break;
        case 0xc0000004:
            value = (CSPHCarServiceState)m_broker->m_304;
            vf10(m_broker->m_204, value, code);
            break;
        case 0xc0000005:
            value = (CSPHCarServiceState)m_broker->m_308;
            vf11(m_broker->m_208, value, code);
            break;
        case 0xc0000006:
            value = (CSPHCarServiceState)m_broker->m_312;
            vf12(m_broker->m_212, value, code);
            break;
        case 0xc000000b:
            value = (CSPHCarServiceState)m_broker->m_332;
            vf13(m_broker->m_216, value, code);
            break;
        case 0xc000000c:
            value = (CSPHCarServiceState)m_broker->m_336;
            vf14(m_broker->m_218, value, code);
            break;
        case 0xc0000007:
            value = (CSPHCarServiceState)m_broker->m_316;
            vf15(m_broker->m_220, value, code);
            break;
        case 0xc000000d:
            value = (CSPHCarServiceState)m_broker->m_340;
            vf16(m_broker->m_224, value, code);
            break;
        case 0xc000000e:
            value = (CSPHCarServiceState)m_broker->m_344;
            vf17(m_broker->m_244, value, code);
            break;
        case 0xc000000f:
            value = (CSPHCarServiceState)m_broker->m_348;
            vf18(m_broker->m_248, value, code);
            break;
        case 0xc0000010:
            value = (CSPHCarServiceState)m_broker->m_352;
            vf19(m_broker->m_252, value, code);
            break;
        case 0xc0000011:
            value = (CSPHCarServiceState)m_broker->m_356;
            vf20(m_broker->m_256, value, code);
            break;
        case 0xc0000012:
            value = (CSPHCarServiceState)m_broker->m_360;
            vf21(m_broker->m_260, value, code);
            break;
        case 0xc0000013:
            value = (CSPHCarServiceState)m_broker->m_364;
            vf22(m_broker->m_264, value, code);
            break;
        case 0xc0000014:
            value = (CSPHCarServiceState)m_broker->m_368;
            vf23(m_broker->m_268, value, code);
            break;
        case 0xc0000015:
            value = (CSPHCarServiceState)m_broker->m_372;
            vf24(m_broker->m_272, value, code);
            break;
        case 0xc0000016:
            value = (CSPHCarServiceState)m_broker->m_376;
            vf25(m_broker->m_276, value, code);
            break;
        case 0xc0000017:
            value = (CSPHCarServiceState)m_broker->m_380;
            vf26(m_broker->m_280, value, code);
            break;
        case 0xc0000018:
            value = (CSPHCarServiceState)m_broker->m_384;
            vf27(m_broker->m_284, value, code);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf28(id);
            break;
        }
        break;
    }
}
