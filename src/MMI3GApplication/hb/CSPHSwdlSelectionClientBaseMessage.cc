/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_095d9404");

struct CSPHSwdlSelectionValue100 {
    int m_0[5];
};

struct CSPHSwdlSelectionValue120 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue136 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue152 {
    int m_0;
};

struct CSPHSwdlSelectionValue156 {
    int m_0;
};

struct CSPHSwdlSelectionValue160 {
    int m_0;
};

struct CSPHSwdlSelectionValue164 {
    int m_0;
};

struct CSPHSwdlSelectionValue168 {
    int m_0;
};

struct CSPHSwdlSelectionValue172 {
    int m_0;
};

struct CSPHSwdlSelectionValue176 {
    int m_0[9];
};

struct CSPHSwdlSelectionValue212 {
    int m_0;
};

struct CSPHSwdlSelectionValue216 {
    int m_0[9];
};

struct CSPHSwdlSelectionValue252 {
    int m_0;
};

struct CSPHSwdlSelectionValue420 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue436 {
    int m_0;
};

struct CSPHSwdlSelectionValue440 {
    int m_0;
};

struct CSPHSwdlSelectionValue444 {
    int m_0;
};

struct CSPHSwdlSelectionValue448 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue464 {
    int m_0;
};

struct CSPHSwdlSelectionValue476 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue492 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue508 {
    int m_0;
};

struct CSPHSwdlSelectionValue516 {
    int m_0;
};

struct CSPHSwdlSelectionValue520 {
    int m_0;
};

struct CSPHSwdlSelectionValue528 {
    int m_0;
};

struct CSPHSwdlSelectionValue532 {
    int m_0[4];
};

struct CSPHSwdlSelectionValue556 {
    int m_0;
};

struct CSPHSwdlSelectionValue568 {
    int m_0;
};

struct CSPHSwdlSelectionValue576 {
    int m_0;
};

enum CSPHSwdlSelectionState {
    cSPHSwdlSelectionStateMax = 0x7fffffff
};

class CSPHSwdlSelectionClientBaseBroker {
public:
    int m_0[25];
    CSPHSwdlSelectionValue100 m_100;
    CSPHSwdlSelectionValue120 m_120;
    CSPHSwdlSelectionValue136 m_136;
    CSPHSwdlSelectionValue152 m_152;
    CSPHSwdlSelectionValue156 m_156;
    CSPHSwdlSelectionValue160 m_160;
    CSPHSwdlSelectionValue164 m_164;
    CSPHSwdlSelectionValue168 m_168;
    CSPHSwdlSelectionValue172 m_172;
    CSPHSwdlSelectionValue176 m_176;
    CSPHSwdlSelectionValue212 m_212;
    CSPHSwdlSelectionValue216 m_216;
    CSPHSwdlSelectionValue252 m_252;
    int m_256;
    int m_260;
    int m_264;
    int m_268;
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
    int m_388;
    int m_392;
    int m_396;
    int m_400;
    int m_404;
    int m_408;
    int m_412;
    int m_416;
    CSPHSwdlSelectionValue420 m_420;
    CSPHSwdlSelectionValue436 m_436;
    CSPHSwdlSelectionValue440 m_440;
    CSPHSwdlSelectionValue444 m_444;
    CSPHSwdlSelectionValue448 m_448;
    CSPHSwdlSelectionValue464 m_464;
    int m_468;
    unsigned char m_472;
    char m_473[3];
    CSPHSwdlSelectionValue476 m_476;
    CSPHSwdlSelectionValue492 m_492;
    CSPHSwdlSelectionValue508 m_508;
    int m_512;
    CSPHSwdlSelectionValue516 m_516;
    CSPHSwdlSelectionValue520 m_520;
    int m_524;
    CSPHSwdlSelectionValue528 m_528;
    CSPHSwdlSelectionValue532 m_532;
    int m_548;
    int m_552;
    CSPHSwdlSelectionValue556 m_556;
    int m_560;
    int m_564;
    CSPHSwdlSelectionValue568 m_568;
    int m_572;
    CSPHSwdlSelectionValue576 m_576;
    long long m_580;
    long long m_588;
    long long m_596;
};

