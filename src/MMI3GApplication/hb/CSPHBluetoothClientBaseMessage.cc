/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d2920");

static inline bool isValid(const int &state) { return state == 2; }

struct CSPHBluetoothValue100 {
    int m_0;
};

struct CSPHBluetoothValue104 {
    int m_0;
};

struct CSPHBluetoothValue108 {
    int m_0[7];
};

struct CSPHBluetoothValue136 {
    int m_0[8];
};

struct CSPHBluetoothValue168 {
    int m_0[9];
};

struct CSPHBluetoothValue204 {
    int m_0[4];
};

struct CSPHBluetoothValue220 {
    int m_0[3];
};

struct CSPHBluetoothValue232 {
    int m_0;
};

struct CSPHBluetoothValue236 {
    int m_0;
};

struct CSPHBluetoothValue240 {
    int m_0[3];
};

struct CSPHBluetoothValue252 {
    int m_0;
};

struct CSPHBluetoothValue256 {
    int m_0;
};

struct CSPHBluetoothValue260 {
    int m_0[3];
};

struct CSPHBluetoothValue348 {
    int m_0;
};

struct CSPHBluetoothValue352 {
    int m_0;
};

struct CSPHBluetoothValue356 {
    int m_0;
};

struct CSPHBluetoothValue360 {
    int m_0;
};

struct CSPHBluetoothValue364 {
    int m_0[4];
};

enum CSPHBluetoothState {
    cSPHBluetoothStateMax = 0x7fffffff
};

class CSPHBluetoothClientBaseBroker {
public:
    int m_0[25];
    CSPHBluetoothValue100 m_100;
    CSPHBluetoothValue104 m_104;
    CSPHBluetoothValue108 m_108;
    CSPHBluetoothValue136 m_136;
    CSPHBluetoothValue168 m_168;
    CSPHBluetoothValue204 m_204;
    CSPHBluetoothValue220 m_220;
    CSPHBluetoothValue232 m_232;
    CSPHBluetoothValue236 m_236;
    CSPHBluetoothValue240 m_240;
    CSPHBluetoothValue252 m_252;
    CSPHBluetoothValue256 m_256;
    CSPHBluetoothValue260 m_260;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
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
    CSPHBluetoothValue348 m_348;
    CSPHBluetoothValue352 m_352;
    CSPHBluetoothValue356 m_356;
    CSPHBluetoothValue360 m_360;
    CSPHBluetoothValue364 m_364;
    int m_380;
};

class CSPHBluetoothClientBase {
public:
    virtual ~CSPHBluetoothClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09133924");
    virtual void vf3(const CSPHBluetoothValue100 &value1, const CSPHBluetoothState &state);
    virtual void vf4(const CSPHBluetoothValue104 &value1, const CSPHBluetoothState &state);
    virtual void vf5(const CSPHBluetoothValue108 &value1, const CSPHBluetoothState &state);
    virtual void vf6(const CSPHBluetoothValue136 &value1, const CSPHBluetoothState &state);
    virtual void vf7(const CSPHBluetoothValue168 &value1, const CSPHBluetoothState &state);
    virtual void vf8(const CSPHBluetoothValue204 &value1, const CSPHBluetoothState &state);
    virtual void vf9(const CSPHBluetoothValue220 &value1, const CSPHBluetoothState &state);
    virtual void vf10(const CSPHBluetoothValue232 &value1, const CSPHBluetoothState &state);
    virtual void vf11(const CSPHBluetoothValue236 &value1, const CSPHBluetoothState &state);
    virtual void vf12(const CSPHBluetoothValue240 &value1, const CSPHBluetoothState &state);
    virtual void vf13(const CSPHBluetoothValue252 &value1, const CSPHBluetoothState &state);
    virtual void vf14(const CSPHBluetoothValue256 &value1, const CSPHBluetoothState &state);
    virtual void vf15(const CSPHBluetoothValue260 &value1, const CSPHBluetoothState &state);
    virtual void vf16(int id);
    virtual void vf17(int id);
    virtual void vf18(const CSPHBluetoothValue348 &value1, const CSPHBluetoothValue352 &value2, const CSPHBluetoothValue356 &value3, const CSPHBluetoothValue360 &value4);
    virtual void vf19(int id);
    virtual void vf20(const CSPHBluetoothValue360 &value1);
    virtual void vf21(int id);
    virtual void vf22(const CSPHBluetoothValue348 &value1, const CSPHBluetoothValue356 &value2, const CSPHBluetoothValue360 &value3);
    virtual void vf23(int id);
    virtual void vf24(const CSPHBluetoothValue348 &value1, const CSPHBluetoothValue352 &value2, const CSPHBluetoothValue364 &value3, const CSPHBluetoothValue360 &value4);
    virtual void vf25(int id);
    virtual void vf26(int value1, const CSPHBluetoothValue360 &value2);
    virtual void vf27(int id);
    virtual void vf28(const CSPHBluetoothValue360 &value1);
    virtual void vf29(int id);
    virtual void vf30(const CSPHBluetoothValue348 &value1, const CSPHBluetoothValue352 &value2, const CSPHBluetoothValue360 &value3);
    virtual void vf31(int id);
    virtual void vf32(const CSPHBluetoothValue348 &value1, const CSPHBluetoothValue352 &value2, const CSPHBluetoothValue360 &value3);
    virtual void vf33(int id);
    virtual void vf34(int id);
    virtual void vf35(const CSPHBluetoothValue360 &value1);
    virtual void vf36(int id);
    virtual void vf37(const CSPHBluetoothValue360 &value1);
    virtual void vf38(int id);
    virtual void vf39(const CSPHBluetoothValue360 &value1);
    virtual void vf40(int id);
    virtual void vf41(const CSPHBluetoothValue360 &value1);
    virtual void vf42(int id);
    virtual void vf43(const CSPHBluetoothValue360 &value1);
    virtual void vf44(int id);
    virtual void vf45(const CSPHBluetoothValue360 &value1);
    virtual void vf46(int id);

private:
    int m_4[4];
    CSPHBluetoothClientBaseBroker *m_broker;
    int m_24;
};

void CSPHBluetoothClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(382, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHBluetoothState value;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000001:
            value = (CSPHBluetoothState)m_broker->m_276;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000003:
            value = (CSPHBluetoothState)m_broker->m_284;
            vf4(m_broker->m_104, value);
            break;
        case 0xc0000000:
            value = (CSPHBluetoothState)m_broker->m_272;
            vf5(m_broker->m_108, value);
            break;
        case 0xc0000004:
            value = (CSPHBluetoothState)m_broker->m_288;
            vf6(m_broker->m_136, value);
            break;
        case 0xc0000005:
            value = (CSPHBluetoothState)m_broker->m_292;
            vf7(m_broker->m_168, value);
            break;
        case 0xc0000006:
            value = (CSPHBluetoothState)m_broker->m_296;
            vf8(m_broker->m_204, value);
            break;
        case 0xc0000007:
            value = (CSPHBluetoothState)m_broker->m_300;
            vf9(m_broker->m_220, value);
            break;
        case 0xc0000002:
            value = (CSPHBluetoothState)m_broker->m_280;
            vf10(m_broker->m_232, value);
            break;
        case 0xc0000008:
            value = (CSPHBluetoothState)m_broker->m_304;
            vf11(m_broker->m_236, value);
            break;
        case 0xc0000009:
            value = (CSPHBluetoothState)m_broker->m_308;
            vf12(m_broker->m_240, value);
            break;
        case 0xc000000a:
            value = (CSPHBluetoothState)m_broker->m_312;
            vf13(m_broker->m_252, value);
            break;
        case 0xc000000b:
            value = (CSPHBluetoothState)m_broker->m_316;
            vf14(m_broker->m_256, value);
            break;
        case 0xc000000c:
            value = (CSPHBluetoothState)m_broker->m_320;
            vf15(m_broker->m_260, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0xe:
            vf42(id);
            break;
        case 0x3:
            vf17(id);
            break;
        case 0x4:
            vf21(id);
            break;
        case 0x2:
            vf23(id);
            break;
        case 0x0:
            vf25(id);
            break;
        case 0x5:
            vf29(id);
            break;
        case 0xc:
            vf36(id);
            break;
        case 0xb:
            vf38(id);
            break;
        case 0x1:
            vf31(id);
            break;
        case 0xd:
            vf40(id);
            break;
        case 0xf:
            vf44(id);
            break;
        case 0xa:
            vf34(id);
            break;
        case 0x8:
            vf19(id);
            break;
        case 0x9:
            vf27(id);
            break;
        case 0x6:
            vf16(id);
            break;
        case 0x7:
            vf33(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf43(first);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_324;
                const CSPHBluetoothValue348 &first = m_broker->m_348;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_328;
                const CSPHBluetoothValue352 &second = m_broker->m_352;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_336;
                const CSPHBluetoothValue356 &third = m_broker->m_356;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_344;
                const CSPHBluetoothValue360 &fourth = m_broker->m_360;
                valid = valid && isValid(fourthState);
                if (valid) {
                    vf18(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_324;
                const CSPHBluetoothValue348 &first = m_broker->m_348;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_336;
                const CSPHBluetoothValue356 &second = m_broker->m_356;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_344;
                const CSPHBluetoothValue360 &third = m_broker->m_360;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf22(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_324;
                const CSPHBluetoothValue348 &first = m_broker->m_348;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_328;
                const CSPHBluetoothValue352 &second = m_broker->m_352;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_340;
                const CSPHBluetoothValue364 &third = m_broker->m_364;
                valid = valid && isValid(thirdState);
                int fourthState = m_broker->m_344;
                const CSPHBluetoothValue360 &fourth = m_broker->m_360;
                valid = valid && isValid(fourthState);
                if (valid) {
                    vf24(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_332;
                const int &first = m_broker->m_380;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_344;
                const CSPHBluetoothValue360 &second = m_broker->m_360;
                valid = valid && isValid(secondState);
                if (valid) {
                    vf26(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_324;
                const CSPHBluetoothValue348 &first = m_broker->m_348;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_328;
                const CSPHBluetoothValue352 &second = m_broker->m_352;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_344;
                const CSPHBluetoothValue360 &third = m_broker->m_360;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf30(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf37(first);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf39(first);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_324;
                const CSPHBluetoothValue348 &first = m_broker->m_348;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_328;
                const CSPHBluetoothValue352 &second = m_broker->m_352;
                valid = valid && isValid(secondState);
                int thirdState = m_broker->m_344;
                const CSPHBluetoothValue360 &third = m_broker->m_360;
                valid = valid && isValid(thirdState);
                if (valid) {
                    vf32(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf41(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf45(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf35(first);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf20(first);
                    handled = true;
                }
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHBluetoothValue360 &first = m_broker->m_360;
                valid = valid && isValid(firstState);
                if (valid) {
                    vf28(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf46(code);
        break;
    }
}