class CSPHSwdlSelectionClientBase {
public:
    virtual ~CSPHSwdlSelectionClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08728a1c");
    virtual void vf3(const CSPHSwdlSelectionValue100 &value100, const CSPHSwdlSelectionState &state);
    virtual void vf4(const CSPHSwdlSelectionValue120 &value120, const CSPHSwdlSelectionState &state);
    virtual void vf5(const CSPHSwdlSelectionValue136 &value136, const CSPHSwdlSelectionState &state);
    virtual void vf6(const CSPHSwdlSelectionValue152 &value152, const CSPHSwdlSelectionState &state);
    virtual void vf7(const CSPHSwdlSelectionValue156 &value156, const CSPHSwdlSelectionState &state);
    virtual void vf8(const CSPHSwdlSelectionValue160 &value160, const CSPHSwdlSelectionState &state);
    virtual void vf9(const CSPHSwdlSelectionValue164 &value164, const CSPHSwdlSelectionState &state);
    virtual void vf10(const CSPHSwdlSelectionValue168 &value168, const CSPHSwdlSelectionState &state);
    virtual void vf11(const CSPHSwdlSelectionValue172 &value172, const CSPHSwdlSelectionState &state);
    virtual void vf12(const CSPHSwdlSelectionValue176 &value176, const CSPHSwdlSelectionState &state);
    virtual void vf13(const CSPHSwdlSelectionValue212 &value212, const CSPHSwdlSelectionState &state);
    virtual void vf14(const CSPHSwdlSelectionValue216 &value216, const CSPHSwdlSelectionState &state);
    virtual void vf15(const CSPHSwdlSelectionValue252 &value252, const CSPHSwdlSelectionState &state);
    virtual void vf16(int id);
    virtual void vf17(int id);
    virtual void vf18(int id);
    virtual void vf19(const CSPHSwdlSelectionValue420 &value420);
    virtual void vf20(int id);
    virtual void vf21(const CSPHSwdlSelectionValue436 &value436);
    virtual void vf22(int id);
    virtual void vf23(int id);
    virtual void vf24(const CSPHSwdlSelectionValue440 &value440, const CSPHSwdlSelectionValue444 &value444, const CSPHSwdlSelectionValue448 &value448);
    virtual void vf25(int id);
    virtual void vf26(const CSPHSwdlSelectionValue464 &value464, const CSPHSwdlSelectionValue444 &value444);
    virtual void vf27(int id);
    virtual void vf28(int value468);
    virtual void vf29(int id);
    virtual void vf30(int id);
    virtual void vf31(unsigned char value472);
    virtual void vf32(int id);
    virtual void vf33(const CSPHSwdlSelectionValue476 &value476, const CSPHSwdlSelectionValue492 &value492);
    virtual void vf34(int id);
    virtual void vf35(const CSPHSwdlSelectionValue508 &value508);
    virtual void vf36(int id);
    virtual void vf37(int id);
    virtual void vf38(int value512);
    virtual void vf39(int id);
    virtual void vf40(int id);
    virtual void vf41(int id);
    virtual void vf42(int id);
    virtual void vf43(int id);
    virtual void vf44(int id);
    virtual void vf45(int id);
    virtual void vf46(int id);
    virtual void vf47(int id);
    virtual void vf48(const CSPHSwdlSelectionValue516 &value516, const CSPHSwdlSelectionValue520 &value520);
    virtual void vf49(int id);
    virtual void vf50(int value524, const CSPHSwdlSelectionValue528 &value528);
    virtual void vf51(int id);
    virtual void vf52(const CSPHSwdlSelectionValue532 &value532, int value548);
    virtual void vf53(int id);
    virtual void vf54(int value552, const CSPHSwdlSelectionValue556 &value556);
    virtual void vf55(int id);
    virtual void vf56(const CSPHSwdlSelectionValue516 &value516, const CSPHSwdlSelectionValue520 &value520);
    virtual void vf57(int id);
    virtual void vf58(int value560, int value564, const CSPHSwdlSelectionValue568 &value568, int value572);
    virtual void vf59(int id);
    virtual void vf60(int id);
    virtual void vf61(int id);
    virtual void vf62(int id);
    virtual void vf63(int id);
    virtual void vf64(const CSPHSwdlSelectionValue420 &value420);
    virtual void vf65(int id);
    virtual void vf66(const CSPHSwdlSelectionValue576 &value576, long long value580, long long value588, long long value596);
    virtual void vf67(int id);

private:
    int m_4[4];
    CSPHSwdlSelectionClientBaseBroker *m_broker;
    int m_24;
};

void CSPHSwdlSelectionClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(508, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHSwdlSelectionState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHSwdlSelectionState)m_broker->m_256;
            vf3(m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (CSPHSwdlSelectionState)m_broker->m_260;
            vf4(m_broker->m_120, value);
            break;
        case 0xc0000002:
            value = (CSPHSwdlSelectionState)m_broker->m_264;
            vf5(m_broker->m_136, value);
            break;
        case 0xc0000005:
            value = (CSPHSwdlSelectionState)m_broker->m_276;
            vf6(m_broker->m_152, value);
            break;
        case 0xc0000003:
            value = (CSPHSwdlSelectionState)m_broker->m_268;
            vf7(m_broker->m_156, value);
            break;
        case 0xc0000004:
            value = (CSPHSwdlSelectionState)m_broker->m_272;
            vf8(m_broker->m_160, value);
            break;
        case 0xc0000006:
            value = (CSPHSwdlSelectionState)m_broker->m_280;
            vf9(m_broker->m_164, value);
            break;
        case 0xc0000007:
            value = (CSPHSwdlSelectionState)m_broker->m_284;
            vf10(m_broker->m_168, value);
            break;
        case 0xc0000008:
            value = (CSPHSwdlSelectionState)m_broker->m_288;
            vf11(m_broker->m_172, value);
            break;
        case 0xc000000b:
            value = (CSPHSwdlSelectionState)m_broker->m_300;
            vf12(m_broker->m_176, value);
            break;
        case 0xc0000009:
            value = (CSPHSwdlSelectionState)m_broker->m_292;
            vf13(m_broker->m_212, value);
            break;
        case 0xc000000a:
            value = (CSPHSwdlSelectionState)m_broker->m_296;
            vf14(m_broker->m_216, value);
            break;
        case 0xc000000c:
            value = (CSPHSwdlSelectionState)m_broker->m_304;
            vf15(m_broker->m_252, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x1c:
            vf59(id);
            break;
        case 0x1d:
            vf61(id);
            break;
        case 0x9:
            vf39(id);
            break;
        case 0xf:
            vf34(id);
            break;
        case 0x10:
            vf57(id);
            break;
        case 0x17:
            vf49(id);
            break;
        case 0x1b:
            vf53(id);
            break;
        case 0x16:
            vf37(id);
            break;
        case 0x1a:
            vf55(id);
            break;
        case 0x15:
            vf47(id);
            break;
        case 0x14:
            vf40(id);
            break;
        case 0x1e:
            vf63(id);
            break;
        case 0x7:
            vf32(id);
            break;
        case 0x1:
            vf18(id);
            break;
        case 0x19:
            vf51(id);
            break;
        case 0x4:
            vf27(id);
            break;
        case 0x1f:
            vf65(id);
            break;
        case 0x0:
            vf17(id);
            break;
        case 0x11:
            vf29(id);
            break;
        case 0x2:
            vf23(id);
            break;
        case 0x3:
            vf25(id);
            break;
        case 0x5:
            vf30(id);
            break;
        case 0x18:
            vf16(id);
            break;
        case 0x8:
            vf36(id);
            break;
        case 0xe:
            vf44(id);
            break;
        case 0xc:
            vf42(id);
            break;
        case 0xb:
            vf41(id);
            break;
        case 0xd:
            vf43(id);
            break;
        case 0x13:
            vf45(id);
            break;
        case 0x6:
            vf20(id);
            break;
        case 0xa:
            vf22(id);
            break;
        case 0x12:
            vf46(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch ((unsigned)code) {
        case 0x8000000f:
            if (id == 0x200) {
                vf60(id);
                handled = true;
            }
            break;
        case 0x80000010:
            if (id == 0x200) {
                vf62(id);
                handled = true;
            }
            break;
        case 0x80000007:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_344;
                const CSPHSwdlSelectionValue508 &first = m_broker->m_508;
                valid = valid && firstState == 2;
                if (valid) {
                    vf35(first);
                    handled = true;
                }
            }
            break;
        case 0x80000008:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_348;
                const int &first = m_broker->m_560;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_388;
                const int &second = m_broker->m_564;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_392;
                const CSPHSwdlSelectionValue568 &third = m_broker->m_568;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_396;
                const int &fourth = m_broker->m_572;
                valid = valid && fourthState == 2;
                if (valid) {
                    vf58(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x8000000b:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_364;
                const int &first = m_broker->m_524;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_368;
                const CSPHSwdlSelectionValue528 &second = m_broker->m_528;
                valid = valid && secondState == 2;
                if (valid) {
                    vf50(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000e:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_380;
                const int &first = m_broker->m_552;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_384;
                const CSPHSwdlSelectionValue556 &second = m_broker->m_556;
                valid = valid && secondState == 2;
                if (valid) {
                    vf54(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000d:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_356;
                const CSPHSwdlSelectionValue516 &first = m_broker->m_516;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_360;
                const CSPHSwdlSelectionValue520 &second = m_broker->m_520;
                valid = valid && secondState == 2;
                if (valid) {
                    vf56(first, second);
                    handled = true;
                }
            }
            break;
        case 0x8000000a:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_356;
                const CSPHSwdlSelectionValue516 &first = m_broker->m_516;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_360;
                const CSPHSwdlSelectionValue520 &second = m_broker->m_520;
                valid = valid && secondState == 2;
                if (valid) {
                    vf48(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000011:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_400;
                const CSPHSwdlSelectionValue420 &first = m_broker->m_420;
                valid = valid && firstState == 2;
                if (valid) {
                    vf64(first);
                    handled = true;
                }
            }
            break;
        case 0x80000004:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_328;
                const CSPHSwdlSelectionValue476 &first = m_broker->m_476;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_332;
                const CSPHSwdlSelectionValue492 &second = m_broker->m_492;
                valid = valid && secondState == 2;
                if (valid) {
                    vf33(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_400;
                const CSPHSwdlSelectionValue420 &first = m_broker->m_420;
                valid = valid && firstState == 2;
                if (valid) {
                    vf19(first);
                    handled = true;
                }
            }
            break;
        case 0x8000000c:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_372;
                const CSPHSwdlSelectionValue532 &first = m_broker->m_532;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_376;
                const int &second = m_broker->m_548;
                valid = valid && secondState == 2;
                if (valid) {
                    vf52(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000006:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_340;
                const int &first = m_broker->m_468;
                valid = valid && firstState == 2;
                if (valid) {
                    vf28(first);
                    handled = true;
                }
            }
            break;
        case 0x80000012:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_404;
                const CSPHSwdlSelectionValue576 &first = m_broker->m_576;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_408;
                const long long &second = m_broker->m_580;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_412;
                const long long &third = m_broker->m_588;
                valid = valid && thirdState == 2;
                int fourthState = m_broker->m_416;
                const long long &fourth = m_broker->m_596;
                valid = valid && fourthState == 2;
                if (valid) {
                    vf66(first, second, third, fourth);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_308;
                const CSPHSwdlSelectionValue440 &first = m_broker->m_440;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_320;
                const CSPHSwdlSelectionValue444 &second = m_broker->m_444;
                valid = valid && secondState == 2;
                int thirdState = m_broker->m_312;
                const CSPHSwdlSelectionValue448 &third = m_broker->m_448;
                valid = valid && thirdState == 2;
                if (valid) {
                    vf24(first, second, third);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_316;
                const CSPHSwdlSelectionValue464 &first = m_broker->m_464;
                valid = valid && firstState == 2;
                int secondState = m_broker->m_320;
                const CSPHSwdlSelectionValue444 &second = m_broker->m_444;
                valid = valid && secondState == 2;
                if (valid) {
                    vf26(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_324;
                const unsigned char &first = m_broker->m_472;
                valid = valid && firstState == 2;
                if (valid) {
                    vf31(first);
                    handled = true;
                }
            }
            break;
        case 0x80000005:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_336;
                const int &first = m_broker->m_512;
                valid = valid && firstState == 2;
                if (valid) {
                    vf38(first);
                    handled = true;
                }
            }
            break;
        case 0x80000009:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_352;
                const CSPHSwdlSelectionValue436 &first = m_broker->m_436;
                valid = valid && firstState == 2;
                if (valid) {
                    vf21(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf67(code);
        break;
    }
}
